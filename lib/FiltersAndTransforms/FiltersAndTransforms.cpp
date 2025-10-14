#include <Arduino.h>
#include <string.h>
#include "FiltersAndTransforms.h"

// медиана из 3
int median3(int a, int b, int c) {
  if ((a <= b && b <= c) || (c <= b && b <= a)) return b;
  if ((b <= a && a <= c) || (c <= a && a <= b)) return a;
  return c;
}

// медианный фильтр "соль и перец"
int median_filter3(int newSample, int* medianBuf) {
  medianBuf[0] = medianBuf[1];
  medianBuf[1] = medianBuf[2];
  medianBuf[2] = newSample;
  static int initialized = 0;
  if (!initialized) {
    medianBuf[0] = medianBuf[1] = medianBuf[2] = newSample;
    initialized = 1;
  }
  return median3(medianBuf[0], medianBuf[1], medianBuf[2]);
}

// взвешенный скользящий фильтр
float weighted_moving_average(int newSample, int* wmaBuf, int& wmaIndex, int& wmaCount) {
  wmaBuf[wmaIndex] = newSample;
  wmaIndex = (wmaIndex + 1) % WMA_WINDOW;
  if (wmaCount < WMA_WINDOW) wmaCount++;

  int totalWeight = 0;
  float acc = 0.0f;
  for (int i = 0; i < wmaCount; ++i) {
    int idx = (wmaIndex - 1 - i);
    if (idx < 0) idx += WMA_WINDOW;
    int weight = (WMA_WINDOW - i);
    acc += (float)wmaBuf[idx] * weight;
    totalWeight += weight;
  }
  if (totalWeight == 0) return (float)newSample;
  return acc / (float)totalWeight;
}

// ADC -> Voltage
float adc_to_voltage(int adc) {
  return (adc / ADC_MAX) * VREF;
}

// Voltage -> Освещенность (Lux) — для LDR в делителе
float voltage_to_physical(float v) {
  const float Rfixed = 10000.0f; // 10 кОм
  if (v < 0.001f) v = 0.001f;

  // Вычисляем сопротивление фоторезистора
  float Rldr = Rfixed * (VREF / v - 1.0f);

  // Приблизительная зависимость: Lux ≈ 500 / (Rldr/1000)^1.4
  float lux = 500.0f / pow((Rldr / 1000.0f), 1.4f);
  return lux;
}

// saturation
float saturate(float val, float minv, float maxv) {
  if (val < minv) return minv;
  if (val > maxv) return maxv;
  return val;
}

// обновление статуса среды
void update_env_status(float lux, char* envStatus) {
  if (lux < 100.0f)
    strncpy(envStatus, "DARK", 12);
  else if (lux > 500.0f)
    strncpy(envStatus, "BRIGHT", 12);
  else
    strncpy(envStatus, "NORMAL", 12);
  envStatus[11] = '\0';
}
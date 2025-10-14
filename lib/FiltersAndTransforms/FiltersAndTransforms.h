#ifndef FILTERS_AND_TRANSFORMS_H
#define FILTERS_AND_TRANSFORMS_H

#include "constants.h"

// медиана из 3
int median3(int a, int b, int c);

// медианный фильтр "соль и перец"
int median_filter3(int newSample, int* medianBuf);

// взвешенный скользящий фильтр
float weighted_moving_average(int newSample, int* wmaBuf, int& wmaIndex, int& wmaCount);

// ADC -> Voltage
float adc_to_voltage(int adc);

// Voltage -> Освещенность (Lux) — для LDR в делителе
float voltage_to_physical(float v);

// saturation
float saturate(float val, float minv, float maxv);

// обновление статуса среды
void update_env_status(float lux, char* envStatus);

#endif // FILTERS_AND_TRANSFORMS_H
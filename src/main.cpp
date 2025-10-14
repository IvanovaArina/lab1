// =============================================================
// FreeRTOS Signal Conditioning Example (LDR version)
// -------------------------------------------------------------
// Цель работы:
//   - Съём аналогового сигнала с фоторезистора (LDR);
//   - Медианный фильтр ("соль и перец") + взвешенный скользящий фильтр;
//   - Преобразование ADC -> Voltage -> Освещённость (Lux);
//   - Отображение данных через Serial (printf) и управление LED:
//        при "DARK" — LED горит.
//
// Настроено для Arduino Mega + FreeRTOS (Arduino_FreeRTOS.h)
// =============================================================

#include <Arduino.h>
#include <Arduino_FreeRTOS.h>
#include <task.h>
#include <string.h>
#include "InputHandler.h"
#include "constants.h"
#include "FiltersAndTransforms.h"

// ---------- Глобальные переменные ----------
volatile int rawADC = 0;
volatile float voltage = 0.0f;
volatile float physical = 0.0f;
char envStatus[12] = "INIT";

int medianBuf[MEDIAN_WINDOW] = {0};
int wmaBuf[WMA_WINDOW] = {0};
int wmaIndex = 0;
int wmaCount = 0;

// ---------- Прототипы задач ----------
void TaskReadAndProcess(void *pvParameters);
void TaskDisplay(void *pvParameters);
void TaskStatus(void *pvParameters);

// ---------- Setup ----------
void setup() {
  io_init();  // инициализация Serial в вашей InputHandler
  pinMode(LED_RED_PIN, OUTPUT);
  digitalWrite(LED_RED_PIN, LOW);

  // Инициализация буферов
  int firstVal = analogRead(SENSOR_PIN);
  for (int i = 0; i < MEDIAN_WINDOW; i++) medianBuf[i] = firstVal;
  for (int i = 0; i < WMA_WINDOW; i++) wmaBuf[i] = firstVal;

  printf("FreeRTOS LDR Signal Conditioning started...\r\n");

  // Создание задач
  xTaskCreate(TaskReadAndProcess, "ReadProcess", 256, NULL, 2, NULL);
  xTaskCreate(TaskDisplay, "Display", 256, NULL, 1, NULL);
  xTaskCreate(TaskStatus, "Status", 256, NULL, 1, NULL);
}

void loop() {}  // FreeRTOS сам управляет задачами

// ---------- Task 1: Съём + обработка ----------
void TaskReadAndProcess(void *pvParameters) {
  TickType_t lastWakeTime = xTaskGetTickCount();
  const TickType_t period = pdMS_TO_TICKS(200);
  vTaskDelay(pdMS_TO_TICKS(10)); // сдвиг старта

  for (;;) {
    int sample = analogRead(SENSOR_PIN);

    // медианный фильтр
    int med = median_filter3(sample, medianBuf);
    if (abs(sample - med) > 20) sample = med; // устраняем выбросы

    // скользящее усреднение
    float smoothADC = weighted_moving_average(sample, wmaBuf, wmaIndex, wmaCount);

    // преобразование
    float v = adc_to_voltage((int)round(smoothADC));
    float lux = voltage_to_physical(v);
    lux = saturate(lux, PHYS_MIN, PHYS_MAX);

    // обновление глобальных переменных
    taskENTER_CRITICAL();
      rawADC = (int)round(smoothADC);
      voltage = v;
      physical = lux;
    taskEXIT_CRITICAL();

    update_env_status(lux, envStatus);
    vTaskDelayUntil(&lastWakeTime, period);
  }
}

// ---------- Task 2: Отчёт + управление LED ----------
void TaskDisplay(void *pvParameters) {
  TickType_t lastWakeTime = xTaskGetTickCount();
  const TickType_t period = pdMS_TO_TICKS(500);
  vTaskDelay(pdMS_TO_TICKS(50));

  for (;;) {
    unsigned long t = millis();
    int adcVal;
    float v, lux;
    char status[12];

    taskENTER_CRITICAL();
      adcVal = rawADC;
      v = voltage;
      lux = physical;
      strncpy(status, envStatus, sizeof(status));
    taskEXIT_CRITICAL();

    printf("REPORT | t=%lu ms | ADC=%d | V=%.3f V | Lux=%.1f | Status=%s\r\n",
           t, adcVal, v, lux, status);

    // управление LED: зажечь, если темно
    if (strcmp(status, "DARK") == 0)
      digitalWrite(LED_RED_PIN, HIGH);
    else
      digitalWrite(LED_RED_PIN, LOW);

    vTaskDelayUntil(&lastWakeTime, period);
  }
}

// ---------- Task 3: Общий статус ----------
void TaskStatus(void *pvParameters) {
  TickType_t lastWakeTime = xTaskGetTickCount();
  const TickType_t period = pdMS_TO_TICKS(5000);
  vTaskDelay(pdMS_TO_TICKS(100));

  for (;;) {
    float v, lux;
    char status[12];
    taskENTER_CRITICAL();
      v = voltage;
      lux = physical;
      strncpy(status, envStatus, sizeof(status));
    taskEXIT_CRITICAL();

    printf("[STATUS] %s | V=%.3f V | Lux=%.1f\r\n", status, v, lux);
    vTaskDelayUntil(&lastWakeTime, period);
  }
}
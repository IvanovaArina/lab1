#include <Arduino.h>
#include <Arduino_FreeRTOS.h>
#include <task.h>
#include "constants.h"
#include "LedHandler.h"
#include "InputHandler.h"
#include "LDRHandler.h"
// === Глобальные переменные ===
int rawValue = 0;
float voltage = 0.0;
char envStatus[10] = "INIT";

// === Прототипы задач ===
void TaskReadSensor(void *pvParameters);
void TaskDisplay(void *pvParameters);
void TaskStatus(void *pvParameters);

// === Функция setup() ===
void setup() {
  io_init();
  ldr_init();
  led_init();
  printf("FreeRTOS LDR example (Arduino Mega). Starting...\r\n");

  // Создание задач FreeRTOS
  xTaskCreate(TaskReadSensor, "LDR Sensor", 256, NULL, 2, NULL);
  xTaskCreate(TaskDisplay, "Display", 256, NULL, 1, NULL);
  xTaskCreate(TaskStatus, "Status", 256, NULL, 1, NULL);
}

// === Главный цикл FreeRTOS (loop() не используется) ===
void loop() {}

// === Task 1: Считывание данных с LDR каждые 200 мс ===
void TaskReadSensor(void *pvParameters) {
  TickType_t lastWakeTime = xTaskGetTickCount();
  const TickType_t period = pdMS_TO_TICKS(200);

  for (;;) {
    rawValue = analogRead(LDR_PIN);
    voltage = (rawValue / 1023.0f) * 5.0f; // перевод в вольты (0–5В)


    // обновление статуса среды
    if (voltage < 1.5)
      strcpy(envStatus, "DARK");
    else if (voltage > 3.0)
      strcpy(envStatus, "BRIGHT");
    else
      strcpy(envStatus, "NORMAL");

    vTaskDelayUntil(&lastWakeTime, period);
  }
}

// === Task 2: Периодический отчёт каждые 500 мс ===
void TaskDisplay(void *pvParameters) {
  TickType_t lastWakeTime = xTaskGetTickCount();
  const TickType_t period = pdMS_TO_TICKS(500);

  for (;;) {
    unsigned long t = millis();
    printf("REPORT | t=%lu ms | raw=%d | V=%.2f V | ENV=%s\r\n", t, rawValue, voltage, envStatus);


    // управление светодиодом
    if (strcmp(envStatus, "DARK") == 0)
      digitalWrite(LED_RED_PIN , HIGH);
    else
      digitalWrite(LED_RED_PIN , LOW);

    vTaskDelayUntil(&lastWakeTime, period);
  }
}

// === Task 3: Статус системы каждые 5 с ===
void TaskStatus(void *pvParameters) {
  TickType_t lastWakeTime = xTaskGetTickCount();
  const TickType_t period = pdMS_TO_TICKS(5000);

  for (;;) {
    printf("[STATUS] %s (V=%.2f)\r\n", envStatus, voltage);
    vTaskDelayUntil(&lastWakeTime, period);
  }
}

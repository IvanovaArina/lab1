#include <Arduino.h>
#include <Arduino_FreeRTOS.h>
#include <semphr.h>
#include <queue.h>
#include "constants.h"
#include "InputHandler.h"
#include "ButtonHandler.h"
#include "LedHandler.h"




// ==== Объявление RTOS объектов ====
// Глобальные переменные для семафора и очередей FreeRTOS
SemaphoreHandle_t xButtonSemaphore; // Семафор для сигнализации о нажатии кнопки
QueueHandle_t xCounterQueue; // Очередь для передачи счётчика нажатий кнопки
QueueHandle_t xSerialQueue; // Очередь для передачи байтов в задачу Serial

// ==== Прототипы задач ====
// Объявления функций задач для FreeRTOS
void vTaskButton(void *pvParameters); // Задача для обработки нажатий кнопки
void vTaskLed1(void *pvParameters); // Задача для управления светодиодом LED1
void vTaskLed2(void *pvParameters); // Задача для управления светодиодом LED2 и отправки байтов
void vTaskSerial(void *pvParameters); // Задача для вывода данных в Serial

void setup() {
  // Инициализация вывода через стдио
  io_init();

  // Ожидание завершения инициализации Serial (важно для некоторых плат)
  while (!Serial);
  // Вывод сообщения о начале настройки
  printf("=== setup started ===\r\n");

  // Настройка пинов микроконтроллера
  button_init(); // Настройка пина кнопки с подтягивающим резистором
  led_init(); // Настройка пина LED2 как выход

  // ==== Создание объектов FreeRTOS ====
  // Создание бинарного семафора для сигнализации о нажатии кнопки
  xButtonSemaphore = xSemaphoreCreateBinary();
  // Создание очереди для хранения до 5 значений типа int (счётчик нажатий)
  xCounterQueue = xQueueCreate(5, sizeof(int));
  // Создание очереди для хранения до 10 значений типа int (байты для Serial)
  xSerialQueue = xQueueCreate(10, sizeof(int)); // Размер уменьшен для Arduino Uno

  // Проверка успешного создания объектов FreeRTOS
  if (xButtonSemaphore == NULL || xCounterQueue == NULL || xSerialQueue == NULL) {
    // Вывод сообщения об ошибке, если хотя бы один объект не создан
    printf("Ошибка: не удалось создать объекты RTOS\r\n");
    // Бесконечный цикл в случае ошибки (программа останавливается)
    while (1);
  }

  // Вывод сообщения об успешном создании объектов FreeRTOS
  printf("RTOS объекты созданы\r\n");

  // ==== Создание задач FreeRTOS ====
  // Создание задачи для обработки кнопки (приоритет 3, стек 256 слов)
  xTaskCreate(vTaskButton, "Button", 256, NULL, 3, NULL);
  // Создание задачи для управления LED1 (приоритет 2, стек 256 слов)
  xTaskCreate(vTaskLed1, "LED1", 256, NULL, 2, NULL);
  // Создание задачи для управления LED2 и отправки байтов (приоритет 2, стек 256 слов)
  xTaskCreate(vTaskLed2, "LED2", 256, NULL, 2, NULL);
  // Создание задачи для вывода в Serial (приоритет 1, стек 256 слов)
  xTaskCreate(vTaskSerial, "Serial", 256, NULL, 1, NULL);

  // Вывод сообщения о создании задач
  printf("Задачи созданы, запускаем планировщик...\r\n");
  // Запуск планировщика задач FreeRTOS
  vTaskStartScheduler();

  // Если планировщик не запустился, выводим сообщение об ошибке
  printf("Ошибка: планировщик не запущен!\r\n");
}

void loop() {
  // Функция loop пустая, так как вся логика реализована в задачах FreeRTOS
}

// ==== Задача 1: Кнопка и семафор ====
// Задача отслеживает состояние кнопки, устраняет дребезг и сигнализирует о нажатиях
void vTaskButton(void *pvParameters) {
  (void) pvParameters; // Игнорирование неиспользуемого параметра задачи
  int counter = 0; // Счётчик нажатий кнопки
  // Получение текущего времени в тиках для периодического выполнения
  TickType_t xLastWakeTime = xTaskGetTickCount();
  // Период выполнения задачи — 10 мс (в тиках)
  const TickType_t xFrequency = pdMS_TO_TICKS(10);
  uint8_t button_prev = HIGH; // Предыдущее состояние кнопки (по умолчанию HIGH из-за подтяжки)
  uint8_t button_stable = HIGH; // Стабильное состояние кнопки после устранения дребезга
  uint8_t stableCount = 0; // Счётчик стабильных состояний для устранения дребезга

  // Вывод сообщения о запуске задачи
  printf("vTaskButton запущена\r\n");

  // Бесконечный цикл задачи
  for (;;) {
    // Чтение текущего состояния кнопки
    uint8_t button_curr = digitalRead(BTN_TOGGLE);

    // Проверка, совпадает ли текущее состояние с предыдущим
    if (button_curr == button_prev) {
      // Увеличение счётчика стабильности при неизменном состоянии
      stableCount++;
      // Если состояние стабильно в течение 5 циклов (50 мс)
      if (stableCount >= 5) {
        // Проверка, изменилось ли стабильное состояние
        if (button_stable != button_curr) {
          // Обновление стабильного состояния
          button_stable = button_curr;
          // Если кнопка нажата (LOW из-за подтягивающего резистора)
          if (button_stable == LOW) {
            // Увеличение счётчика нажатий
            counter++;
            // Вывод сообщения о нажатии и текущего счётчика
            printf("Кнопка нажата: %d\r\n", counter);
            // Активация семафора для сигнализации задаче vTaskLed1
            xSemaphoreGive(xButtonSemaphore);
            // Отправка счётчика в очередь для задачи vTaskLed2
            xQueueSend(xCounterQueue, &counter, portMAX_DELAY);
          }
        }
      }
    } else {
      // Сброс счётчика стабильности при изменении состояния кнопки
      stableCount = 0;
    }

    // Сохранение текущего состояния как предыдущего для следующей итерации
    button_prev = button_curr;
    // Задержка до следующего цикла (10 мс) с сохранением точного времени
    xTaskDelayUntil(&xLastWakeTime, xFrequency);
  }
}

// ==== Задача 2: LED1 реагирует на семафор ====
// Задача управляет светодиодом LED1, включая его на 1 секунду при получении семафора
void vTaskLed1(void *pvParameters) {
  (void) pvParameters; // Игнорирование неиспользуемого параметра задачи
  // Вывод сообщения о запуске задачи
  printf("vTaskLed1 запущена\r\n");

  // Бесконечный цикл задачи
  for (;;) {
    // Ожидание семафора от задачи vTaskButton (неограниченное время)
    if (xSemaphoreTake(xButtonSemaphore, portMAX_DELAY) == pdTRUE) {
      // Вывод сообщения о получении семафора
      printf("vTaskLed1 получила семафор\r\n");
      // Включение светодиода LED1
      digitalWrite(LED_RED_PIN , HIGH);
      // Задержка на 1000 мс (1 секунда)
      vTaskDelay(pdMS_TO_TICKS(1000));
      // Выключение светодиода LED1
      digitalWrite(LED_RED_PIN , LOW);
    }
  }
}

// ==== Задача 3: LED2 и отправка байтов ====
// Задача получает счётчик нажатий, отправляет байты в очередь и мигает LED2
void vTaskLed2(void *pvParameters) {
  (void) pvParameters; // Игнорирование неиспользуемого параметра задачи
  int receivedValue; // Переменная для хранения полученного счётчика
  // Вывод сообщения о запуске задачи
  printf("vTaskLed2 запущена\r\n");

  // Бесконечный цикл задачи
  for (;;) {
    // Ожидание значения из очереди xCounterQueue (неограниченное время)
    if (xQueueReceive(xCounterQueue, &receivedValue, portMAX_DELAY) == pdTRUE) {
      // Вывод полученного значения счётчика
      Serial.print("vTaskLed2 получила значение: ");
      Serial.println(receivedValue);

      // Цикл для отправки байтов от 1 до receivedValue в очередь xSerialQueue
      for (int i = 1; i <= receivedValue; i++) {
        // Отправка текущего значения i в очередь
        xQueueSend(xSerialQueue, &i, portMAX_DELAY);
        // Вывод сообщения об отправленном байте
        Serial.print("Отправлен байт: ");
        Serial.println(i);
        // Задержка на 50 мс между отправками
        vTaskDelay(pdMS_TO_TICKS(50));
      }

      // Цикл для мигания светодиодом LED2 receivedValue раз
      for (int i = 0; i < receivedValue; i++) {
        // Включение светодиода LED2
        digitalWrite(LED_GREEN_PIN , HIGH);
        // Задержка на 300 мс (время включения)
        vTaskDelay(pdMS_TO_TICKS(300));
        // Выключение светодиода LED2
        digitalWrite(LED_GREEN_PIN , LOW);
        // Задержка на 500 мс (время выключения)
        vTaskDelay(pdMS_TO_TICKS(500));
      }

      // Отправка завершающего байта 0 в очередь xSerialQueue
      int zero = 0;
      xQueueSend(xSerialQueue, &zero, portMAX_DELAY);
      // Вывод сообщения об отправке байта 0
      printf("Отправлен байт 0\r\n");
    }
  }
}

// ==== Задача 4: Вывод через Serial ====
// Задача получает байты из очереди и выводит их в Serial с форматированием
void vTaskSerial(void *pvParameters) {
  (void) pvParameters; // Игнорирование неиспользуемого параметра задачи
  int receivedByte; // Переменная для хранения полученного байта
  // Вывод сообщения о запуске задачи
  printf("vTaskSerial запущена\r\n");

  // Бесконечный цикл задачи
  for (;;) {
    // Ожидание байта из очереди xSerialQueue с таймаутом 200 мс
    if (xQueueReceive(xSerialQueue, &receivedByte, pdMS_TO_TICKS(200)) == pdTRUE) {
      // Вывод сообщения о полученном байте
      printf("vTaskSerial получила байт: %d\r\n", receivedByte);
      // Проверка, является ли байт нулевым
      if (receivedByte == 0)
        // Вывод пустой строки для разделения вывода
        printf("\r\n");
      else {
        // Вывод ненулевого байта с пробелом
        printf("vTaskSerial получила байт: %d\r\n", receivedByte);
      }
    }
  }
}
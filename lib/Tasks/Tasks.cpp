#include "Tasks.h"
#include "fsm.h"
#include "config.h"

#include <Arduino_FreeRTOS.h>
#include <semphr.h>
#include <Arduino.h>

// ===== Семафоры =====
SemaphoreHandle_t xNSRequestSemaphore;
SemaphoreHandle_t xEWRequestSemaphore;

// ===== Прототипы задач =====
void vTaskTrafficController(void *pvParameters);
void vTaskButtons(void *pvParameters);


// ============================================================================
//                              tasks_start()
// ============================================================================
void tasks_start(void)
{
    // создаём семафоры
    xNSRequestSemaphore = xSemaphoreCreateBinary();
    xEWRequestSemaphore = xSemaphoreCreateBinary();

    // задача FSM
    xTaskCreate(
        vTaskTrafficController,
        "Traffic",
        256,
        NULL,
        2,
        NULL
    );

    // задача кнопок
    xTaskCreate(
        vTaskButtons,
        "Buttons",
        128,
        NULL,
        3,
        NULL
    );
}



// ============================================================================
//                              Задача кнопок
// ============================================================================
void vTaskButtons(void *pvParameters)
{
    bool lastNS = LOW;
    bool lastEW = LOW;

    for (;;)
    {
        bool nsNow = digitalRead(NS_REQ_BTN_PIN);
        bool ewNow = digitalRead(EW_REQ_BTN_PIN);

        // фронт NS
        if (nsNow && !lastNS)
        {
            if (gCurrentState == STATE_EW_GREEN_NS_RED)
            {
                xSemaphoreGive(xNSRequestSemaphore);
                Serial.println("NS button: request accepted");
            }
            else
                Serial.println("NS button: ignored (not red)");
        }

        // фронт EW
        if (ewNow && !lastEW)
        {
            if (gCurrentState == STATE_EW_RED_NS_GREEN)
            {
                xSemaphoreGive(xEWRequestSemaphore);
                Serial.println("EW button: request accepted");
            }
            else
                Serial.println("EW button: ignored (not red)");
        }

        lastNS = nsNow;
        lastEW = ewNow;

        vTaskDelay(pdMS_TO_TICKS(BUTTON_POLL_MS));
    }
}



// ============================================================================
//                              Задача FSM
// ============================================================================
void vTaskTrafficController(void *pvParameters)
{
    TrafficState state = STATE_EW_GREEN_NS_RED;
    static TrafficState prevState = (TrafficState)(-1);

    for (;;)
    {
        // ===== Печать состояния =====
        if (state != prevState)
        {
            switch (state)
            {
                case STATE_EW_GREEN_NS_RED:     Serial.println("STATE: EW_GREEN_NS_RED"); break;
                case STATE_EW_YELLOW_NS_RED:    Serial.println("STATE: EW_YELLOW_NS_RED"); break;
                case STATE_ALL_RED_TO_NS:       Serial.println("STATE: ALL_RED_TO_NS"); break;
                case STATE_EW_RED_NS_GREEN:     Serial.println("STATE: EW_RED_NS_GREEN"); break;
                case STATE_EW_RED_NS_YELLOW:    Serial.println("STATE: EW_RED_NS_YELLOW"); break;
                case STATE_ALL_RED_TO_EW:       Serial.println("STATE: ALL_RED_TO_EW"); break;
            }
            prevState = state;
        }

        // глобальное состояние
        gCurrentState = state;

        // отрисовываем лампы
        fsm_tick(state);


        // ===== ЛОГИКА ПЕРЕХОДОВ =====
        switch (state)
        {
            case STATE_EW_GREEN_NS_RED:
                xSemaphoreTake(xNSRequestSemaphore, portMAX_DELAY);
                state = STATE_EW_YELLOW_NS_RED;
                break;

            case STATE_EW_YELLOW_NS_RED:
                vTaskDelay(pdMS_TO_TICKS(YELLOW_TIME_MS));
                state = STATE_ALL_RED_TO_NS;
                break;

            case STATE_ALL_RED_TO_NS:
                vTaskDelay(pdMS_TO_TICKS(ALL_RED_TIME_MS));
                state = STATE_EW_RED_NS_GREEN;
                break;

            case STATE_EW_RED_NS_GREEN:
                xSemaphoreTake(xEWRequestSemaphore, portMAX_DELAY);
                state = STATE_EW_RED_NS_YELLOW;
                break;

            case STATE_EW_RED_NS_YELLOW:
                vTaskDelay(pdMS_TO_TICKS(YELLOW_TIME_MS));
                state = STATE_ALL_RED_TO_EW;
                break;

            case STATE_ALL_RED_TO_EW:
                vTaskDelay(pdMS_TO_TICKS(ALL_RED_TIME_MS));

                while (xSemaphoreTake(xNSRequestSemaphore, 0) == pdTRUE);
                while (xSemaphoreTake(xEWRequestSemaphore, 0) == pdTRUE);

                state = STATE_EW_GREEN_NS_RED;
                break;
        }
    }
}

#include "config.h"

// Пины светодиодов
const uint8_t EW_GREEN_PIN  = 10;
const uint8_t EW_YELLOW_PIN = 9;
const uint8_t EW_RED_PIN    = 8;

const uint8_t NS_GREEN_PIN  = 7;
const uint8_t NS_YELLOW_PIN = 6;
const uint8_t NS_RED_PIN    = 5;

// Кнопки
const uint8_t NS_REQ_BTN_PIN = 20;
const uint8_t EW_REQ_BTN_PIN = 21;

// Глобальное состояние
volatile TrafficState gCurrentState = STATE_EW_GREEN_NS_RED;

#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// ------ Пины светодиодов ------
extern const uint8_t EW_GREEN_PIN;
extern const uint8_t EW_YELLOW_PIN;
extern const uint8_t EW_RED_PIN;

extern const uint8_t NS_GREEN_PIN;
extern const uint8_t NS_YELLOW_PIN;
extern const uint8_t NS_RED_PIN;

// ------ Пины кнопок ------
extern const uint8_t NS_REQ_BTN_PIN;
extern const uint8_t EW_REQ_BTN_PIN;

// ------ Времена ------
#define YELLOW_TIME_MS     2000
#define ALL_RED_TIME_MS    1000
#define BUTTON_POLL_MS       50

// ------ Состояния ------
typedef enum {
  STATE_EW_GREEN_NS_RED = 0,
  STATE_EW_YELLOW_NS_RED,
  STATE_ALL_RED_TO_NS,

  STATE_EW_RED_NS_GREEN,
  STATE_EW_RED_NS_YELLOW,
  STATE_ALL_RED_TO_EW
} TrafficState;

// глобальное состояние
extern volatile TrafficState gCurrentState;

#endif

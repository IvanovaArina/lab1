#include <Arduino.h>
#include "Tasks.h"
#include "config.h"
#include "lights.h"

void setup() {
  Serial.begin(115200);

  pinMode(EW_GREEN_PIN,  OUTPUT);
  pinMode(EW_YELLOW_PIN, OUTPUT);
  pinMode(EW_RED_PIN,    OUTPUT);

  pinMode(NS_GREEN_PIN,  OUTPUT);
  pinMode(NS_YELLOW_PIN, OUTPUT);
  pinMode(NS_RED_PIN,    OUTPUT);

  pinMode(NS_REQ_BTN_PIN, INPUT);
  pinMode(EW_REQ_BTN_PIN, INPUT);

  // старт задач
  tasks_start();
}

void loop() {
  // пусто — всё делает FreeRTOS
}

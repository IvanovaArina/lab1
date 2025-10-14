
#ifndef CONSECUTIVEOS_H
#define CONSECUTIVEOS_H

#include <Arduino.h>
#include "LedHandler.h"
#include "InputHandler.h"
#include "ButtonHandler.h"
#include "constants.h"

// --- Инициализация задач ---
void tasks_init(void);

// --- Задача 1: переключение красного LED ---
void task_toggleLed(void);

// --- Задача 2: мигающий зелёный LED ---
void task_blinkLed(void);

// --- Задача 3: изменение скорости мигания ---
void task_adjustDelay(void);

// --- Idle отчёт каждые 1 сек ---
void task_idleReport(void);

#endif

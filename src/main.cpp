#include <Arduino.h>
#include <stdio.h>
#include "InputHandler.h"
#include "constants.h"
#include "Commands.h"



void setup() { 
  input_init();
  output_init();
  commands_init();
  printf("Ready. Type: led on  or  led off\r\n");
}

void loop() {
 input_loop();
}

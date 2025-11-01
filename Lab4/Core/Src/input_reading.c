/*
 * input_reading.c
 *
 *  Created on: Oct 30, 2025
 *      Author: hi
 */

#include "input_reading.h"

#define PRESS     GPIO_PIN_SET
#define RELEASE    GPIO_PIN_RESET

static GPIO_PinState buttonBuffer[N0_OF_BUTTONS];
static GPIO_PinState debounceButtonBuffer0[N0_OF_BUTTONS];
static GPIO_PinState debounceButtonBuffer1[N0_OF_BUTTONS];
static GPIO_PinState debounceButtonBuffer2[N0_OF_BUTTONS];

static int buttonFlags[N0_OF_BUTTONS];

void button_reading(){
	for (int i = 0; i < N0_OF_BUTTONS; i++){
		debounceButtonBuffer1[i] = debounceButtonBuffer0[i];
		debounceButtonBuffer2[i] = debounceButtonBuffer1[i];

		switch (i){
		case 0:
			debounceButtonBuffer0[i] = HAL_GPIO_ReadPin(button_GPIO_Port, button_Pin);
		default: break;
		}

		if (debounceButtonBuffer2[i] == debounceButtonBuffer1[i] &&
			debounceButtonBuffer0[i] == debounceButtonBuffer1[i]){
			if (buttonBuffer[i] != debounceButtonBuffer0[i]){
				buttonBuffer[i] = debounceButtonBuffer0[i];
				if (buttonBuffer[i] == PRESS)
					buttonFlags[i] = 1;

			}
		}
	}


};

int isButtonPressed(int index){
	if (index >= N0_OF_BUTTONS) return 0;
	if (buttonFlags[index] == 1) {
		buttonFlags[index] = 0;
		return 1;
	}
	return 0;
}


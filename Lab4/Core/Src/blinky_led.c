/*
 * blinky_led.c
 *
 *  Created on: Oct 30, 2025
 *      Author: hi
 */

#include "blinky_led.h"

void toggle_led_1(){
	HAL_GPIO_TogglePin(led1_GPIO_Port, led1_Pin);
}

void toggle_led_2(){
	HAL_GPIO_TogglePin(led2_GPIO_Port, led2_Pin);
}

void toggle_led_3(){
	HAL_GPIO_TogglePin(led3_GPIO_Port, led3_Pin);
}

void toggle_led_4(){
	HAL_GPIO_TogglePin(led4_GPIO_Port, led4_Pin);
}

void toggle_led_5(){
	HAL_GPIO_TogglePin(led5_GPIO_Port, led5_Pin);
}

void button_led(void){
	if (isButtonPressed(0) == 1){
		HAL_GPIO_TogglePin(led6_GPIO_Port, led6_Pin);
	}
}

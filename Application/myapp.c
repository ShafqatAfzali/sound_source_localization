#include "main.h"
#include "myapp.h"
#include "dsp.h"
#include "led.h"
#include <stdio.h>
#include <string.h>
#include "usart.h"
#include "print.h"


void myapp(){
	//HAL_GPIO_TogglePin(Test_LED_GPIO_Port,Test_LED_Pin);
	//HAL_Delay(500);
	print("starting process: \n");

	LED_INIT();
	DSP_INIT();
}

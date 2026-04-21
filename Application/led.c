#include "led.h"
#include "print.h"
#include "arm_math.h"
#include <stdio.h>


osMessageQueueId_t angle_queue_id;
osEventFlagsId_t led_flag;


void LED_thread(){

	float32_t my_angle;
	while(1){

		if(osMessageQueueGet(angle_queue_id, &my_angle, NULL, osWaitForever) == osOK){
			print("%.3f\n",my_angle);

			if(my_angle>=0.0f && my_angle<=40.0f){

				HAL_GPIO_WritePin(LED_1_GPIO_Port, LED_1_Pin, 1);
				HAL_GPIO_WritePin(LED_2_GPIO_Port, LED_2_Pin, 0);
				HAL_GPIO_WritePin(LED_3_GPIO_Port, LED_3_Pin, 0);
				HAL_GPIO_WritePin(LED_4_GPIO_Port, LED_4_Pin, 0);


			} else if(my_angle>40.0f && my_angle<80.0f){

				HAL_GPIO_WritePin(LED_1_GPIO_Port, LED_1_Pin, 0);
				HAL_GPIO_WritePin(LED_2_GPIO_Port, LED_2_Pin, 1);
				HAL_GPIO_WritePin(LED_3_GPIO_Port, LED_3_Pin, 0);
				HAL_GPIO_WritePin(LED_4_GPIO_Port, LED_4_Pin, 0);

			} else if(my_angle>=80.0f && my_angle<=100.0f){

				HAL_GPIO_WritePin(LED_1_GPIO_Port, LED_1_Pin, 0);
				HAL_GPIO_WritePin(LED_2_GPIO_Port, LED_2_Pin, 1);
				HAL_GPIO_WritePin(LED_3_GPIO_Port, LED_3_Pin, 1);
				HAL_GPIO_WritePin(LED_4_GPIO_Port, LED_4_Pin, 0);

			} else if(my_angle>100.0f && my_angle<=140.0f){

				HAL_GPIO_WritePin(LED_1_GPIO_Port, LED_1_Pin, 0);
				HAL_GPIO_WritePin(LED_2_GPIO_Port, LED_2_Pin, 0);
				HAL_GPIO_WritePin(LED_3_GPIO_Port, LED_3_Pin, 1);
				HAL_GPIO_WritePin(LED_4_GPIO_Port, LED_4_Pin, 0);

			} else if(my_angle>140.0f && my_angle<=180.0f){

				HAL_GPIO_WritePin(LED_1_GPIO_Port, LED_1_Pin, 0);
				HAL_GPIO_WritePin(LED_2_GPIO_Port, LED_2_Pin, 0);
				HAL_GPIO_WritePin(LED_3_GPIO_Port, LED_3_Pin, 0);
				HAL_GPIO_WritePin(LED_4_GPIO_Port, LED_4_Pin, 1);

			} else{
				//print("angle is out of bound\n");
			}


		}

		//osDelay(1000);
		osEventFlagsSet(led_flag, 0x04);
	}
}



void LED_INIT(){
	led_flag=osEventFlagsNew(NULL);

	osThreadAttr_t led_attr = {.name = "led_thread", .priority = osPriorityNormal, .stack_size = 1024};
	osThreadNew(LED_thread, NULL, &led_attr);

	angle_queue_id = osMessageQueueNew(32, sizeof(float32_t), NULL);


    //HAL_DAC_Start_DMA(&hdac, DAC_CHANNEL_1, (uint32_t*)dac1_buffer, xx_length, DAC_ALIGN_12B_R);
}



osMessageQueueId_t get_led_mesg_queue_id(){
	return angle_queue_id;
}

osEventFlagsId_t get_led_flag_id(){
	return led_flag;
}





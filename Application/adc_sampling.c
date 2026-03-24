#include "adc_sampling.h"
#include "adc.h"
#include "dac.h"
#include "print.h"
#include "cmsis_os2.h"
#include "tim.h"
#include "arm_math.h"
#include <stdio.h>
#include "my_cc.h"
#include "fir_coeffs_30k.h"
#include "fir_coeffs_60k.h"
#include "fir_coeffs_180k.h"
#include "fir_coeffs_360k.h"
#include "fir_coeffs_450k.h"

//#include "gcc_phat.h"



#define internal_length (xx_length+hn_length-1)

//uint8 fordi vi har 8bit nøysktighet på adc
uint32_t xx1[xx_length];
uint32_t xx2[xx_length];
float32_t xx1_conv[xx_length];
float32_t xx2_conv[xx_length];
float32_t yy1[xx_length];
float32_t yy2[xx_length];

float32_t internal_buff1[internal_length];
float32_t internal_buff2[internal_length];
arm_fir_instance_f32 lp_filter1;
arm_fir_instance_f32 lp_filter2;
osEventFlagsId_t dma_flag;
osEventFlagsId_t filter_flag;
osMessageQueueId_t angle_queue_id;




//#define DAC_BUFFER_SIZE xx_length  // Use same size as ADC
//uint16_t dac1_buffer[DAC_BUFFER_SIZE];  // For DAC channel 1
//uint16_t dac2_buffer[DAC_BUFFER_SIZE];  // For DAC channel 2 (if using)



void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc){
	if(hadc == &hadc1){
			osEventFlagsSet(dma_flag, 0x01);
	}
}


void main_thread(){
	HAL_TIM_Base_Start(&htim2);
	HAL_ADC_Start_DMA(&hadc1, xx1, xx_length);
	HAL_ADC_Start_DMA(&hadc2, xx2, xx_length);

	while(1){
		osEventFlagsWait(dma_flag, 0x01, osFlagsWaitAny, osWaitForever);
		//normaliserer her slik at 1.65V=0
		//ps 2^12 (12bit adc)/2=2048
		for(int i=0;i<xx_length;i++){
			//xx1*VREF/2^12
			xx1_conv[i] = ((float32_t)xx1[i] - 2048.0f) / 2048.0f;
			xx2_conv[i] = ((float32_t)xx2[i] - 2048.0f) / 2048.0f;
		}


		//tar vekk DC verdier i signalet siden ingen høypass filter
		//xi-x_hat for alle x
		float32_t mean1 = 0;
		float32_t mean2 = 0;
		for(int i=0;i<xx_length;i++){
			mean1 += xx1_conv[i];
			mean2 += xx2_conv[i];
		}

		mean1 /= xx_length;
		mean2 /= xx_length;
		for(int i=0;i<xx_length;i++){
			xx1_conv[i] -= mean1;
			xx2_conv[i] -= mean2;
		}



		arm_fir_f32(&lp_filter1, xx1_conv, yy1, xx_length);
		arm_fir_f32(&lp_filter2, xx2_conv, yy2, xx_length);

		float32_t delta_t=kryss_korrelasjon_dt(yy1, yy2);
		//float32_t delta_t=gcc_phat(yy1, yy2);
		float32_t vinkel=find_angle(delta_t);
		osMessageQueuePut(angle_queue_id, &vinkel, 0, 0);
		HAL_ADC_Start_DMA(&hadc1, xx1, xx_length);
		HAL_ADC_Start_DMA(&hadc2, xx2, xx_length);
		//osDelay(1000);

		/* Convert to int16 */
		/*
		for(int i=0;i<xx_length;i++){

			yy1_conv[i] = (int16_t)(yy1[i] * 32767.0f);
			yy2_conv[i] = (int16_t)(yy2[i] * 32767.0f);

		}

        for(int i=0;i<xx_length;i++){
            // Kart fra [-1.0, 1.0] til [0, 4095]
            // +1.0 for å få [0, 2.0], så /2 for [0,1.0], så *4095
            float32_t dac_val = (yy1[i] + 1.0f) * 0.5f * 4095.0f;

            // Begrens til gyldig område
            if(dac_val < 0) dac_val = 0;
            if(dac_val > 4095) dac_val = 4095;

            dac1_buffer[i] = (uint16_t)dac_val;

            // Gjør det samme for kanal 2 hvis du bruker den
            float32_t dac_val2 = (yy2[i] + 1.0f) * 0.5f * 4095.0f;
            if(dac_val2 < 0) dac_val2 = 0;
            if(dac_val2 > 4095) dac_val2 = 4095;
            dac2_buffer[i] = (uint16_t)dac_val2;
        }


        HAL_DAC_Start_DMA(&hdac, DAC_CHANNEL_1, (uint32_t*)dac1_buffer, xx_length, DAC_ALIGN_12B_R);
        */
	}
}



void led_visual_thread(){

	float32_t my_angle;
	while(1){

		if(osMessageQueueGet(angle_queue_id, &my_angle, NULL, osWaitForever) == osOK){
			print("angle: %.3f\n",my_angle);

			if(my_angle>=0.0f && my_angle<=45.0f){

				HAL_GPIO_WritePin(LED_1_GPIO_Port, LED_1_Pin, 1);
				HAL_GPIO_WritePin(LED_2_GPIO_Port, LED_2_Pin, 0);
				HAL_GPIO_WritePin(LED_3_GPIO_Port, LED_3_Pin, 0);
				HAL_GPIO_WritePin(LED_4_GPIO_Port, LED_4_Pin, 0);


			} else if(my_angle>45.0f && my_angle<84.0f){

				HAL_GPIO_WritePin(LED_1_GPIO_Port, LED_1_Pin, 0);
				HAL_GPIO_WritePin(LED_2_GPIO_Port, LED_2_Pin, 1);
				HAL_GPIO_WritePin(LED_3_GPIO_Port, LED_3_Pin, 0);
				HAL_GPIO_WritePin(LED_4_GPIO_Port, LED_4_Pin, 0);

			} else if(my_angle>=84.0f && my_angle<=100.0f){

				HAL_GPIO_WritePin(LED_1_GPIO_Port, LED_1_Pin, 0);
				HAL_GPIO_WritePin(LED_2_GPIO_Port, LED_2_Pin, 1);
				HAL_GPIO_WritePin(LED_3_GPIO_Port, LED_3_Pin, 1);
				HAL_GPIO_WritePin(LED_4_GPIO_Port, LED_4_Pin, 0);

			} else if(my_angle>100.0f && my_angle<=135.0f){

				HAL_GPIO_WritePin(LED_1_GPIO_Port, LED_1_Pin, 0);
				HAL_GPIO_WritePin(LED_2_GPIO_Port, LED_2_Pin, 0);
				HAL_GPIO_WritePin(LED_3_GPIO_Port, LED_3_Pin, 1);
				HAL_GPIO_WritePin(LED_4_GPIO_Port, LED_4_Pin, 0);

			} else if(my_angle>135.0f && my_angle<=190.0f){

				HAL_GPIO_WritePin(LED_1_GPIO_Port, LED_1_Pin, 0);
				HAL_GPIO_WritePin(LED_2_GPIO_Port, LED_2_Pin, 0);
				HAL_GPIO_WritePin(LED_3_GPIO_Port, LED_3_Pin, 0);
				HAL_GPIO_WritePin(LED_4_GPIO_Port, LED_4_Pin, 1);

			}


		}

		//osDelay(1000);
	}
}




void ADC_INIT(){

	dma_flag = osEventFlagsNew(NULL);
	arm_fir_init_f32(&lp_filter1, hn_length, fir_coeffs_f32_450k, internal_buff1, xx_length);
	arm_fir_init_f32(&lp_filter2, hn_length, fir_coeffs_f32_450k, internal_buff2, xx_length);

	//arm_rfft_fast_init_f32(&fft_instance, (2*xx_length));

	osThreadAttr_t led_attr = {.name = "led_thread", .priority = osPriorityNormal, .stack_size = 1024};
	osThreadNew(led_visual_thread, NULL, &led_attr);

	osThreadAttr_t main_attr = {.name = "main_thread", .priority = osPriorityHigh, .stack_size = 1024 };
	osThreadNew(main_thread, NULL, &main_attr);

	angle_queue_id = osMessageQueueNew(32, sizeof(float32_t), NULL);


    //HAL_DAC_Start_DMA(&hdac, DAC_CHANNEL_1, (uint32_t*)dac1_buffer, xx_length, DAC_ALIGN_12B_R);
}








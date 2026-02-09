#include "main.h"
#include "adc_sampling.h"
#include "adc.h"


void ADC_INIT(void){
	HAL_ADC_Start_IT(&hadc1);
};


HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc){

}


HAL_ADC_IRQHandler(ADC_HandleTypeDef *hadc){

}

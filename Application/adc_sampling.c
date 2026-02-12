#include "main.h"
#include "adc_sampling.h"
#include "adc.h"
#include "print.h"
#include "cmsis_os2.h"
#include "tim.h"
#include <stdbool.h>

//timer auto reload reg er satt til 7499+1 som gir frekvens 12kHz
//dvs at vi får 12 kbytes/s
//endrer denne her etter å ha implementert FIR filteret
#define adc_dma_buff_size 12000

uint8_t adc_dma_buff[adc_dma_buff_size]; //uimt8 fordi vi har 8bit nøysktighet på adc
osThreadId_t filter_thread_id;

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc) {
    if(hadc == &hadc1) {
        osThreadFlagsSet(filter_thread_id, 0x01);
    }
}


void FIR_filter(){
	HAL_TIM_Base_Start(&htim2);

    HAL_ADC_Start_DMA(&hadc1, (uint32_t*)adc_dma_buff, adc_dma_buff_size);

	while (true){
		uint32_t this_flag = osThreadFlagsWait(0x01, osFlagsWaitAny, osWaitForever);
		if(this_flag & 0x01){
		    uint32_t sum = 0;

		    // finner sum
		    for (int i = 0; i < adc_dma_buff_size; i++) {
		        sum += adc_dma_buff[i];
		    }

		    uint32_t average = sum / (uint32_t)adc_dma_buff_size;

		    print("average:  %d\n", average);
		    print("value in the middle: %d\n", adc_dma_buff[6000]);

		    osDelay(1000);
		}
	}

}

void ADC_INIT() {

    const osThreadAttr_t filter_thread_attr = {
        .name = "FIR_filter_thread",
        .stack_size = 14000,//endrer denne senere senere basert på FIR filteret
        .priority = osPriorityNormal,
    };

    filter_thread_id = osThreadNew(FIR_filter, NULL, &filter_thread_attr);


}











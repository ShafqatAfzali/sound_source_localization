#ifndef led_thread_
#define led_thread_

#include "main.h"
#include "cmsis_os2.h"


void LED_INIT();
osMessageQueueId_t get_led_mesg_queue_id();
osEventFlagsId_t get_led_flag_id();

#endif

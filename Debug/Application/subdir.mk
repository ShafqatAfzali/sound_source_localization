################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Application/adc_sampling.c \
../Application/gcc_phat.c \
../Application/my_cc.c \
../Application/myapp.c \
../Application/print.c 

OBJS += \
./Application/adc_sampling.o \
./Application/gcc_phat.o \
./Application/my_cc.o \
./Application/myapp.o \
./Application/print.o 

C_DEPS += \
./Application/adc_sampling.d \
./Application/gcc_phat.d \
./Application/my_cc.d \
./Application/myapp.d \
./Application/print.d 


# Each subdirectory must supply rules for building sources it contributes
Application/%.o Application/%.su Application/%.cyclo: ../Application/%.c Application/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F446xx -DARM_MATH_CM4 -c -I../Application -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../Middlewares/Third_Party/FreeRTOS/Source/include -I../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2 -I../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM4F -I../Middlewares/ST/ARM/DSP/Inc -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Application

clean-Application:
	-$(RM) ./Application/adc_sampling.cyclo ./Application/adc_sampling.d ./Application/adc_sampling.o ./Application/adc_sampling.su ./Application/gcc_phat.cyclo ./Application/gcc_phat.d ./Application/gcc_phat.o ./Application/gcc_phat.su ./Application/my_cc.cyclo ./Application/my_cc.d ./Application/my_cc.o ./Application/my_cc.su ./Application/myapp.cyclo ./Application/myapp.d ./Application/myapp.o ./Application/myapp.su ./Application/print.cyclo ./Application/print.d ./Application/print.o ./Application/print.su

.PHONY: clean-Application


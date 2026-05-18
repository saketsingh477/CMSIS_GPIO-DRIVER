################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Drivers/GPIO/src/gpio.c 

OBJS += \
./Core/Drivers/GPIO/src/gpio.o 

C_DEPS += \
./Core/Drivers/GPIO/src/gpio.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Drivers/GPIO/src/%.o Core/Drivers/GPIO/src/%.su Core/Drivers/GPIO/src/%.cyclo: ../Core/Drivers/GPIO/src/%.c Core/Drivers/GPIO/src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DSTM32F401xE -DDEBUG -DSTM32 -DSTM32F4 -c -I../Core/Drivers/GPIO/inc -ICore/Drivers/GPIO/src -I"C:/Users/Saket/STM32CubeIDE/workspace_1.19.0/STM32Cube_FW_F4_V1.28.0/Drivers/CMSIS/Include" -I"C:/Users/Saket/STM32CubeIDE/workspace_1.19.0/STM32Cube_FW_F4_V1.28.0/Drivers/CMSIS/Device/ST/STM32F4xx/Include" -I../Core/Drivers/GPIO/port -I../Inc -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Drivers-2f-GPIO-2f-src

clean-Core-2f-Drivers-2f-GPIO-2f-src:
	-$(RM) ./Core/Drivers/GPIO/src/gpio.cyclo ./Core/Drivers/GPIO/src/gpio.d ./Core/Drivers/GPIO/src/gpio.o ./Core/Drivers/GPIO/src/gpio.su

.PHONY: clean-Core-2f-Drivers-2f-GPIO-2f-src


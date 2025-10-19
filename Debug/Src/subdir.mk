################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (10.3-2021.10)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Src/GPIO_driver.c \
../Src/main.c \
../Src/system_init.c \
../Src/usbd_driver.c \
../Src/usbd_framework.c 

OBJS += \
./Src/GPIO_driver.o \
./Src/main.o \
./Src/system_init.o \
./Src/usbd_driver.o \
./Src/usbd_framework.o 

C_DEPS += \
./Src/GPIO_driver.d \
./Src/main.d \
./Src/system_init.d \
./Src/usbd_driver.d \
./Src/usbd_framework.d 


# Each subdirectory must supply rules for building sources it contributes
Src/%.o Src/%.su: ../Src/%.c Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F407G_DISC1 -DSTM32F4 -DSTM32F407VGTx -DSTM32F407xx -c -I../Inc -I"D:/Workspace/ARM_course/USB_device/Inc/CMSIS/Include" -I"D:/Workspace/ARM_course/USB_device/Inc/CMSIS/Device/ST/STM32F4xx/Include" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Src

clean-Src:
	-$(RM) ./Src/GPIO_driver.d ./Src/GPIO_driver.o ./Src/GPIO_driver.su ./Src/main.d ./Src/main.o ./Src/main.su ./Src/system_init.d ./Src/system_init.o ./Src/system_init.su ./Src/usbd_driver.d ./Src/usbd_driver.o ./Src/usbd_driver.su ./Src/usbd_framework.d ./Src/usbd_framework.o ./Src/usbd_framework.su

.PHONY: clean-Src


################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (11.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/Project/GNSS/NMEA.c \
../Core/Src/Project/GNSS/uartProc_GNSS.c 

OBJS += \
./Core/Src/Project/GNSS/NMEA.o \
./Core/Src/Project/GNSS/uartProc_GNSS.o 

C_DEPS += \
./Core/Src/Project/GNSS/NMEA.d \
./Core/Src/Project/GNSS/uartProc_GNSS.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/Project/GNSS/%.o Core/Src/Project/GNSS/%.su Core/Src/Project/GNSS/%.cyclo: ../Core/Src/Project/GNSS/%.c Core/Src/Project/GNSS/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Core-2f-Src-2f-Project-2f-GNSS

clean-Core-2f-Src-2f-Project-2f-GNSS:
	-$(RM) ./Core/Src/Project/GNSS/NMEA.cyclo ./Core/Src/Project/GNSS/NMEA.d ./Core/Src/Project/GNSS/NMEA.o ./Core/Src/Project/GNSS/NMEA.su ./Core/Src/Project/GNSS/uartProc_GNSS.cyclo ./Core/Src/Project/GNSS/uartProc_GNSS.d ./Core/Src/Project/GNSS/uartProc_GNSS.o ./Core/Src/Project/GNSS/uartProc_GNSS.su

.PHONY: clean-Core-2f-Src-2f-Project-2f-GNSS


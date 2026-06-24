################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/IOT_Task_entry.c \
../src/Main_Task_entry.c \
../src/USB_Task_entry.c \
../src/analog.c \
../src/comman.c \
../src/ds3231.c \
../src/dwin_lcd.c \
../src/hal_warmstart.c \
../src/rs485_one.c \
../src/rs485_two.c \
../src/simcom_iot.c \
../src/w25qxx.c 

C_DEPS += \
./src/IOT_Task_entry.d \
./src/Main_Task_entry.d \
./src/USB_Task_entry.d \
./src/analog.d \
./src/comman.d \
./src/ds3231.d \
./src/dwin_lcd.d \
./src/hal_warmstart.d \
./src/rs485_one.d \
./src/rs485_two.d \
./src/simcom_iot.d \
./src/w25qxx.d 

OBJS += \
./src/IOT_Task_entry.o \
./src/Main_Task_entry.o \
./src/USB_Task_entry.o \
./src/analog.o \
./src/comman.o \
./src/ds3231.o \
./src/dwin_lcd.o \
./src/hal_warmstart.o \
./src/rs485_one.o \
./src/rs485_two.o \
./src/simcom_iot.o \
./src/w25qxx.o 

SREC += \
RA4M2_FreeRTOS_DEMO_V3.srec 

MAP += \
RA4M2_FreeRTOS_DEMO_V3.map 


# Each subdirectory must supply rules for building sources it contributes
src/%.o: ../src/%.c
	$(file > $@.in,-mcpu=cortex-m33 -mthumb -mfloat-abi=hard -mfpu=fpv5-sp-d16 -O2 -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-strict-aliasing -Wunused -Wuninitialized -Wall -Wextra -Wmissing-declarations -Wconversion -Wpointer-arith -Wshadow -Wlogical-op -Waggregate-return -Wfloat-equal -g -D_RENESAS_RA_ -D_RA_CORE=CM33 -D_RA_ORDINAL=1 -I"C:/Users/swase/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V3/ra_gen" -I"C:/Users/swase/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V3/src" -I"." -I"C:/Users/swase/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V3/ra_cfg/fsp_cfg/bsp" -I"C:/Users/swase/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V3/ra_cfg/fsp_cfg" -I"C:/Users/swase/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V3/ra_cfg/aws" -I"C:/Users/swase/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V3/src" -I"C:/Users/swase/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V3/ra/fsp/inc" -I"C:/Users/swase/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V3/ra/fsp/inc/api" -I"C:/Users/swase/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V3/ra/fsp/inc/instances" -I"C:/Users/swase/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V3/ra/fsp/src/rm_freertos_port" -I"C:/Users/swase/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V3/ra/aws/FreeRTOS/FreeRTOS/Source/include" -I"C:/Users/swase/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V3/ra/arm/CMSIS_6/CMSIS/Core/Include" -I"C:/Users/swase/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V3/ra_cfg/freertos" -I"C:/Users/swase/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V3/ra_cfg/fsp_cfg/middleware" -I"C:/Users/swase/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V3/ra_cfg/driver" -I"C:/Users/swase/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V3/ra/fsp/src/r_usb_basic/src/driver/inc" -I"C:/Users/swase/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V3/ra/freertos/Lab-Project-FreeRTOS-FAT/include" -std=c99 -Wno-stringop-overflow -Wno-format-truncation --param=min-pagesize=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" -x c "$<")
	@echo Building file: $< && arm-none-eabi-gcc @"$@.in"


################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../ra/aws/FreeRTOS/FreeRTOS/Source/event_groups.c \
../ra/aws/FreeRTOS/FreeRTOS/Source/list.c \
../ra/aws/FreeRTOS/FreeRTOS/Source/queue.c \
../ra/aws/FreeRTOS/FreeRTOS/Source/stream_buffer.c \
../ra/aws/FreeRTOS/FreeRTOS/Source/tasks.c \
../ra/aws/FreeRTOS/FreeRTOS/Source/timers.c 

C_DEPS += \
./ra/aws/FreeRTOS/FreeRTOS/Source/event_groups.d \
./ra/aws/FreeRTOS/FreeRTOS/Source/list.d \
./ra/aws/FreeRTOS/FreeRTOS/Source/queue.d \
./ra/aws/FreeRTOS/FreeRTOS/Source/stream_buffer.d \
./ra/aws/FreeRTOS/FreeRTOS/Source/tasks.d \
./ra/aws/FreeRTOS/FreeRTOS/Source/timers.d 

OBJS += \
./ra/aws/FreeRTOS/FreeRTOS/Source/event_groups.o \
./ra/aws/FreeRTOS/FreeRTOS/Source/list.o \
./ra/aws/FreeRTOS/FreeRTOS/Source/queue.o \
./ra/aws/FreeRTOS/FreeRTOS/Source/stream_buffer.o \
./ra/aws/FreeRTOS/FreeRTOS/Source/tasks.o \
./ra/aws/FreeRTOS/FreeRTOS/Source/timers.o 

SREC += \
RA4M2_FreeRTOS_DEMO_V2.srec 

MAP += \
RA4M2_FreeRTOS_DEMO_V2.map 


# Each subdirectory must supply rules for building sources it contributes
ra/aws/FreeRTOS/FreeRTOS/Source/%.o: ../ra/aws/FreeRTOS/FreeRTOS/Source/%.c
	$(file > $@.in,-mcpu=cortex-m33 -mthumb -mfloat-abi=hard -mfpu=fpv5-sp-d16 -O2 -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-strict-aliasing -Wunused -Wuninitialized -Wall -Wextra -Wmissing-declarations -Wconversion -Wpointer-arith -Wshadow -Wlogical-op -Waggregate-return -Wfloat-equal -g -D_RENESAS_RA_ -D_RA_CORE=CM33 -D_RA_ORDINAL=1 -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/ra_gen" -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/src" -I"." -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/ra_cfg/fsp_cfg/bsp" -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/ra_cfg/fsp_cfg" -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/ra_cfg/aws" -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/src" -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/ra/fsp/inc" -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/ra/fsp/inc/api" -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/ra/fsp/inc/instances" -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/ra/fsp/src/rm_freertos_port" -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/ra/aws/FreeRTOS/FreeRTOS/Source/include" -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/ra/arm/CMSIS_6/CMSIS/Core/Include" -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/ra_cfg/freertos" -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/ra_cfg/fsp_cfg/middleware" -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/ra_cfg/driver" -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/ra/fsp/src/r_usb_basic/src/driver/inc" -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/ra/freertos/Lab-Project-FreeRTOS-FAT/include" -std=c99 -Wno-stringop-overflow -Wno-format-truncation -w --param=min-pagesize=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" -x c "$<")
	@echo Building file: $< && arm-none-eabi-gcc @"$@.in"


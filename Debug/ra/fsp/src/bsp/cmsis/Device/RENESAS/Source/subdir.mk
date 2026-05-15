################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../ra/fsp/src/bsp/cmsis/Device/RENESAS/Source/startup.c \
../ra/fsp/src/bsp/cmsis/Device/RENESAS/Source/system.c 

C_DEPS += \
./ra/fsp/src/bsp/cmsis/Device/RENESAS/Source/startup.d \
./ra/fsp/src/bsp/cmsis/Device/RENESAS/Source/system.d 

OBJS += \
./ra/fsp/src/bsp/cmsis/Device/RENESAS/Source/startup.o \
./ra/fsp/src/bsp/cmsis/Device/RENESAS/Source/system.o 

SREC += \
RA4M2_FreeRTOS_DEMO_V2.srec 

MAP += \
RA4M2_FreeRTOS_DEMO_V2.map 


# Each subdirectory must supply rules for building sources it contributes
ra/fsp/src/bsp/cmsis/Device/RENESAS/Source/%.o: ../ra/fsp/src/bsp/cmsis/Device/RENESAS/Source/%.c
	$(file > $@.in,-mcpu=cortex-m33 -mthumb -mfloat-abi=hard -mfpu=fpv5-sp-d16 -O2 -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-strict-aliasing -Wunused -Wuninitialized -Wall -Wextra -Wmissing-declarations -Wconversion -Wpointer-arith -Wshadow -Wlogical-op -Waggregate-return -Wfloat-equal -g -D_RENESAS_RA_ -D_RA_CORE=CM33 -D_RA_ORDINAL=1 -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/ra_gen" -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/src" -I"." -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/ra_cfg/fsp_cfg/bsp" -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/ra_cfg/fsp_cfg" -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/ra_cfg/aws" -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/src" -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/ra/fsp/inc" -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/ra/fsp/inc/api" -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/ra/fsp/inc/instances" -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/ra/fsp/src/rm_freertos_port" -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/ra/aws/FreeRTOS/FreeRTOS/Source/include" -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/ra/arm/CMSIS_6/CMSIS/Core/Include" -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/ra_cfg/freertos" -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/ra_cfg/fsp_cfg/middleware" -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/ra_cfg/driver" -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/ra/fsp/src/r_usb_basic/src/driver/inc" -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/ra/freertos/Lab-Project-FreeRTOS-FAT/include" -std=c99 -Wno-stringop-overflow -Wno-format-truncation --param=min-pagesize=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" -x c "$<")
	@echo Building file: $< && arm-none-eabi-gcc @"$@.in"


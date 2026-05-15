################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../ra/freertos/Lab-Project-FreeRTOS-FAT/ff_crc.c \
../ra/freertos/Lab-Project-FreeRTOS-FAT/ff_dir.c \
../ra/freertos/Lab-Project-FreeRTOS-FAT/ff_error.c \
../ra/freertos/Lab-Project-FreeRTOS-FAT/ff_fat.c \
../ra/freertos/Lab-Project-FreeRTOS-FAT/ff_file.c \
../ra/freertos/Lab-Project-FreeRTOS-FAT/ff_format.c \
../ra/freertos/Lab-Project-FreeRTOS-FAT/ff_ioman.c \
../ra/freertos/Lab-Project-FreeRTOS-FAT/ff_memory.c \
../ra/freertos/Lab-Project-FreeRTOS-FAT/ff_stdio.c \
../ra/freertos/Lab-Project-FreeRTOS-FAT/ff_string.c \
../ra/freertos/Lab-Project-FreeRTOS-FAT/ff_sys.c \
../ra/freertos/Lab-Project-FreeRTOS-FAT/ff_time.c 

C_DEPS += \
./ra/freertos/Lab-Project-FreeRTOS-FAT/ff_crc.d \
./ra/freertos/Lab-Project-FreeRTOS-FAT/ff_dir.d \
./ra/freertos/Lab-Project-FreeRTOS-FAT/ff_error.d \
./ra/freertos/Lab-Project-FreeRTOS-FAT/ff_fat.d \
./ra/freertos/Lab-Project-FreeRTOS-FAT/ff_file.d \
./ra/freertos/Lab-Project-FreeRTOS-FAT/ff_format.d \
./ra/freertos/Lab-Project-FreeRTOS-FAT/ff_ioman.d \
./ra/freertos/Lab-Project-FreeRTOS-FAT/ff_memory.d \
./ra/freertos/Lab-Project-FreeRTOS-FAT/ff_stdio.d \
./ra/freertos/Lab-Project-FreeRTOS-FAT/ff_string.d \
./ra/freertos/Lab-Project-FreeRTOS-FAT/ff_sys.d \
./ra/freertos/Lab-Project-FreeRTOS-FAT/ff_time.d 

OBJS += \
./ra/freertos/Lab-Project-FreeRTOS-FAT/ff_crc.o \
./ra/freertos/Lab-Project-FreeRTOS-FAT/ff_dir.o \
./ra/freertos/Lab-Project-FreeRTOS-FAT/ff_error.o \
./ra/freertos/Lab-Project-FreeRTOS-FAT/ff_fat.o \
./ra/freertos/Lab-Project-FreeRTOS-FAT/ff_file.o \
./ra/freertos/Lab-Project-FreeRTOS-FAT/ff_format.o \
./ra/freertos/Lab-Project-FreeRTOS-FAT/ff_ioman.o \
./ra/freertos/Lab-Project-FreeRTOS-FAT/ff_memory.o \
./ra/freertos/Lab-Project-FreeRTOS-FAT/ff_stdio.o \
./ra/freertos/Lab-Project-FreeRTOS-FAT/ff_string.o \
./ra/freertos/Lab-Project-FreeRTOS-FAT/ff_sys.o \
./ra/freertos/Lab-Project-FreeRTOS-FAT/ff_time.o 

SREC += \
RA4M2_FreeRTOS_DEMO_V2.srec 

MAP += \
RA4M2_FreeRTOS_DEMO_V2.map 


# Each subdirectory must supply rules for building sources it contributes
ra/freertos/Lab-Project-FreeRTOS-FAT/%.o: ../ra/freertos/Lab-Project-FreeRTOS-FAT/%.c
	$(file > $@.in,-mcpu=cortex-m33 -mthumb -mfloat-abi=hard -mfpu=fpv5-sp-d16 -O2 -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-strict-aliasing -Wunused -Wuninitialized -Wall -Wextra -Wmissing-declarations -Wconversion -Wpointer-arith -Wshadow -Wlogical-op -Waggregate-return -Wfloat-equal -g -D_RENESAS_RA_ -D_RA_CORE=CM33 -D_RA_ORDINAL=1 -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/ra_gen" -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/src" -I"." -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/ra_cfg/fsp_cfg/bsp" -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/ra_cfg/fsp_cfg" -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/ra_cfg/aws" -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/src" -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/ra/fsp/inc" -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/ra/fsp/inc/api" -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/ra/fsp/inc/instances" -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/ra/fsp/src/rm_freertos_port" -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/ra/aws/FreeRTOS/FreeRTOS/Source/include" -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/ra/arm/CMSIS_6/CMSIS/Core/Include" -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/ra_cfg/freertos" -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/ra_cfg/fsp_cfg/middleware" -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/ra_cfg/driver" -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/ra/fsp/src/r_usb_basic/src/driver/inc" -I"C:/Users/My Lenovo/e2_studio/workspace/RA4M2_FreeRTOS_DEMO_V2/ra/freertos/Lab-Project-FreeRTOS-FAT/include" -std=c99 -Wno-stringop-overflow -Wno-format-truncation -w --param=min-pagesize=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" -x c "$<")
	@echo Building file: $< && arm-none-eabi-gcc @"$@.in"


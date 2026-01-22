PROJECT = LED1
BUILD_DIR = build

CC = C:/arm-gcc/bin/arm-none-eabi-gcc
OBJCOPY = C:/arm-gcc/bin/arm-none-eabi-objcopy
SIZE = C:/arm-gcc/bin/arm-none-eabi-size

CFLAGS = -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16
CFLAGS += -O0 -g -Wall
CFLAGS += -ffunction-sections -fdata-sections
CFLAGS += -DSTM32F429xx

INC_DIRS = -ICore/Inc \
           -IDrivers/CMSIS/Device/ST/STM32F4xx/Include \
           -IDrivers/CMSIS/Include

# ТОЛЬКО эти 2 файла
SRCS = Core/Src/main_fixed.c \
       Core/Startup/startup_fixed.s

LDFLAGS = -TSTM32F429ZITX_FLASH.ld
LDFLAGS += -Wl,--gc-sections
LDFLAGS += -specs=nosys.specs
LDFLAGS += -lc -lm -lnosys

all: $(BUILD_DIR)/$(PROJECT).bin

$(BUILD_DIR)/$(PROJECT).bin: $(BUILD_DIR)/$(PROJECT).elf
	$(OBJCOPY) -O binary $< $@
	@echo [SUCCESS] Binary created: $@
	@echo [SIZE] Memory usage:
	$(SIZE) $(BUILD_DIR)/$(PROJECT).elf

$(BUILD_DIR)/$(PROJECT).elf: $(SRCS)
	@echo [BUILD] Compiling and linking...
	@if not exist $(BUILD_DIR) mkdir $(BUILD_DIR)
	$(CC) $(CFLAGS) $(INC_DIRS) $(LDFLAGS) $^ -o $@

clean:
	@echo [CLEAN] Removing build directory...
	@if exist $(BUILD_DIR) rmdir /s /q $(BUILD_DIR)
	@echo [CLEAN] Done.

.PHONY: all clean
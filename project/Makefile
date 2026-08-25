# Compiler și Flags
CC = arm-none-eabi-gcc
LD = arm-none-eabi-ld
OBJCOPY = arm-none-eabi-objcopy
SIZE = arm-none-eabi-size

# Directoare
SRC_DIR = Drivers/Src
INC_DIR = Drivers/Inc
STARTUP_DIR = Startup
BUILD_DIR = build

# MCU și Flags
MCU = cortex-m4
FPU = fpv4-sp-d16
FLOAT_ABI = softfp
DEFINES = -DSTM32F401xx -DUSE_HAL_DRIVER
CFLAGS = -mcpu=$(MCU) -mthumb -mfpu=$(FPU) -mfloat-abi=$(FLOAT_ABI) \
         -Wall -Wextra -Wshadow -Wconversion -Wunused -Werror \
         -g -O0 -std=c99 \
         $(DEFINES) \
         -I$(INC_DIR)

LDFLAGS = -mcpu=$(MCU) -mthumb -mfpu=$(FPU) -mfloat-abi=$(FLOAT_ABI) \
          -T$(STARTUP_DIR)/STM32F401RE.ld \
          -Wl,--gc-sections \
          -Wl,--print-memory-usage

# Source files
SRCS = $(wildcard $(SRC_DIR)/*.c)
SRCS += $(wildcard $(STARTUP_DIR)/*.c)
SRCS += main.c

OBJS = $(SRCS:%.c=$(BUILD_DIR)/%.o)
DEPS = $(OBJS:.o=.d)

# Target
TARGET = $(BUILD_DIR)/main

# Phony targets
.PHONY: all clean flash debug size

all: $(TARGET).elf $(TARGET).bin $(TARGET).hex size

# Link
$(TARGET).elf: $(OBJS)
	@mkdir -p $(BUILD_DIR)
	$(CC) $(LDFLAGS) $^ -o $@
	@echo "✅ ELF created: $@"

# Compile
$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -MMD -c $< -o $@
	@echo "🔨 Compiled: $<"

# Generate binary
$(TARGET).bin: $(TARGET).elf
	$(OBJCOPY) -O binary $< $@
	@echo "✅ Binary created: $@"

$(TARGET).hex: $(TARGET).elf
	$(OBJCOPY) -O ihex $< $@
	@echo "✅ Hex created: $@"

# Flash using OpenOCD
flash: $(TARGET).elf
	openocd -f interface/stlink.cfg -f target/stm32f4x.cfg \
		-c "program $(TARGET).elf verify reset exit"
	@echo "✅ Flashed successfully!"

# Debug with OpenOCD
debug: $(TARGET).elf
	@echo "Starting OpenOCD for debugging..."
	@openocd -f interface/stlink.cfg -f target/stm32f4x.cfg &
	@sleep 1
	@echo "Starting GDB..."
	arm-none-eabi-gdb -ex "target remote localhost:3333" $(TARGET).elf

# Clean
clean:
	rm -rf $(BUILD_DIR)
	@echo "🧹 Cleaned"

# Size info
size: $(TARGET).elf
	$(SIZE) $<
	@echo ""
	@echo "📊 Memory Usage:"
	@$(SIZE) -B --format=sysv $< | grep -E "text|data|bss|total"

# Include dependencies
-include $(DEPS)
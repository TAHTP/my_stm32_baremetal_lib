# STM32F103C8T6 Bare-metal Makefile
# Toolchain: arm-none-eabi-gcc

PREFIX  = arm-none-eabi-
CC      = $(PREFIX)gcc
AS      = $(PREFIX)gcc -x assembler-with-cpp
OBJCOPY = $(PREFIX)objcopy
OBJDUMP = $(PREFIX)objdump
SIZE    = $(PREFIX)size
RM      = rm -rf

# Directories
SRC_DIR     = src
INC_DIR     = inc
STARTUP_DIR = startup
LINKER_DIR  = linker
BUILD_DIR   = build

# MCU settings
MCU = -mcpu=cortex-m3 -mthumb
FPU =
FLOAT-ABI =

# Flags
CFLAGS  = $(MCU) -Wall -Wextra -O2 -g -ffunction-sections -fdata-sections
CFLAGS += -I$(INC_DIR) -I$(STARTUP_DIR)
ASFLAGS = $(MCU) -g -x assembler-with-cpp
LDFLAGS = $(MCU) -T$(LINKER_DIR)/stm32f103.ld -nostartfiles -Wl,--gc-sections
LDFLAGS += -Wl,-Map=$(BUILD_DIR)/program.map

# Source files
SRCS = $(wildcard $(SRC_DIR)/*.c) \
       $(STARTUP_DIR)/startup_stm32f103.s

OBJS = $(SRCS:%.c=$(BUILD_DIR)/%.o)
OBJS += $(SRCS:%.s=$(BUILD_DIR)/%.o)

# Targets
ELF = $(BUILD_DIR)/firmware.elf
HEX = $(BUILD_DIR)/firmware.hex
BIN = $(BUILD_DIR)/firmware.bin

.PHONY: all clean size flash

all: $(ELF) $(HEX) $(BIN)

$(BUILD_DIR)/%.o: %.c | $(BUILD_DIR)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: %.s | $(BUILD_DIR)
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(ELF): $(OBJS)
	$(CC) $(LDFLAGS) $(OBJS) -o $@

$(HEX): $(ELF)
	$(OBJCOPY) -O ihex $< $@

$(BIN): $(ELF)
	$(OBJCOPY) -O binary $< $@

size: $(ELF)
	$(SIZE) $<

clean:
	$(RM) $(BUILD_DIR)

flash: $(BIN)
	@echo "Use OpenOCD or ST-Link to flash $(BIN)"
	@echo "Example: openocd -f interface/stlink.cfg -f target/stm32f1x.cfg -c \"program $(BIN) verify reset exit\""
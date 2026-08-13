TARGET = VGA-Audio-Spectrum
BUILD_DIR = build

CC      = arm-none-eabi-gcc
AS      = arm-none-eabi-gcc -x assembler-with-cpp
OBJCOPY = arm-none-eabi-objcopy
SIZE    = arm-none-eabi-size

CPU     = -mcpu=cortex-m4
FPU     = -mfpu=fpv4-sp-d16
FLOAT   = -mfloat-abi=hard
MCU     = $(CPU) -mthumb $(FPU) $(FLOAT)

DEFS = -DSTM32F401xC
INCS    = -Iinclude

CFLAGS  = $(MCU) $(DEFS) $(INCS) -O2 -Wall -fdata-sections -ffunction-sections
ASFLAGS = $(MCU) $(DEFS) $(INCS)
LDFLAGS = $(MCU) -Tlinker/stm32f407.ld -Wl,--gc-sections -Wl,-Map=$(BUILD_DIR)/$(TARGET).map

C_SOURCES   = $(wildcard src/*.c)
ASM_SOURCES = $(wildcard startup/*.s)

OBJECTS  = $(addprefix $(BUILD_DIR)/,$(notdir $(C_SOURCES:.c=.o)))
OBJECTS += $(addprefix $(BUILD_DIR)/,$(notdir $(ASM_SOURCES:.s=.o)))

all: $(BUILD_DIR)/$(TARGET).elf $(BUILD_DIR)/$(TARGET).bin

$(BUILD_DIR)/%.o: src/%.c | $(BUILD_DIR)
	$(CC) -c $(CFLAGS) $< -o $@

$(BUILD_DIR)/%.o: startup/%.s | $(BUILD_DIR)
	$(AS) -c $(ASFLAGS) $< -o $@

$(BUILD_DIR)/$(TARGET).elf: $(OBJECTS)
	$(CC) $(OBJECTS) $(LDFLAGS) -o $@
	$(SIZE) $@

$(BUILD_DIR)/$(TARGET).bin: $(BUILD_DIR)/$(TARGET).elf
	$(OBJCOPY) -O binary $< $@

$(BUILD_DIR):
	mkdir -p $@

flash: $(BUILD_DIR)/$(TARGET).bin
	openocd -f openocd-f401.cfg \
  		-c "init" \
  		-c "halt 5000" \
  		-c "flash write_image erase build/VGA-Audio-Spectrum.bin 0x08000000" \
  		-c "exit"

clean:
	rm -rf $(BUILD_DIR)

.PHONY: all flash clean

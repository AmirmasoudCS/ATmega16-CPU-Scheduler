# Microcontroller configuration
MCU = atmega16
F_CPU = 8000000UL

# Scheduling policy: RR, FCFS, SJF, SRTF or PRIORITY
POLICY ?= RR
POLICY_FILE_RR = round_robin
POLICY_FILE_FCFS = fcfs
POLICY_FILE_SJF = sjf
POLICY_FILE_SRTF = srtf
POLICY_FILE_PRIORITY = priority
ifeq ($(POLICY_FILE_$(POLICY)),)
$(error Unknown POLICY '$(POLICY)'. Use RR, FCFS, SJF, SRTF or PRIORITY)
endif

# Compiler and utilities
CC = avr-gcc
OBJCOPY = avr-objcopy

# Compiler flags
CFLAGS = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall -Wextra -std=gnu11 -MMD -MP
ASFLAGS = -mmcu=$(MCU)

# Directories
SRC_DIR = src
BUILD_DIR = build/$(POLICY)

# Source files
C_SOURCES = $(wildcard $(SRC_DIR)/*.c) \
            $(wildcard $(SRC_DIR)/kernel/*.c) \
            $(SRC_DIR)/policies/$(POLICY_FILE_$(POLICY)).c \
            $(wildcard $(SRC_DIR)/hardware/*.c) \
            $(wildcard $(SRC_DIR)/tasks/*.c)

ASM_SOURCES = $(wildcard $(SRC_DIR)/hardware/*.S)

# Object files
C_OBJECTS = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(C_SOURCES))
ASM_OBJECTS = $(patsubst $(SRC_DIR)/%.S,$(BUILD_DIR)/%.asm.o,$(ASM_SOURCES))

OBJECTS = $(C_OBJECTS) $(ASM_OBJECTS)

# Output files
ELF = $(BUILD_DIR)/main.elf
HEX = $(BUILD_DIR)/main.hex

# Default target
all: $(HEX)

# Generate HEX file
$(HEX): $(ELF)
	$(OBJCOPY) -O ihex -R .eeprom $< $@

# Link object files
$(ELF): $(OBJECTS)
	$(CC) $(CFLAGS) $^ -o $@

# Compile C files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# Assemble AVR assembly files
$(BUILD_DIR)/%.asm.o: $(SRC_DIR)/%.S
	mkdir -p $(dir $@)
	$(CC) $(ASFLAGS) -c $< -o $@

# Clean generated files
clean:
	rm -rf build

# Rebuild C files when their headers change
-include $(C_OBJECTS:.o=.d)

.PHONY: all clean
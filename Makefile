CC      = arm-none-eabi-gcc
CXX     = arm-none-eabi-g++
LD      = $(CXX)
OBJCOPY = arm-none-eabi-objcopy
SIZE    = arm-none-eabi-size

BUILD_DIR = build
OBJ_DIR   = $(BUILD_DIR)/Object_Files
SRC_DIR   = src
INC_DIRS  = include include/FreeRTOS_include include/CMSIS
LIB_DIR   = lib

TARGET   = firmware
LDSCRIPT = stm32f411ceu6.ld
FREERTOS = $(LIB_DIR)/libfreertos.a

MCU      = -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard
CPPFLAGS = $(addprefix -I,$(INC_DIRS)) -MMD -MP
COMMON   = $(MCU) -Wall -Wextra -O2 -g3 -ffunction-sections -fdata-sections
CFLAGS   = $(COMMON) -std=gnu11
CXXFLAGS = $(COMMON) -std=gnu++17 -fno-exceptions -fno-rtti
ASFLAGS  = $(MCU) -g3

LDFLAGS  = $(MCU) -T$(LDSCRIPT) --specs=nano.specs --specs=nosys.specs
LDFLAGS += -Wl,--gc-sections -Wl,--no-warn-rwx-segments
LDFLAGS += -Wl,-Map=$(BUILD_DIR)/$(TARGET).map
LDLIBS   = -L$(LIB_DIR) -lfreertos -lm

C_SOURCES   = $(wildcard $(SRC_DIR)/*.c)
CPP_SOURCES = $(wildcard $(SRC_DIR)/*.cpp)
ASM_SOURCES = $(wildcard $(SRC_DIR)/*.s)
OBJS = $(addprefix $(OBJ_DIR)/,$(notdir $(C_SOURCES:.c=.o) \
       $(CPP_SOURCES:.cpp=.o) $(ASM_SOURCES:.s=.o)))

ifeq ($(OS),Windows_NT)
    MKDIR = if not exist "$(1)" mkdir "$(1)"
else
    MKDIR = mkdir -p $(1)
endif

all: $(BUILD_DIR)/$(TARGET).hex $(BUILD_DIR)/$(TARGET).bin

$(OBJ_DIR) $(LIB_DIR):
	$(call MKDIR,$@)

# Always ask the sub-make whether the library is out of date
$(FREERTOS): FORCE | $(LIB_DIR)
	$(MAKE) -C External

FORCE:

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.s | $(OBJ_DIR)
	$(CC) $(ASFLAGS) -c $< -o $@

$(BUILD_DIR)/$(TARGET).elf: $(OBJS) $(FREERTOS) $(LDSCRIPT)
	$(LD) $(OBJS) $(LDFLAGS) $(LDLIBS) -o $@
	$(SIZE) $@

$(BUILD_DIR)/$(TARGET).hex: $(BUILD_DIR)/$(TARGET).elf
	$(OBJCOPY) -O ihex $< $@

$(BUILD_DIR)/$(TARGET).bin: $(BUILD_DIR)/$(TARGET).elf
	$(OBJCOPY) -O binary $< $@

clean:
ifeq ($(OS),Windows_NT)
	if exist "$(BUILD_DIR)" rmdir /S /Q "$(BUILD_DIR)"
else
	rm -rf $(BUILD_DIR)
endif

clean_all: clean
	$(MAKE) -C External clean

-include $(OBJS:.o=.d)

.PHONY: all clean clean_all FORCE
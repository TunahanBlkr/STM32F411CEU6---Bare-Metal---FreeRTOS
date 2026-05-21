CC		= arm-none-eabi-gcc
CXX		= arm-none-eabi-g++
LD		= arm-none-eabi-g++
OBJCOPY	= arm-none-eabi-objcopy

BUILD_DIR	= build
OBJ_DIR		= $(BUILD_DIR)/Object_Files
SRC_DIR		= src
INC_DIRS	= include include/FreeRTOS_include include/CMSIS
LIB_DIR		= lib

MCU			= -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard
CFLAGS		= $(MCU) -Wall -Wextra -O2 -ffunction-sections -fdata-sections
CXXFLAGS	= $(CFLAGS) -fno-exceptions -fno-rtti

LDSCRIPT    = stm32f411ceu6.ld

LDFLAGS		= $(MCU) --specs=nosys.specs -T$(LDSCRIPT)
LDFLAGS    += -Wl,--gc-sections 
LDFLAGS    += -Wl,--no-warn-rwx-segments 
LDFLAGS    += -Wl,--start-group -lc -lm -lnosys -Wl,--end-group

INCLUDES	= $(addprefix -I, $(INC_DIRS))
LIBS		= -L$(LIB_DIR) -lfreertos

C_SOURCES	= $(wildcard $(SRC_DIR)/*.c)
CPP_SOURCES	= $(wildcard $(SRC_DIR)/*.cpp)
ASM_SOURCES = $(wildcard $(SRC_DIR)/*.s)
OBJS 		= $(addprefix $(OBJ_DIR)/, $(notdir $(C_SOURCES:.c=.o)) \
        		$(notdir $(CPP_SOURCES:.cpp=.o)) \
        		$(notdir $(ASM_SOURCES:.s=.o)))

TARGET = firmware

###############################################################################
# Build rules
###############################################################################

ifeq ($(OS),Windows_NT)
    MKDIR = if not exist "$(1)" mkdir "$(1)"
else
    MKDIR = mkdir -p $(1)
endif

all: $(BUILD_DIR) $(OBJ_DIR) $(LIB_DIR) $(LIB_DIR)/libfreertos.a $(BUILD_DIR)/$(TARGET).elf $(BUILD_DIR)/$(TARGET).hex $(BUILD_DIR)/$(TARGET).bin

$(BUILD_DIR):
	$(call MKDIR,$@)

$(OBJ_DIR):
	$(call MKDIR,$@)

$(LIB_DIR):
	$(call MKDIR,$@)

$(LIB_DIR)/libfreertos.a:
	$(MAKE) -C External

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.s | $(OBJ_DIR)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(BUILD_DIR)/$(TARGET).elf: $(OBJS)
	$(LD) $^ $(LDFLAGS) $(LIBS) -o $@

$(BUILD_DIR)/$(TARGET).hex: $(BUILD_DIR)/$(TARGET).elf
	$(OBJCOPY) -O ihex $< $@

$(BUILD_DIR)/$(TARGET).bin: $(BUILD_DIR)/$(TARGET).elf
	$(OBJCOPY) -O binary $< $@

###############################################################################
# Utility targets
###############################################################################

clean:
ifeq ($(OS),Windows_NT)
	if exist "$(BUILD_DIR)\*.elf" del /Q "$(BUILD_DIR)\*.elf"
	if exist "$(BUILD_DIR)\*.hex" del /Q "$(BUILD_DIR)\*.hex"
	if exist "$(BUILD_DIR)\*.bin" del /Q "$(BUILD_DIR)\*.bin"
	if exist "$(BUILD_DIR)\Object_Files\*.o" del /Q "$(BUILD_DIR)\Object_Files\*.o"
else
	rm -f $(BUILD_DIR)/*.elf $(BUILD_DIR)/*.hex $(BUILD_DIR)/*.bin $(OBJ_DIR)/*.o
endif

clean_all:
ifeq ($(OS),Windows_NT)
	if exist "$(BUILD_DIR)\*.elf" del /Q "$(BUILD_DIR)\*.elf"
	if exist "$(BUILD_DIR)\*.hex" del /Q "$(BUILD_DIR)\*.hex"
	if exist "$(BUILD_DIR)\*.bin" del /Q "$(BUILD_DIR)\*.bin"
	if exist "$(BUILD_DIR)\Object_Files\*.o" del /Q "$(BUILD_DIR)\Object_Files\*.o"
	$(MAKE) -C External clean
else
	rm -f $(BUILD_DIR)/*.elf $(BUILD_DIR)/*.hex $(BUILD_DIR)/*.bin $(OBJ_DIR)/*.o
	$(MAKE) -C External clean
endif

.PHONY: all clean

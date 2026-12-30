CC = arm-none-eabi-gcc
AR = arm-none-eabi-ar

SRC_DIR     = FreeRTOS_src
BUILD_DIR   = FreeRTOS_build
LIB_DIR     = ../lib
INCLUDE_DIR = ../include/FreeRTOS_include

MCU      = -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard
CPPFLAGS = -I$(INCLUDE_DIR) -MMD -MP
CFLAGS   = $(MCU) -Wall -Wextra -O2 -g3 -std=gnu11 -ffunction-sections -fdata-sections

LIB  = $(LIB_DIR)/libfreertos.a
SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SRCS))

ifeq ($(OS),Windows_NT)
    MKDIR  = if not exist "$(subst /,\,$(1))" mkdir "$(subst /,\,$(1))"
    RMFILE = if exist "$(subst /,\,$(1))" del /Q "$(subst /,\,$(1))"
    RMDIR  = if exist "$(subst /,\,$(1))" rmdir /S /Q "$(subst /,\,$(1))"
else
    MKDIR  = mkdir -p $(1)
    RMFILE = rm -f $(1)
    RMDIR  = rm -rf $(1)
endif

all: $(LIB)

$(BUILD_DIR) $(LIB_DIR):
	$(call MKDIR,$@)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

# Delete the old archive first so removed source files don't stay in it
$(LIB): $(OBJS) | $(LIB_DIR)
	$(call RMFILE,$@)
	$(AR) rcs $@ $(OBJS)

clean:
	$(call RMDIR,$(BUILD_DIR))
	$(call RMFILE,$(LIB))

-include $(OBJS:.o=.d)

.PHONY: all clean
PROJECT_ROOT  = $(realpath ..)
MAKE_INC      = $(PROJECT_ROOT)/MakeInc
TARGET        = generate_source
BUILD_DIR    := build
CFLAGS       += -g3 -O0

INC          += -I$(PROJECT_ROOT)/utils/inc
VPATH        += $(PROJECT_ROOT)/utils/src

.DEFAULT_GOAL := $(TARGET).elf


include $(MAKE_INC)/options.mk
include $(MAKE_INC)/default_goals.mk

$(TARGET).elf:\
	$(BUILD_DIR)/$(TARGET).o

BUILD_DIR ?= $(PROJECT_ROOT)/build
DIAG_DIR  = $(BUILD_DIR)/diagrams

# Diagram options
PUML_SRC   = *.puml
PUML      := plantuml
PUML_OPTS += -tsvg -o $(DIAG_DIR)

# Source path options
INC   += -I$(PROJECT_ROOT)/inc
INC   += -I$(PROJECT_ROOT)/generated/inc
VPATH += $(PROJECT_ROOT)/src
VPATH += $(PROJECT_ROOT)/generated/src

# Compiler options
CC       = gcc
OBJCOPY  = objcopy
GDB      = gdb
CFLAGS  += -Wall -Werror -Wno-packed-bitfield-compat

# Common coverage options
LCOV_OPTS += --rc branch_coverage=1 

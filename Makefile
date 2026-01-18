# Project Name - CHANGE THIS TO YOUR PROJECT NAME
TARGET = MyDaisyProject

# Sources - ADD YOUR SOURCE FILES HERE
CPP_SOURCES = \
	src/main.cpp \
	src/hardware.cpp \
	src/ui.cpp

# Library Locations
LIBDAISY_DIR = $(HOME)/Dev/libDaisy
DAISYSP_DIR = $(HOME)/Dev/DaisySP

# Core location, and target processor
SYSTEM_FILES_DIR = $(LIBDAISY_DIR)/core
OPT = -Os

# Includes
C_INCLUDES = \
	-Isrc \
	-I$(DAISYSP_DIR)/Source

# Linker flags
LDFLAGS += -u _printf_float

# C++ standard
CPPFLAGS += -std=gnu++17

include $(SYSTEM_FILES_DIR)/Makefile

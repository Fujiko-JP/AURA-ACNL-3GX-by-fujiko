.SUFFIXES:
.RECIPEPREFIX := >

DEVKITPRO ?= /opt/devkitpro
DEVKITARM ?= $(DEVKITPRO)/devkitARM
CTRULIB ?= $(DEVKITPRO)/libctru
CTRPF_INC_DIR ?= $(DEVKITPRO)/libctrpf/include
CTRPF_LIB_DIR ?= $(DEVKITPRO)/libctrpf/lib
GXTOOL ?= 3gxtool

TARGET := ACNL-Plugin
PLGINFO := plugin.plgInfo
LDSCRIPT := 3gx.ld
SRCDIR := source
BUILD := build

PREFIX := $(DEVKITARM)/bin/arm-none-eabi-
CC := $(PREFIX)gcc
CXX := $(PREFIX)g++
OBJCOPY := $(PREFIX)objcopy

ARCH := -march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft
COMMON := -Os -mword-relocations -fomit-frame-pointer -ffunction-sections -fno-strict-aliasing -Wall $(ARCH)
INCLUDES := -I$(CURDIR)/$(SRCDIR) -I$(CTRPF_INC_DIR) -I$(CTRULIB)/include -I$(CTRULIB)/include/3ds -I$(DEVKITPRO)/portlibs/3ds/include
CFLAGS := $(COMMON) -D__3DS__ $(INCLUDES)
CXXFLAGS := $(CFLAGS) -fno-rtti -fno-exceptions -std=gnu++17
LDFLAGS := -T $(CURDIR)/$(LDSCRIPT) $(ARCH) -Os -Wl,--gc-sections,--strip-discarded,--strip-debug
LIBPATHS := -L$(CTRPF_LIB_DIR) -L$(CTRULIB)/lib -L$(DEVKITPRO)/portlibs/3ds/lib
LIBS := -lctrpf -lctru -lm

SRCS := $(shell find $(SRCDIR) -type f \( -name '*.c' -o -name '*.cpp' \))
OBJS := $(patsubst %,$(BUILD)/%.o,$(SRCS))

all: $(TARGET).3gx

$(BUILD)/%.cpp.o: %.cpp
> @mkdir -p $(dir $@)
> $(CXX) -MMD -MP $(CXXFLAGS) -c $< -o $@

$(BUILD)/%.c.o: %.c
> @mkdir -p $(dir $@)
> $(CC) -MMD -MP $(CFLAGS) -c $< -o $@

$(BUILD)/$(TARGET).elf: $(OBJS) $(LDSCRIPT)
> $(CXX) $(LDFLAGS) $(OBJS) $(LIBPATHS) $(LIBS) -o $@

$(TARGET).3gx: $(BUILD)/$(TARGET).elf $(PLGINFO)
> $(GXTOOL) -d -s $< $(PLGINFO) $@ || { $(OBJCOPY) -O binary $< $(BUILD)/$(TARGET).bin && $(GXTOOL) -d -s $(BUILD)/$(TARGET).bin $(PLGINFO) $@; }

clean:
> rm -rf $(BUILD) *.3gx

-include $(OBJS:.o=.d)
.PHONY: all clean

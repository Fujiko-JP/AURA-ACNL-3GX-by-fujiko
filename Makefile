TARGET      := AURA-ACNL
BUILD       := build
SOURCES     := source
INCLUDES    := includes
DATA        := data

export PREFIX := $(DEVKITARM)/bin/arm-none-eabi-
export CC     := $(PREFIX)gcc
export CXX    := $(PREFIX)g++
export AS     := $(PREFIX)as
export AR     := $(PREFIX)ar
export OBJCOPY := $(PREFIX)objcopy

export PATH := $(DEVKITPRO)/tools/bin:$(DEVKITARM)/bin:$(PATH)

ARCH        := -march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft
CFLAGS      := -g -Wall -O2 -mword-relocations -fomit-frame-pointer -ffunction-sections $(ARCH)
CFLAGS      += $(INCLUDE) -D__3DS__
CXXFLAGS    := $(CFLAGS) -fno-rtti -fno-exceptions -std=gnu++17
ASFLAGS     := -g $(ARCH)

ifneq ($(BUILD),$(notdir $(CURDIR)))

export OUTPUT   := $(CURDIR)/$(TARGET)
export TOPDIR   := $(CURDIR)
export VPATH    := $(foreach dir,$(SOURCES),$(CURDIR)/$(dir)) \
                   $(foreach dir,$(DATA),$(CURDIR)/$(dir))
export DEPSDIR  := $(CURDIR)/$(BUILD)

CFILES      := $(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.c)))
CPPFILES    := $(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.cpp)))
SFILES      := $(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.s)))

export OFILES   := $(CPPFILES:.cpp=.o) $(CFILES:.c=.o) $(SFILES:.s=.o)
export INCLUDE  := $(foreach dir,$(INCLUDES),-I$(CURDIR)/$(dir)) \
                   -I$(DEVKITPRO)/libctrpf/include \
                   -I$(DEVKITPRO)/libctru/include
export LIBPATHS := -L$(DEVKITPRO)/libctrpf/lib \
                   -L$(DEVKITPRO)/libctru/lib

.PHONY: $(BUILD) clean all

all: $(BUILD)

$(BUILD):
	@[ -d $@ ] || mkdir -p $@
	@$(MAKE) --no-print-directory -C $(BUILD) -f $(CURDIR)/Makefile

clean:
	@echo clean ...
	@rm -fr $(BUILD) $(TARGET).3gx

else

LDFLAGS     := -specs=3dsx.specs -g $(ARCH) -Wl,-Map,$(notdir $*.map) -T$(TOPDIR)/3gx.ld
LIBS        := -lctrpf -lctru -lm

$(OUTPUT).3gx: $(OUTPUT).elf
	@3gxtool -d $< $(TOPDIR)/plugin.plgInfo $@
	@echo "built ... $(notdir $@)"

$(OUTPUT).elf: $(OFILES)
	@$(CXX) $(LDFLAGS) $(OFILES) $(LIBPATHS) $(LIBS) -o $@

-include $(DEPSDIR)/*.d

endif

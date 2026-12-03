DEVKITPRO ?= /opt/devkitpro
include $(DEVKITPRO)/libounce/switch2_cpu.mk
PREFIX := $(DEVKITPRO)/devkitA64/bin/aarch64-none-elf-
BUFFER_MIB ?= 1
ARCH := $(SWITCH2_CPU) -mtp=soft -fPIE
TARGET := build/NS2xUSBDirect
.PHONY: all clean
all: $(TARGET).nro
build:
	mkdir -p $@
$(TARGET).elf: $(wildcard source/*.c) $(wildcard source/*.h) Makefile | build
	$(PREFIX)gcc $(ARCH) -DNS2USB_BUFFER_MIB=$(BUFFER_MIB) -std=gnu11 -O2 -Wall -Wextra -D__SWITCH__ -D__SWITCH2__ -I$(DEVKITPRO)/libounce/include -I$(DEVKITPRO)/portlibs/switch2/include -specs=$(DEVKITPRO)/libounce/switch.specs -Wl,--gc-sections $(wildcard source/*.c) -L$(DEVKITPRO)/libounce/lib -L$(DEVKITPRO)/portlibs/switch2/lib -lEGL -lounce_core -lm -o $@
$(TARGET).nacp: Makefile | build
	$(DEVKITPRO)/tools/bin/nacptool --create NS2xUSBDirect SwitchNest 0.3.0 $@
$(TARGET).nro: $(TARGET).elf $(TARGET).nacp
	$(DEVKITPRO)/tools/bin/elf2nro $< $@ --nacp=$(TARGET).nacp
clean:
	rm -rf build

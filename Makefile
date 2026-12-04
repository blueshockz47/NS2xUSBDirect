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
$(TARGET).elf: $(wildcard source/*.c) $(wildcard source/*.h) source/font_blob.S assets/glass-font.h build/glass-font.rle Makefile | build
	$(PREFIX)gcc $(ARCH) -DNS2USB_BUFFER_MIB=$(BUFFER_MIB) -std=gnu11 -O2 -Wall -Wextra -D__SWITCH__ -D__SWITCH2__ -I$(DEVKITPRO)/libounce/include -I$(DEVKITPRO)/portlibs/switch2/include -specs=$(DEVKITPRO)/libounce/switch.specs -Wl,--gc-sections $(wildcard source/*.c) source/font_blob.S -L$(DEVKITPRO)/libounce/lib -L$(DEVKITPRO)/portlibs/switch2/lib -lEGL -lounce_core -lm -o $@
$(TARGET).nacp: Makefile source/version.h | build
	$(DEVKITPRO)/tools/bin/nacptool --create NS2xUSBDirect SwitchNest "$$(awk -F '"' '/define APP_VERSION/{print $$2}' source/version.h)" $@
build/glass-font.rle: assets/glass-font.rle.b64 | build
	base64 -d $< > $@.tmp
	mv $@.tmp $@
build/icon.jpg: assets/icon.jpg.b64 | build
	base64 -d $< > $@.tmp
	mv $@.tmp $@
$(TARGET).nro: $(TARGET).elf $(TARGET).nacp build/icon.jpg
	$(DEVKITPRO)/tools/bin/elf2nro $< $@ --nacp=$(TARGET).nacp --icon=build/icon.jpg
clean:
	rm -rf build

# Host-side protocol tests (Linux/macOS, no Switch needed):
#   make -C tests
# Builds the portable MTP responder against an emulated USB bulk pipe with
# ASan/UBSan, then runs the Python MTP initiator at USB 2 and USB 3 packet sizes.
CC      ?= cc
BUFFER_MIB ?= 1
CFLAGS  := -DNS2USB_BUFFER_MIB=$(BUFFER_MIB) -std=gnu11 -O1 -g -Wall -Wextra -Wno-unused-parameter -fsanitize=address,undefined -I../source
SRCS    := ../source/mtp.c ../source/objdb.c ../source/dataset.c ../source/status.c host_transport.c host_main.c

all: test

build/host_mtp: $(SRCS) $(wildcard ../source/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) -o $@ $(SRCS) -lpthread

test: build/host_mtp
	python3 mtp_test.py build/host_mtp 512
	python3 mtp_test.py build/host_mtp 1024
	$(CC) $(filter-out -DNS2USB_BUFFER_MIB=%,$(CFLAGS)) -DNS2USB_BUFFER_MIB=4 -o build/host_mtp_4m $(SRCS) -lpthread
	python3 mtp_test.py build/host_mtp_4m 512
	python3 mtp_test.py build/host_mtp_4m 1024

baseline: build/host_mtp
	python3 mtp_test.py build/host_mtp 512
	python3 mtp_test.py build/host_mtp 1024

clean:
	rm -rf build

.PHONY: all test clean

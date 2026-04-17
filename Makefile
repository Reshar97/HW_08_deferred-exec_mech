PWD := $(shell pwd)
KERNEL_DIR ?= /lib/modules/$(shell uname -r)/build
MOD_DIR := /lib/modules/$(shell uname -r)/kernel/drivers/misc/
DRV_NAME := ex_softirq
S_DRV_NAME := ex_tasklets
T_DRV_NAME := ex_workqueue

obj-m += $(DRV_NAME).o
obj-m += $(S_DRV_NAME).o
obj-m += $(T_DRV_NAME).o

CC := x86_64-linux-gnu-gcc

.PHONY: build run remove install uninstall clean check format

build:
	$(MAKE) -C $(KERNEL_DIR) M=$(PWD) modules

run: build
	insmod $(PWD)/$(DRV_NAME).ko
	insmod $(PWD)/$(S_DRV_NAME).ko
	insmod $(PWD)/$(T_DRV_NAME).ko

remove:
	rmmod $(DRV_NAME)
	rmmod $(S_DRV_NAME)
	rmmod $(T_DRV_NAME)

install: build
	@echo "Установка модуля..."
	@sudo cp $(PWD)/$(DRV_NAME).ko $(MOD_DIR)
	@sudo cp $(PWD)/$(S_DRV_NAME).ko $(MOD_DIR)
	@sudo cp $(PWD)/$(T_DRV_NAME).ko $(MOD_DIR)
	@sudo depmod -a
	@sudo insmod $(MOD_DIR)$(DRV_NAME).ko
	@sudo insmod $(MOD_DIR)$(S_DRV_NAME).ko
	@sudo insmod $(MOD_DIR)$(T_DRV_NAME).ko

uninstall:
	@echo "Удаление модуля..."
	@sudo modprobe -r $(DRV_NAME)
	@sudo modprobe -r $(S_DRV_NAME)
	@sudo modprobe -r $(T_DRV_NAME)
	@sudo rm -f $(MOD_DIR)$(DRV_NAME).ko
	@sudo rm -f $(MOD_DIR)$(S_DRV_NAME).ko
	@sudo rm -f $(MOD_DIR)$(T_DRV_NAME).ko
	@sudo depmod -a

clean: 
	$(MAKE) -C $(KERNEL_DIR) M=$(PWD) clean

format:
	clang-format -i $(DRV_NAME).c
	clang-format -i $(S_DRV_NAME).c
	clang-format -i $(T_DRV_NAME).c

check: build run remove
	dmesg | tail -n 40

all: build


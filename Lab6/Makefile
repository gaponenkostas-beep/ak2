ifneq ($(KERNELRELEASE),)
# kbuild part of makefile
obj-m := hello1.o hello2.o
ccflags-y := -I$(src)/inc -g

else
# normal makefile
KDIR ?= /lib/modules/$(shell uname -r)/build

default:
	$(MAKE) -C $(KDIR) M=$(PWD) modules
	cp hello1.ko hello1.ko.unstripped
	cp hello2.ko hello2.ko.unstripped
	strip -g hello1.ko
	strip -g hello2.ko

clean:
	$(MAKE) -C $(KDIR) M=$(PWD) clean
	rm -f *.unstripped

%.s %.i: %.c
	$(MAKE) -C $(KDIR) M=$(PWD) $@
endif

obj-m := src/rlog.o

KDIR := /lib/modules/$(shell uname -r)/build

all:
	$(MAKE) -C $(KDIR) M=$(PWD) modules

clean:
	$(MAKE) -C $(KDIR) M=$(PWD) clean

install:
	sudo insmod src/rlog.ko
	sudo mknod /dev/rlog c $$(grep rlog /proc/devices | awk '{print $$1}') 0
	sudo chmod 666 /dev/rlog

remove:
	sudo rmmod rlog
	sudo rm -f /dev/rlog
obj-m += lutdump.o

all: modules

modules modules_install clean help:
	$(MAKE) -C $(KERNEL_SRC) M=$(CURDIR) $@


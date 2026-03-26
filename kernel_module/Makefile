obj-m += hello.o   
   
PWD := $(CURDIR)  
KBUILD=/lib/modules/$(shell uname -r)/build/

   
all:
	$(MAKE) -C $(KBUILD) M=$(PWD) modules
 
  
clean:
	$(MAKE) -C $(KBUILD) M=$(PWD) clean
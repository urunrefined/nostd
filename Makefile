
.PHONY: all clean dump trace run

all: cat sig

CFLAGS ?= -Wall -Wextra -Wno-main -O0 -Og -fno-stack-protector

SRC_C = cat.c sig.c

COBJ = $(SRC_C:.c=.o)
CDEP = $(SRC_C:.c=.d)

%.no: %.nasm
	nasm -felf64 $^ -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c -nostdlib $< -MMD -MP -o $@

cat: start.no syslib.no cat.o
	$(LD) -nostdlib $^ -o $@
	
sig: start.no syslib.no sig.o
	$(LD) -nostdlib $^ -o $@
	
clean:
	rm -f *.o *.no *.d cat sig

dump: cat
	objdump -M intel -d ./cat 

run: cat
	./$< test.txt
	
trace: cat
	strace ./cat test.txt

-include $(CDEP)

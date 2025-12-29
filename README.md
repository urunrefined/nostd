# Nostdlib reference for C programs running on Linux via SysV-x64 

This is a simple nostd program for x64 machines running Linux.
This should enable you to write a C program running on a x64 Linux machine
without needing to rely on the C standard library.

## Building
Use `make` to build. You need to have `nasm`
and `gcc` installed.

## What it does
The project provides two very simple examples of how to call the kernel to
do various things without the aid of libc.

### cat
This does what it says, it reads files given on the commandline and prints
them to stdout. Please note this does much less than GNU `cat`.

### sig
This waits for a signal then exits with the signal number as the return
value.

To achieve this the _start global symbol, which the linker expects,
is glued to the main function, with argc, argv, envc and envp as arguments.
In addition, when main returns, exit is called with the return value 
of the main function.

Startup files such as crtXYZ are not necessary.

This of course comes with some caveats:
* No access to the c stdlib
* No global ctrs, dtrs
* Adding additional libraries, depending on what they are, may be tricky or
impossible
* No valgrind support :=(

You must implement any needed kernel calls (extend lib.nasm) yourself,
as well as implement any other utility functions you need.

## -fno-stack-protector

-fno-stack-protector is needed in order to stop the gcc compiler
from trying to call `__stack_chk_fail` in functions it deems necessary
to do so. If you decide to remove this flag, you must implement
this function, otherwise the linker will complain.

## -Wno-main

-Wno-main is passed to the plain-C gnu cc compiler to disable adherence
to the "standard" main function. However, you do not need to call the function main
and can rename it to whatever else you want (main2 for example). There is no technical
reason for the first entry into a c module to be called main. I have kept
the name here just for illustration. 

In fact, you dont need to define _start either, it is just the
default name the linker expects when it links the final elf binary.

## Further reading:

SysV x64 Userspace ABI (Also has a kernel section):
https://www.uclibc.org/docs/psABI-x86_64.pdf

Specifically interesting in regards to this program are
* Figure 3.9: Initial Process Stack
* AMD64 Linux Kernel Conventions

### Userspace ABI

SysV x64 Userspace ABI
Parameters: RDI RSI RDX RCX R8 R9
Return: RAX
Must be preserved (not clobbered): R12 R13 R14 R15

See the documentation for the full scope, especially that this
doesn't cover what happens if you push structs on the stack
(or 128-bit numbers)

### x64 Kernel ABI
The x64 SYSV Kernel ABI is generally the same as the userspace-ABI,
except that the 4th parameter is not the same. Also, the syscall "number"
is placed into RAX. This register is clobbered (overwritten) by the
return value from the kernel. The registers RCX and R11 are destroyed.

Function number: RAX
Parameters: RAX RDI RSI RDX R10 R8 R9
Return: RAX
Destroyed: RCX R11

## Note on INT 80
You can still use INT 80 to use the x86-32 Kernel ABI. However
some tools such as strace may complain, saying things like the
process is a x86-32 program when, in fact, it is mixed.

## Note on errno
In this example there is no "errno". This is because the kernel
returns (in general) a negative value if an error has occured
and a 0 or positive value if everything has gone OK, depending
on the situation.
This return value is placed into RAX. This also means that if you call
write/read RAX (the return value of sys_\*) should be interpreted as signed,
which is why the function signature is a signed 64-bit long.

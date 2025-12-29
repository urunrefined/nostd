section .text

extern main
extern sys_exit

global _start

_start:
	MOV RDI, [RSP]       ; RDI: argc
	LEA RSI, [RSP + 8]   ; RSI: argv

	MOV RDX, [RSP + 16]  ; RDX: envc
	LEA RCX, [RSP + 24]  ; RCX: envp

	CALL main

	; Terminate
	MOV RDI, RAX
	CALL sys_exit

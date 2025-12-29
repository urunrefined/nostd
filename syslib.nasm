
global sys_read
global sys_write
global sys_open
global sys_close
global sys_exit
global sys_signalfd4
global sys_rt_sigprocmask

sys_read:
	MOV RAX, 0
	;RDI          ; FD     - Passthrough
	;RSI          ; BUF    - Passthrough
	;RDX          ; COUNT  - Passthrough
	SYSCALL       ; read
	RET           ; ret in RAX

sys_write:
	MOV RAX, 1
	;RDI          ; FD     - Passthrough
	;RSI          ; BUF    - Passthrough
	;RDX          ; COUNT  - Passthrough
	SYSCALL       ; write
	RET           ; ret in RAX

sys_open:
	MOV RAX, 2
	;RDI          ; NAME   - Passthrough
	;RSI          ; FLAGS  - Passthrough
	;RDX          ; MODE   - Passthrough
	SYSCALL       ; open
	RET           ; ret in RAX

sys_close:
	MOV RAX, 3
	;RDI          ; FD - Passthrough
	SYSCALL       ; close
	RET           ; ret in RAX

sys_rt_sigprocmask:
	MOV RAX, 14
	;RDI           ; how                 - Passthrough
	;RSI           ; Pointer to new mask - Passthrough
	;RDX           ; Pointer to old mask - Passthrough
	MOV R10, RCX  ; size of sigset
	SYSCALL       ; rt_sigprocmask
	RET

sys_exit:
	MOV RAX, 60
	;RDI          ; Error Code - Passthrough
	SYSCALL       ; exit
	;--

sys_signalfd4:
	MOV RAX, 289
	;RDI            ; ufd (User FD or -1 for new allocation) - Passthrough
	;RSI            ; Pointer to user mask (Signal mask)     - Passthrough
	;RDX            ; size mask                              - Passthrough
	MOV R10, RCX    ; Flags
	SYSCALL         ; signalfd4
	;We dont need to preserve R10
	RET

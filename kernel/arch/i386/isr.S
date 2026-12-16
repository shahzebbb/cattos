.macro isr_no_err_stub num
.global isr_stub_\num
isr_stub_\num:
    pushl $0            # Dummy error code
    pushl $\num         # Exception vector
    jmp isr_common
.endm

.macro isr_err_stub num
.global isr_stub_\num
isr_stub_\num:
    pushl $\num         # Exception vector
                        # CPU already pushed error code
    jmp isr_common
.endm

isr_common:
    pushal              # Save general-purpose registers

    # Vector and error codes are 32 and 36 bytes above ESP
    movl 32(%esp), %eax
    movl 36(%esp), %edx

    pushl %edx          # Second argument: error_code
    pushl %eax          # First argument: vector

    call exception_handler

    addl $8, %esp       # Remove C arguments
    popal               # Restore registers

    addl $8, %esp       # Remove vector and error code
    iret

isr_no_err_stub 0
isr_no_err_stub 1
isr_no_err_stub 2
isr_no_err_stub 3
isr_no_err_stub 4
isr_no_err_stub 5
isr_no_err_stub 6
isr_no_err_stub 7
isr_err_stub    8
isr_no_err_stub 9
isr_err_stub    10
isr_err_stub    11
isr_err_stub    12
isr_err_stub    13
isr_err_stub    14
isr_no_err_stub 15
isr_no_err_stub 16
isr_err_stub    17
isr_no_err_stub 18
isr_no_err_stub 19
isr_no_err_stub 20
isr_no_err_stub 21
isr_no_err_stub 22
isr_no_err_stub 23
isr_no_err_stub 24
isr_no_err_stub 25
isr_no_err_stub 26
isr_no_err_stub 27
isr_no_err_stub 28
isr_no_err_stub 29
isr_err_stub    30
isr_no_err_stub 31
isr_no_err_stub 32
isr_no_err_stub 33
isr_no_err_stub 34
isr_no_err_stub 35
isr_no_err_stub 36
isr_no_err_stub 37
isr_no_err_stub 38
isr_no_err_stub 39
isr_no_err_stub 40
isr_no_err_stub 41
isr_no_err_stub 42
isr_no_err_stub 43
isr_no_err_stub 44
isr_no_err_stub 45
isr_no_err_stub 46
isr_no_err_stub 47



.section .rodata
.altmacro

.macro table_entry num
    .long isr_stub_\num
.endm


.global isr_stub_table
isr_stub_table:
    .set i, 0
    .rept 48
        table_entry %i
        .set i, i + 1
    .endr


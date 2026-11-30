.section .text.boot
.global _start
_start:
    li sp, 0x02000000
    call main
loop:
    j loop
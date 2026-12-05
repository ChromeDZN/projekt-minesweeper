ENTRY(_start)
SECTIONS {
    . = 0x00000000;
    .text : { *(.text.boot) *(.text*) }
    . = ALIGN(4);
    .rodata : { *(.rodata*) *(.srodata*) }
    . = ALIGN(4);
    .data : { *(.data*) *(.sdata*) }
    . = ALIGN(4);
    .bss : { *(.bss*) *(.sbss*) *(COMMON) }
}
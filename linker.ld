/* linker.ld
   controls section layout so .data sits right after .text */

ENTRY(_start)

SECTIONS
{
    . = 0x1000;  /* load here */

    .text   : { *(.text) }
    .data   : { *(.data) }
    .rodata : { *(.rodata*) }
    .bss    : { *(.bss) *(COMMON) }
}
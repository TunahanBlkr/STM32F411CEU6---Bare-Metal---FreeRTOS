MEMORY
{
    FLASH (rx):  ORIGIN = 0x08000000, LENGTH = 512K
    RAM  (rwx):  ORIGIN = 0x20000000, LENGTH = 128K
}

ENTRY(Reset_Handler)

SECTIONS
{   

    .text : ALIGN(4)
    {
        __vectors_start__ = ABSOLUTE(.) ;
        KEEP(*(.isr_vector))

        . = ALIGN(4);
        *(.text*)
        *(.glue_7)
        *(.glue_7t)

        . = ALIGN(4);
        *(.rodata .rodata.* .constdata .constdata.*)
    } > FLASH

    .ARM.extab : ALIGN(4)
    {
        *(.ARM.extab* .gnu.linkonce.armextab.*)
    } > FLASH

    .ARM.exidx : ALIGN(4)
    {
        __exidx_start = .;
        *(.ARM.exidx* .gnu.linkonce.armexidx.*)
        __exidx_end = .;
    } > FLASH

    .preinit_array : ALIGN(4)
    {
        __preinit_array_start = .;
        KEEP(*(.preinit_array*))
        __preinit_array_end = .;
    } > FLASH

    .init_array : ALIGN(4)
    {
        __init_array_start = .;
        KEEP(*(.init_array*))
        __init_array_end = .;
    } > FLASH

    .data : ALIGN(4)
    {
        __data_start__ = .;
        *(.data*)
        . = ALIGN(4);
        __data_end__ = .;
    } > RAM AT>FLASH

    __data_load__  = LOADADDR(.data);

    .bss : ALIGN(4)
    {   
        __bss_start__ = .;
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        __bss_end__ = .;
    } > RAM

    Heap_Size = 0x1000;
    .heap (NOLOAD) : ALIGN(4)
    {
        _pvHeapStart = .;
        . = . + Heap_Size;
        _pvHeapLimit = .;
    } > RAM

    _vStackTop = ORIGIN(RAM) + LENGTH(RAM);

    .debug_info     0 : { *(.debug_info) }
	.debug_abbrev   0 : { *(.debug_abbrev) }
	.debug_line     0 : { *(.debug_line) }
	.debug_frame    0 : { *(.debug_frame) }
	.debug_str      0 : { *(.debug_str) }
	.debug_loc      0 : { *(.debug_loc) }

    .ARM.attributes 0 : { *(.ARM.attributes) }
}
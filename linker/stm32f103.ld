/*
 * Linker script for STM32F103C8T6
 * Flash: 64 KB (0x08000000 - 0x0800FFFF)
 * RAM:   20 KB (0x20000000 - 0x20004FFF)
 */

ENTRY(Reset_Handler)

MEMORY
{
    FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 64K
    RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 20K
}

SECTIONS
{
    /* Vector table and code */
    .isr_vector :
    {
        KEEP(*(.isr_vector))
    } > FLASH

    .text :
    {
        *(.text)
        *(.text*)
    } > FLASH

    .rodata :
    {
        *(.rodata)
        *(.rodata*)
    } > FLASH

    /* Initialized data: Flash -> RAM at startup */
    .data :
    {
        _sdata = .;
        *(.data)
        *(.data*)
        _edata = .;
    } > RAM AT > FLASH

    _sidata = LOADADDR(.data);

    /* Uninitialized data: BSS */
    .bss :
    {
        _sbss = .;
        *(.bss)
        *(.bss*)
        *(COMMON)
        _ebss = .;
    } > RAM

    /* Stack and heap */
    _estack = ORIGIN(RAM) + LENGTH(RAM);
    _sbrk = _ebss;

    /DISCARD/ :
    {
        *(.ARM.attributes)
        *(.eh_frame)
        *(.comment)
    }
}
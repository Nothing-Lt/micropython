OUTPUT_FORMAT("elf32-littlearm", "elf32-littlearm", "elf32-littlearm")
OUTPUT_ARCH(arm)
ENTRY(_start)

MEMORY
{
    NAND_HEAD (rx)  : ORIGIN = 0x00000000, LENGTH = 0x1000 /* First 4KB block */
    SDRAM (xrw)     : ORIGIN = 0x30000000, LENGTH = 0x4000000 /* 64 MB */
}

SECTIONS {

    ._boot :
    { 
        *(._boot*)
        _boot_end = .;
    } > NAND_HEAD

    .text : AT(0x1000)
    {
        _relocate_vma_start = .;
        *(.text*) 
    } > SDRAM

    . = ALIGN(4);
    .rodata :
    {
        *(.rodata*)
    } > SDRAM

    . = ALIGN(4);
    .data :
    {
        *(.data)
        _relocate_vma_end = .;
    } > SDRAM

    __bss_start = .;
    .bss ALIGN(4)  : { *(.bss)  *(COMMON) }  > SDRAM
    __bss_end = .;

    _relocate_size = _relocate_vma_end - _relocate_vma_start;
}

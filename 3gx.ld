OUTPUT_FORMAT("elf32-littlearm", "elf32-bigarm", "elf32-littlearm")
OUTPUT_ARCH(arm)
ENTRY(_start)

PHDRS
{
    code   PT_LOAD FLAGS(5);
    rodata PT_LOAD FLAGS(4);
    data   PT_LOAD FLAGS(6);
}

SECTIONS
{
    . = 0x07000100;

    .text ALIGN(4) :
    {
        KEEP (*(.crt0))
        *(.text*)
        *(.gnu.warning)
        *(.gnu.linkonce.t*)
        *(.glue_7)
        *(.glue_7t)
        . = ALIGN(4);
    } :code

    .rodata ALIGN(4) :
    {
        *(.rodata*)
        *(.gnu.linkonce.r*)
        . = ALIGN(4);
    } :rodata

    .data ALIGN(4) :
    {
        *(.data*)
        *(.gnu.linkonce.d*)
        CONSTRUCTORS
        . = ALIGN(32);
    } :data

    .tdata ALIGN(32) :
    {
        __tdata_lma = .;
        *(.tdata*)
        . = ALIGN(32);
        __tdata_lma_end = .;
    } :data

    .tbss ALIGN(32) :
    {
        *(.tbss*)
        . = ALIGN(32);
    } :data

    .preinit_array ALIGN(4) :
    {
        PROVIDE (__preinit_array_start = .);
        KEEP (*(.preinit_array))
        PROVIDE (__preinit_array_end = .);
    } :data

    .init_array ALIGN(4) :
    {
        PROVIDE (__init_array_start = .);
        KEEP (*(SORT(.init_array.*)))
        KEEP (*(.init_array))
        PROVIDE (__init_array_end = .);
    } :data

    .fini_array ALIGN(4) :
    {
        PROVIDE (__fini_array_start = .);
        KEEP (*(.fini_array))
        KEEP (*(SORT(.fini_array.*)))
        PROVIDE (__fini_array_end = .);
    } :data

    .ctors ALIGN(4) :
    {
        KEEP (*crtbegin.o(.ctors))
        KEEP (*(EXCLUDE_FILE (*crtend.o) .ctors))
        KEEP (*(SORT(.ctors.*)))
        KEEP (*(.ctors))
        . = ALIGN(4);
    } :data

    .dtors ALIGN(4) :
    {
        KEEP (*crtbegin.o(.dtors))
        KEEP (*(EXCLUDE_FILE (*crtend.o) .dtors))
        KEEP (*(SORT(.dtors.*)))
        KEEP (*(.dtors))
        . = ALIGN(4);
    } :data

    .bss ALIGN(32) :
    {
        __bss_start__ = .;
        *(.dynbss)
        *(.bss*)
        *(.gnu.linkonce.b*)
        *(COMMON)
        . = ALIGN(32);
        __bss_end__ = .;
    } :data

    __end__ = .;
}

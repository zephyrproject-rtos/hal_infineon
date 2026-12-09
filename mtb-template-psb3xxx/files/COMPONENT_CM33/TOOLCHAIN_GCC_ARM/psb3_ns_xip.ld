/***************************************************************************//**
* Linker file for the non-secure application executing from external QSPI XIP.
*******************************************************************************/

OUTPUT_FORMAT ("elf32-littlearm", "elf32-bigarm", "elf32-littlearm")
SEARCH_DIR(.)
GROUP(-lgcc -lc -lnosys )
GROUP(libgcc.a libc.a libm.a libnosys.a)
ENTRY(Reset_Handler)

INCLUDE cymem_gnu_CM33_0.ld

XIP_NS_OFFSET       = 0x0;
XIP_NS_CBUS_START   = 0x08000000;
XIP_NS_SAHB_START   = 0x60000000;
CODE_XIP_VMA        = XIP_NS_CBUS_START + XIP_NS_OFFSET;
CODE_XIP_LMA        = XIP_NS_SAHB_START + XIP_NS_OFFSET;
/* One 128-KiB MPC block; matches design.cyqspi and smif_xip_init.h. */
CODE_XIP_SIZE       = 0x00020000;

DATA_SRAM_VMA       = CYMEM_CM33_0_m33ns_data_START;
DATA_SRAM_LMA       = CYMEM_CM33_0_m33ns_data_START;
DATA_SRAM_SIZE      = CYMEM_CM33_0_m33ns_data_SIZE;

RAMVECTORS_ALIGNMENT = 1024;
STACK_SIZE = 0x1000;

EXTERN(Reset_Handler)

MEMORY
{
    code (rx) : ORIGIN = CODE_XIP_VMA, LENGTH = CODE_XIP_SIZE
    data (rw) : ORIGIN = DATA_SRAM_VMA, LENGTH = DATA_SRAM_SIZE
}

PHDRS
{
    CODE_phdr      PT_LOAD FLAGS(5);
    DATA_INIT_phdr PT_LOAD FLAGS(6);
}

GROUP(libgcc.a libc.a libm.a libnosys.a)

SECTIONS
{
    .text ORIGIN(code) : AT(CODE_XIP_LMA)
    {
        . = ALIGN(4);
        __Vectors = .;
        KEEP(*(.vectors))
        . = ALIGN(4);
        __Vectors_End = .;
        __Vectors_Size = __Vectors_End - __Vectors;
        __end__ = .;

        . = ALIGN(4);
        PROVIDE_HIDDEN (__preinit_array_start = .);
        KEEP(*(.preinit_array))
        PROVIDE_HIDDEN (__preinit_array_end = .);

        . = ALIGN(4);
        PROVIDE_HIDDEN (__init_array_start = .);
        KEEP(*(SORT(.init_array.*)))
        KEEP(*(.init_array))
        PROVIDE_HIDDEN (__init_array_end = .);

        . = ALIGN(4);
        PROVIDE_HIDDEN (__fini_array_start = .);
        KEEP(*(SORT(.fini_array.*)))
        KEEP(*(.fini_array))
        PROVIDE_HIDDEN (__fini_array_end = .);

        *(.text*)
        KEEP(*(.init))
        KEEP(*(.fini))
        *crtbegin.o(.ctors)
        *crtbegin?.o(.ctors)
        *(EXCLUDE_FILE(*crtend?.o *crtend.o) .ctors)
        *(SORT(.ctors.*))
        *(.ctors)
        *crtbegin.o(.dtors)
        *crtbegin?.o(.dtors)
        *(EXCLUDE_FILE(*crtend?.o *crtend.o) .dtors)
        *(SORT(.dtors.*))
        *(.dtors)
        *(.rodata .rodata.* .constdata .constdata.* .conststring .conststring.*)
        KEEP(*(.eh_frame*))
        *(.glue_7)
        *(.glue_7t)
        *(.vfp11_veneer)
        *(.v4_bx)
        *(.iplt)
        *(.rel.iplt)
    } > code :CODE_phdr

    PROVIDE(__nsc_region_start = 0);
    PROVIDE(__nsc_region_size  = 0);

    .ARM.extab :
    {
        *(.ARM.extab* .gnu.linkonce.armextab.*)
    } > code

    __exidx_start = .;
    .ARM.exidx :
    {
        *(.ARM.exidx* .gnu.linkonce.armexidx.*)
    } > code
    __exidx_end = .;

    .copy.table (READONLY): ALIGN(4)
    {
        __copy_table_start__ = .;
        LONG (__Vectors)
        LONG (__ram_vectors_start__)
        LONG ((__Vectors_End - __Vectors)/4)
        LONG (__etext)
        LONG (__data_start__)
        LONG ((__data_end__ - __data_start__)/4)
        __copy_table_end__ = .;
    } > code

    .zero.table (READONLY): ALIGN(4)
    {
        __zero_table_start__ = .;
        LONG(__bss_start__)
        LONG((__bss_end__ - __bss_start__)/4)
        __zero_table_end__ = .;
    } > code

    __etext = .;

    .ramVectors (NOLOAD) : ALIGN(RAMVECTORS_ALIGNMENT)
    {
        __ram_vectors_start__ = .;
        KEEP(*(.ram_vectors))
        __ram_vectors_end__ = .;
    } > data :NONE

    .data __ram_vectors_end__ : AT(CODE_XIP_LMA + __etext - ORIGIN(code)) ALIGN(4)
    {
        __data_start__ = .;
        *(vtable)
        *(.data*)
        KEEP(*(.jcr*))
        . = ALIGN(4);
        KEEP(*(.cy_ramfunc*))
        . = ALIGN(4);
        __data_end__ = .;
    } > data :DATA_INIT_phdr

    ASSERT((__etext + (__data_end__ - __data_start__)) <=
           (ORIGIN(code) + CODE_XIP_SIZE), "XIP code overflowed")

    .noinit (NOLOAD) : ALIGN(8)
    {
        KEEP(*(.noinit))
    } > data

    .cy_sharedmem (NOLOAD) : ALIGN(8)
    {
        __public_ram_start__ = .;
        KEEP(*(.cy_sharedmem))
        . = ALIGN(8);
        __public_ram_end__ = .;
    } > m33ns_shm_data :NONE

    .bss (NOLOAD) : ALIGN(4)
    {
        __bss_start__ = .;
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        __bss_end__ = .;
    } > data

    .heap (NOLOAD) : ALIGN(8)
    {
        __HeapBase = .;
        __end__ = .;
        end = __end__;
        KEEP(*(.heap*))
        . = ALIGN(8);
        . = ORIGIN(data) + LENGTH(data) - STACK_SIZE;
        __HeapLimit = .;
    } > data

    .stack_dummy (NOLOAD) :
    {
        KEEP(*(.stack*))
    } > data

    . = ALIGN(32);
    __StackTop = ORIGIN(data) + LENGTH(data);
    __StackLimit = __StackTop - STACK_SIZE;
    PROVIDE(__stack = __StackTop);

    ASSERT(__StackLimit >= __HeapLimit, "region RAM overflowed with stack")
}
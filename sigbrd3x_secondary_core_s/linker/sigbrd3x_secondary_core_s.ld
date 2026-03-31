/*
 * GENERATED FILE - DO NOT EDIT
 * Copyright 2008-2013 Code Red Technologies Ltd,
 * Copyright 2013-2025 NXP
 * SPDX-License-Identifier: BSD-3-Clause
 * Generated linker script file for MCXN947
 * Created from linkscript.ldt by FMCreateLinkLibraries
 * Using Freemarker v2.3.30
 * MCUXpresso IDE v24.12 [Build 148] [2025-01-10] on Feb 12, 2025, 12:55:48 PM
 */

INCLUDE "sigbrd3x_secondary_core_s_library.ld"
INCLUDE "sigbrd3x_secondary_core_s_memory.ld"

ENTRY(ResetISR)

SECTIONS
{
     /* MAIN TEXT SECTION */
    .text : ALIGN(4)
    {
        FILL(0xff)
        __vectors_start__ = ABSOLUTE(.) ;
        KEEP(*(.isr_vector))
        /* Global Section Table */
        . = ALIGN(4) ;
        link_fusa_flash_crc_start = .;  /* FUSA CRC structure address - begin */
        KEEP(*(.flash_crc_section*))    /* FUSA CRC section */
        link_fusa_flash_crc_end = .; 	/* FUSA CRC structure address - end */

        __section_table_start = .;
        __data_section_table = .;
        LONG(LOADADDR(.data));
        LONG(    ADDR(.data));
        LONG(  SIZEOF(.data));
        LONG(LOADADDR(.data_RAM2));
        LONG(    ADDR(.data_RAM2));
        LONG(  SIZEOF(.data_RAM2));
        __data_section_table_end = .;
        __bss_section_table = .;
        LONG(    ADDR(.bss));
        LONG(  SIZEOF(.bss));
        LONG(    ADDR(.bss_RAM2));
        LONG(  SIZEOF(.bss_RAM2));
        __bss_section_table_end = .;
        __section_table_end = . ;
        /* End of Global Section Table */

        *(.after_vectors*)
		. = ALIGN(8);
    } > Ram1
    
    .text : ALIGN(4)
    {
       link_fusa_code_start = .; 	/* FUSA code start address*/
       *(.text*)
       *(.rodata .rodata.* .constdata .constdata.*)
       . = ALIGN(4);
       link_fusa_code_end = .;		/* FUSA code end address*/  
    } > Ram1   
    
    
    /*
     * for exception handling/unwind - some Newlib functions (in common
     * with C++ and STDC++) use this.
     */
    .ARM.extab : ALIGN(4)
    {
        *(.ARM.extab* .gnu.linkonce.armextab.*)
    } > Ram1

    .ARM.exidx : ALIGN(4)
    {
        __exidx_start = .;
        *(.ARM.exidx* .gnu.linkonce.armexidx.*)
        __exidx_end = .;
    } > Ram1
 
    _etext = .;
        
    /* DATA section for rpmsg_sh_mem */

    .data_RAM2 : ALIGN(4)
    {
        FILL(0xff)
        PROVIDE(__start_data_RAM2 = .) ;
        PROVIDE(__start_data_rpmsg_sh_mem = .) ;
        *(.ramfunc.$RAM2)
        *(.ramfunc.$rpmsg_sh_mem)
        *(.data.$RAM2)
        *(.data.$rpmsg_sh_mem)
        *(.data.$RAM2.*)
        *(.data.$rpmsg_sh_mem.*)
        . = ALIGN(4) ;
        PROVIDE(__end_data_RAM2 = .) ;
        PROVIDE(__end_data_rpmsg_sh_mem = .) ;
     } > rpmsg_sh_mem AT>Ram1

    /* MAIN DATA SECTION */
    .uninit_RESERVED (NOLOAD) : ALIGN(4)
    {
        _start_uninit_RESERVED = .;
        KEEP(*(.bss.$RESERVED*))
       . = ALIGN(4) ;
        _end_uninit_RESERVED = .;
    } > Ram1 AT> Ram1

    /* Main DATA section (Ram1) */
    .data : ALIGN(4)
    {
       FILL(0xff)
       _data = . ;
       PROVIDE(__start_data_RAM = .) ;
       PROVIDE(__start_data_Ram1 = .) ;
       link_fusa_ramdata_start = .;		/* FUSA ram data start address */
       *(vtable)
       *(.ramfunc*)
       KEEP(*(CodeQuickAccess))
       KEEP(*(DataQuickAccess))
       *(RamFunction)
       . = ALIGN(4) ;
       link_fusa_codedata_start = .;	/* FUSA ram data after image coppy start address */
       *(.data*)
       . = ALIGN(4) ;
       link_fusa_codedata_end = .;		/* FUSA ram data after image coppy end address */
       . = ALIGN(4) ;
       link_fusa_ramdata_end = .;		/* FUSA ram data end address */
       _edata = . ;
       PROVIDE(__end_data_RAM = .) ;
       PROVIDE(__end_data_Ram1 = .) ;
    } > Ram1 AT>Ram1

    /* BSS section for rpmsg_sh_mem */
    .bss_RAM2 (NOLOAD) : ALIGN(4)
    {
       PROVIDE(__start_bss_RAM2 = .) ;
       PROVIDE(__start_bss_rpmsg_sh_mem = .) ;
       *(.bss.$RAM2)
       *(.bss.$rpmsg_sh_mem)
       *(.bss.$RAM2.*)
       *(.bss.$rpmsg_sh_mem.*)
       . = ALIGN (. != 0 ? 4 : 1) ; /* avoid empty segment */
       PROVIDE(__end_bss_RAM2 = .) ;
       PROVIDE(__end_bss_rpmsg_sh_mem = .) ;
    } > rpmsg_sh_mem AT> rpmsg_sh_mem

    /* MAIN BSS SECTION */
    .bss (NOLOAD) : ALIGN(4)
    {
        _bss = .;
        PROVIDE(__start_bss_RAM = .) ;
        PROVIDE(__start_bss_Ram1 = .) ;
        link_fusa_bss_data_start__ = .;	/* FUSA ram start addres of bss data */
        *(.bss*)
        *(.safety_var_bss_section) 		/* FUSA safety variables section */
        *(COMMON)
        . = ALIGN(4) ;
        link_fusa_bss_data_end__ = .;	/* FUSA ram end addres of bss data */
        _ebss = .;
        PROVIDE(__end_bss_RAM = .) ;
        PROVIDE(__end_bss_Ram1 = .) ;
        PROVIDE(end = .);
    } > Ram1 AT> Ram1

    /* NOINIT section for rpmsg_sh_mem */
    .noinit_RAM2 (NOLOAD) : ALIGN(4)
    {
       PROVIDE(__start_noinit_RAM2 = .) ;
       PROVIDE(__start_noinit_rpmsg_sh_mem = .) ;
       *(.noinit.$RAM2)
       *(.noinit.$rpmsg_sh_mem)
       *(.noinit.$RAM2.*)
       *(.noinit.$rpmsg_sh_mem.*)
       . = ALIGN(4) ;
       PROVIDE(__end_noinit_RAM2 = .) ;
       PROVIDE(__end_noinit_rpmsg_sh_mem = .) ;
    } > rpmsg_sh_mem AT> rpmsg_sh_mem

    /* DEFAULT NOINIT SECTION */
    .noinit (NOLOAD): ALIGN(4)
    {
        _noinit = .;
        PROVIDE(__start_noinit_RAM = .) ;
        PROVIDE(__start_noinit_Ram1 = .) ;
        *(.noinit*)
        *(.safety_var_wd_noinit) 			/* JL noinit section - WD power on reste test */
         . = ALIGN(4) ;
        _end_noinit = .;
       PROVIDE(__end_noinit_RAM = .) ;
       PROVIDE(__end_noinit_Ram1 = .) ;        
    } > Ram1 AT> Ram1

    /* Reserve and place Heap within memory map */
    _HeapSize = 0x0040;
    .heap (NOLOAD) :  ALIGN(4)
    {
        _pvHeapStart = .;
        . += _HeapSize;
        . = ALIGN(4);
        _pvHeapLimit = .;
    } > Ram1
     
	/* FUSA RAM backup for RAM test */
    .Ram_Backup_Safety :  ALIGN(4) 
     {
        _pRamBackupStart = .;
        *(.ram_backup_section*)
        . = ALIGN(4);
        _pRamBackupEnd = .;

     } > Ram1

     _StackSize = 0x400;
     /* Reserve space in memory for Stack */
    .heap2stackfill (NOLOAD) :
    {
        . += _StackSize;
    } > Ram1
    
    stack_test_block_size = 0x10; /* JL debug tmp */
	_StackSize_StackTestArea = _StackSize + stack_test_block_size; /* JL debug tmp */
	_StackSize_StackTestAreaBottom = _StackSize + stack_test_block_size + stack_test_block_size; /* JL debug tmp */
   /* Area for pattern placement under stack bottom */
    .stack_test_bottom ORIGIN(Ram1) + LENGTH(Ram1) - _StackSize_StackTestAreaBottom - 0:  ALIGN(4) /* JL debug tmp */
    {
    	link_safety_stack_base = .; 
        . = ALIGN(4);
    } > Ram1
     
    /* Locate actual Stack in memory map */
    .stack ORIGIN(Ram1) + LENGTH(Ram1) - _StackSize_StackTestArea - 0 (NOLOAD) :  ALIGN(4)
    {
        _vStackBase = .;
        . = ALIGN(4);
        _vStackTop = . + _StackSize;

    } > Ram1
    
    /* Area for pattern placement over stack top */
    .stack_test_top ORIGIN(Ram1) + LENGTH(Ram1) - stack_test_block_size - 0:  ALIGN(4)
    { 
    	link_safety_stack_top = .; 
        . = ALIGN(4);
    } > Ram1

    /* Provide basic symbols giving location and size of main text
     * block, including initial values of RW data sections. Note that
     * these will need extending to give a complete picture with
     * complex images (e.g multiple Flash banks).
     */
    _image_start = LOADADDR(.text);
    _image_end = LOADADDR(.data) + SIZEOF(.data);
    _image_size = _image_end - _image_start;
}
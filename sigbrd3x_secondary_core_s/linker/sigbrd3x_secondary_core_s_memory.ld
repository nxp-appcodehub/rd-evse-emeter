/*
 * GENERATED FILE - DO NOT EDIT
 * Copyright 2008-2013 Code Red Technologies Ltd,
 * Copyright 2013-2025 NXP
 * SPDX-License-Identifier: BSD-3-Clause
 * Generated linker script file for MCXN947
 * Created from memory.ldt by FMCreateLinkMemory
 * Using Freemarker v2.3.30
 * MCUXpresso IDE v24.12 [Build 148] [2025-01-10] on Feb 12, 2025, 12:55:48 PM
 */

MEMORY
{
  /* Define each memory region */
  Ram1 (rwx) : ORIGIN = 0x3004e000, LENGTH = 0x1a000 /* 104K bytes (alias RAM) */  
  rpmsg_sh_mem (rwx) : ORIGIN = 0x3004c000, LENGTH = 0x2000 /* 8K bytes (alias RAM2) */  
}

  /* Define a symbol for the top of each memory region */
  __base_Ram1 = 0x3004e000  ; /* Ram1 */  
  __base_RAM = 0x3004e000 ; /* RAM */  
  __top_Ram1 = 0x3004e000 + 0x1a000 ; /* 104K bytes */  
  __top_RAM = 0x3004e000 + 0x1a000 ; /* 104K bytes */  
  __base_rpmsg_sh_mem = 0x3004c000  ; /* rpmsg_sh_mem */  
  __base_RAM2 = 0x3004c000 ; /* RAM2 */  
  __top_rpmsg_sh_mem = 0x3004c000 + 0x2000 ; /* 8K bytes */  
  __top_RAM2 = 0x3004c000 + 0x2000 ; /* 8K bytes */  

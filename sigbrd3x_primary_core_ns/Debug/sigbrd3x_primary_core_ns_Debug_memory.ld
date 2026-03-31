/*
 * GENERATED FILE - DO NOT EDIT
 * Copyright 2008-2013 Code Red Technologies Ltd,
 * Copyright 2013-2026 NXP
 * SPDX-License-Identifier: BSD-3-Clause
 * Generated linker script file for MCXN947
 * Created from memory.ldt by FMCreateLinkMemory
 * Using Freemarker v2.3.30
 * MCUXpresso IDE v24.12 [Build 148] [2025-01-10] on Mar 30, 2026, 2:20:42 PM
 */

MEMORY
{
  /* Define each memory region */
  PROGRAM_FLASH (rx) : ORIGIN = 0x70000, LENGTH = 0x90000 /* 576K bytes (alias Flash) */  
  Ram0 (rwx) : ORIGIN = 0x20010000, LENGTH = 0x30000 /* 192K bytes (alias RAM) */  
}

  /* Define a symbol for the top of each memory region */
  __base_PROGRAM_FLASH = 0x70000  ; /* PROGRAM_FLASH */  
  __base_Flash = 0x70000 ; /* Flash */  
  __top_PROGRAM_FLASH = 0x70000 + 0x90000 ; /* 576K bytes */  
  __top_Flash = 0x70000 + 0x90000 ; /* 576K bytes */  
  __base_Ram0 = 0x20010000  ; /* Ram0 */  
  __base_RAM = 0x20010000 ; /* RAM */  
  __top_Ram0 = 0x20010000 + 0x30000 ; /* 192K bytes */  
  __top_RAM = 0x20010000 + 0x30000 ; /* 192K bytes */  

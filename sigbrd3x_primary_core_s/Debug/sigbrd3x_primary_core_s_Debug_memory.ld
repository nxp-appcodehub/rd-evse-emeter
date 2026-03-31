/*
 * GENERATED FILE - DO NOT EDIT
 * Copyright 2008-2013 Code Red Technologies Ltd,
 * Copyright 2013-2026 NXP
 * SPDX-License-Identifier: BSD-3-Clause
 * Generated linker script file for MCXN947
 * Created from memory.ldt by FMCreateLinkMemory
 * Using Freemarker v2.3.30
 * MCUXpresso IDE v24.12 [Build 148] [2025-01-10] on Mar 30, 2026, 2:19:37 PM
 */

MEMORY
{
  /* Define each memory region */
  PROGRAM_FLASH (rx) : ORIGIN = 0x10000000, LENGTH = 0x60000 /* 384K bytes (alias Flash) */  
  SG_veneer_table (rx) : ORIGIN = 0x10068000, LENGTH = 0x8000 /* 32K bytes (alias Flash2) */  
  FLASH_DATA (rx) : ORIGIN = 0x10060000, LENGTH = 0x8000 /* 32K bytes (alias Flash3) */  
  FLASH_NS (rx) : ORIGIN = 0x10070000, LENGTH = 0x90000 /* 576K bytes (alias Flash4) */  
  Ram0 (rwx) : ORIGIN = 0x30000000, LENGTH = 0x8000 /* 32K bytes (alias RAM) */  
  BOOT_SECONDARY_CODE (rwx) : ORIGIN = 0x3004e000, LENGTH = 0x1a000 /* 104K bytes (alias RAM2) */  
  rpmsg_sh_mem (rwx) : ORIGIN = 0x3004c000, LENGTH = 0x2000 /* 8K bytes (alias RAM3) */  
}

  /* Define a symbol for the top of each memory region */
  __base_PROGRAM_FLASH = 0x10000000  ; /* PROGRAM_FLASH */  
  __base_Flash = 0x10000000 ; /* Flash */  
  __top_PROGRAM_FLASH = 0x10000000 + 0x60000 ; /* 384K bytes */  
  __top_Flash = 0x10000000 + 0x60000 ; /* 384K bytes */  
  __base_SG_veneer_table = 0x10068000  ; /* SG_veneer_table */  
  __base_Flash2 = 0x10068000 ; /* Flash2 */  
  __top_SG_veneer_table = 0x10068000 + 0x8000 ; /* 32K bytes */  
  __top_Flash2 = 0x10068000 + 0x8000 ; /* 32K bytes */  
  __base_FLASH_DATA = 0x10060000  ; /* FLASH_DATA */  
  __base_Flash3 = 0x10060000 ; /* Flash3 */  
  __top_FLASH_DATA = 0x10060000 + 0x8000 ; /* 32K bytes */  
  __top_Flash3 = 0x10060000 + 0x8000 ; /* 32K bytes */  
  __base_FLASH_NS = 0x10070000  ; /* FLASH_NS */  
  __base_Flash4 = 0x10070000 ; /* Flash4 */  
  __top_FLASH_NS = 0x10070000 + 0x90000 ; /* 576K bytes */  
  __top_Flash4 = 0x10070000 + 0x90000 ; /* 576K bytes */  
  __base_Ram0 = 0x30000000  ; /* Ram0 */  
  __base_RAM = 0x30000000 ; /* RAM */  
  __top_Ram0 = 0x30000000 + 0x8000 ; /* 32K bytes */  
  __top_RAM = 0x30000000 + 0x8000 ; /* 32K bytes */  
  __base_BOOT_SECONDARY_CODE = 0x3004e000  ; /* BOOT_SECONDARY_CODE */  
  __base_RAM2 = 0x3004e000 ; /* RAM2 */  
  __top_BOOT_SECONDARY_CODE = 0x3004e000 + 0x1a000 ; /* 104K bytes */  
  __top_RAM2 = 0x3004e000 + 0x1a000 ; /* 104K bytes */  
  __base_rpmsg_sh_mem = 0x3004c000  ; /* rpmsg_sh_mem */  
  __base_RAM3 = 0x3004c000 ; /* RAM3 */  
  __top_rpmsg_sh_mem = 0x3004c000 + 0x2000 ; /* 8K bytes */  
  __top_RAM3 = 0x3004c000 + 0x2000 ; /* 8K bytes */  

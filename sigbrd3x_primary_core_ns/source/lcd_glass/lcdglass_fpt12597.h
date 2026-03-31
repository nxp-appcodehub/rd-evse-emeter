/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef __LCDGLASS_H
#define __LCDGLASS_H

#include <stdint.h>
#include "reg_pca85176.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/
/* LCD segment initialization constant, Big segments */
#define SEGMENTB_A      0x10
#define SEGMENTB_B      0x01
#define SEGMENTB_C      0x04
#define SEGMENTB_D      0x80
#define SEGMENTB_E      0x40
#define SEGMENTB_F      0x20
#define SEGMENTB_G      0x02
#define SEGMENTB_P      0x01                     /* Point, decimal point */       

/* LCD segment initialization constant, Small segments */
#define SEGMENTS_A      0x01
#define SEGMENTS_B      0x10
#define SEGMENTS_C      0x40
#define SEGMENTS_D      0x08
#define SEGMENTS_E      0x04
#define SEGMENTS_F      0x02
#define SEGMENTS_G      0x20
#define SEGMENTS_P      0x01                     /* Point, decimal point */       

/* LCD segment initialization constant */

/* Glass Mapping Segment GM_SEG_0 */
#define SEGMENT_S18     0x80                    /* Part of GM_SEG_0 */
#define SEGMENT_S16     0x40                    /* Part of GM_SEG_0 */
#define SEGMENT_S14     0x20                    /* Part of GM_SEG_0 */
#define SEGMENT_S1      0x10                    /* Part of GM_SEG_0 */
#define SEGMENT_S17     0x08                    /* Part of GM_SEG_0 */
#define SEGMENT_S15     0x04                    /* Part of GM_SEG_0 */
#define SEGMENT_S3      0x02                    /* Part of GM_SEG_0 */
#define SEGMENT_S2      0x01                    /* Part of GM_SEG_0 */

/* Glass Mapping Segment GM_SEG_1 */
#define SEGMENT_S11     0x80                    /* Part of GM_SEG_1 */
#define SEGMENT_S9      0x40                    /* Part of GM_SEG_1 */
#define SEGMENT_S8      0x20                    /* Part of GM_SEG_1 */
#define SEGMENT_S6      0x10                    /* Part of GM_SEG_1 */
#define SEGMENT_S10     0x08                    /* Part of GM_SEG_1 */
#define SEGMENT_S7      0x04                    /* Part of GM_SEG_1 */
#define SEGMENT_S4      0x02                    /* Part of GM_SEG_1 */
#define SEGMENT_S5      0x01                    /* Part of GM_SEG_1 */

/* Glass Mapping Segment GM_SEG_2 */
#define SEGMENT_S12     0x80                    /* Part of GM_SEG_2 */
#define SEGMENT_L1      0x40                    /* Part of GM_SEG_2 */
#define SEGMENT_L2      0x20                    /* Part of GM_SEG_2 */
#define SEGMENT_L3      0x10                    /* Part of GM_SEG_2 */
#define SEGMENT_S27     0x08                    /* Part of GM_SEG_2 */
#define SEGMENT_S26     0x04                    /* Part of GM_SEG_2 */
#define SEGMENT_S24     0x02                    /* Part of GM_SEG_2 */
#define SEGMENT_S25     0x01                    /* Part of GM_SEG_2 */

/* Glass Mapping Segment GM_SEG_3 */
#define SEGMENT_T4      0x80                    /* Part of GM_SEG_3 */
#define SEGMENT_S21     0x40                    /* Part of GM_SEG_3 */
#define SEGMENT_S22     0x20                    /* Part of GM_SEG_3 */
#define SEGMENT_S23     0x10                    /* Part of GM_SEG_3 */
#define SEGMENT_T3      0x08                    /* Part of GM_SEG_3 */
#define SEGMENT_T2      0x04                    /* Part of GM_SEG_3 */
#define SEGMENT_T1      0x02                    /* Part of GM_SEG_3 */
#define SEGMENT_S20     0x01                    /* Part of GM_SEG_3 */

/* Glass Mapping Segment GM_NUM_6 */
#define SEGMENT_S29     0x08                    /* Part of GM_NUM_6 */

/* Glass Mapping Segment GM_NUM_7 */
#define SEGMENT_D5      0x08                    /* Part of GM_NUM_7 */

/* Glass Mapping Segment GM_NUM_8 */
#define SEGMENT_D7      0x08                    /* Part of GM_NUM_8 */

/* Glass Mapping Segment GM_NUM_9 */
#define SEGMENT_D6      0x08                    /* Part of GM_NUM_9 */

/* Glass Mapping Segment GM_NUM_10 */
#define SEGMENT_D8      0x08                    /* Part of GM_NUM_10 */

/* Glass Mapping Segment GM_NUM_11 */
#define SEGMENT_D9      0x08                    /* Part of GM_NUM_11 */

/* Glass Mapping Segment GM_NUM_12 */
#define SEGMENT_S28     0x08                    /* Part of GM_NUM_12 */

/* Glass Mapping Segment GM_NUM_13 */
#define SEGMENT_S13     0x08                    /* Part of GM_NUM_13 */

/* Glass Mapping Segment GM_NUM_5 */
#define SEGMENT_S19     0x80                    /* Part of GM_NUM_5 */

/* Glass Mapping Segment GM_NUM_4 */
#define SEGMENT_D4      0x80                    /* Part of GM_NUM_4 */

/* Glass Mapping Segment GM_NUM_3 */
#define SEGMENT_D3      0x80                    /* Part of GM_NUM_3 */

/* Glass Mapping Segment GM_NUM_2 */
#define SEGMENT_D2      0x80                    /* Part of GM_NUM_2 */

/* Glass Mapping Segment GM_NUM_1 */
#define SEGMENT_D1      0x80                    /* Part of GM_NUM_1 */

/* LCD number mapping in Glass, Index in LCD Glass data array */
#define GM_SEG_0        0x00
#define GM_NUM_6        0x01        
#define GM_NUM_7        0x02
#define GM_NUM_8        0x03
#define GM_NUM_9        0x04
#define GM_NUM_10       0x05
#define GM_NUM_11       0x06
#define GM_NUM_12       0x07
#define GM_NUM_13       0x08
#define GM_SEG_1        0x09
#define GM_SEG_2        0x0A
#define GM_SEG_3        0x0B
#define GM_NUM_5        0x0C
#define GM_NUM_4        0x0D
#define GM_NUM_3        0x0E
#define GM_NUM_2        0x0F
#define GM_NUM_1        0x10

/* LCD number constant, Big segments */
#define NUMB_0          ( SEGMENTB_A | SEGMENTB_B | SEGMENTB_C | SEGMENTB_D | SEGMENTB_E | SEGMENTB_F )
#define NUMB_1          ( SEGMENTB_B | SEGMENTB_C)
#define NUMB_2          ( SEGMENTB_A | SEGMENTB_B | SEGMENTB_D | SEGMENTB_E | SEGMENTB_G )
#define NUMB_3          ( SEGMENTB_A | SEGMENTB_B | SEGMENTB_C | SEGMENTB_D | SEGMENTB_G )
#define NUMB_4          ( SEGMENTB_B | SEGMENTB_C | SEGMENTB_F | SEGMENTB_G )
#define NUMB_5          ( SEGMENTB_A | SEGMENTB_C | SEGMENTB_D | SEGMENTB_F | SEGMENTB_G )
#define NUMB_6          ( SEGMENTB_A | SEGMENTB_C | SEGMENTB_D | SEGMENTB_E | SEGMENTB_F | SEGMENTB_G )
#define NUMB_7          ( SEGMENTB_A | SEGMENTB_B | SEGMENTB_C )
#define NUMB_8          ( SEGMENTB_A | SEGMENTB_B | SEGMENTB_C | SEGMENTB_D | SEGMENTB_E | SEGMENTB_F | SEGMENTB_G )
#define NUMB_9          ( SEGMENTB_A | SEGMENTB_B | SEGMENTB_C | SEGMENTB_D | SEGMENTB_F | SEGMENTB_G )
#define NUMB_SPACE      0x00U        

/* LCD number constant, Small segments */
#define NUMS_0          ( SEGMENTS_A | SEGMENTS_B | SEGMENTS_C | SEGMENTS_D | SEGMENTS_E | SEGMENTS_F )
#define NUMS_1          ( SEGMENTS_B | SEGMENTS_C)
#define NUMS_2          ( SEGMENTS_A | SEGMENTS_B | SEGMENTS_D | SEGMENTS_E | SEGMENTS_G )
#define NUMS_3          ( SEGMENTS_A | SEGMENTS_B | SEGMENTS_C | SEGMENTS_D | SEGMENTS_G )
#define NUMS_4          ( SEGMENTS_B | SEGMENTS_C | SEGMENTS_F | SEGMENTS_G )
#define NUMS_5          ( SEGMENTS_A | SEGMENTS_C | SEGMENTS_D | SEGMENTS_F | SEGMENTS_G )
#define NUMS_6          ( SEGMENTS_A | SEGMENTS_C | SEGMENTS_D | SEGMENTS_E | SEGMENTS_F | SEGMENTS_G )
#define NUMS_7          ( SEGMENTS_A | SEGMENTS_B | SEGMENTS_C )
#define NUMS_8          ( SEGMENTS_A | SEGMENTS_B | SEGMENTS_C | SEGMENTS_D | SEGMENTS_E | SEGMENTS_F | SEGMENTS_G )
#define NUMS_9          ( SEGMENTS_A | SEGMENTS_B | SEGMENTS_C | SEGMENTS_D | SEGMENTS_F | SEGMENTS_G )
#define NUMS_SPACE      0x00U        

/* LCD characters, Big segments */
#define CHAR_C          ( SEGMENTB_A | SEGMENTB_D | SEGMENTB_E | SEGMENTB_F )
#define CHAR_d          ( SEGMENTB_B | SEGMENTB_C | SEGMENTB_D | SEGMENTB_E | SEGMENTB_G )
#define CHAR_t          ( SEGMENTB_D | SEGMENTB_E | SEGMENTB_F | SEGMENTB_G )
#define CHAR_i          ( SEGMENTB_E | SEGMENTB_F )
#define CHAR_e          ( SEGMENTB_A | SEGMENTB_D | SEGMENTB_E | SEGMENTB_F | SEGMENTB_G)

void LCD_NextDisplay(void);

#endif /* _LCDGLASS_ */

/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */


#include "FuSa_program_flow.h"

const uint32_t ui32MainNodes[MAX_NODES]=
{
	NODE_MAIN_1 ,
	NODE_MAIN_2 ,
	NODE_MAIN_3 ,
	NODE_MAIN_4 ,
	NODE_MAIN_5 ,
	NODE_MAIN_6 ,
	NODE_MAIN_7 ,
	NODE_MAIN_8 ,
	NODE_MAIN_9 ,
	NODE_MAIN_10,
	NODE_MAIN_11,
	NODE_MAIN_12,
	NODE_MAIN_13,
	NODE_MAIN_14,
	NODE_MAIN_15,
	NODE_MAIN_16,
	NODE_MAIN_17,
	NODE_MAIN_18,
	NODE_MAIN_19,
	NODE_MAIN_20,
	NODE_MAIN_21,
	NODE_MAIN_22,
	NODE_MAIN_23,
	NODE_MAIN_24,
	NODE_MAIN_25,
	NODE_MAIN_26,
	NODE_MAIN_27,
	NODE_MAIN_28,
	NODE_MAIN_29,
	NODE_MAIN_30,
	NODE_MAIN_31,
	NODE_MAIN_32,
	NODE_MAIN_33,
	NODE_MAIN_34,
	NODE_MAIN_35,
	NODE_MAIN_36,
	NODE_MAIN_37,
	NODE_MAIN_38,
	NODE_MAIN_39,
	NODE_MAIN_40,
	NODE_MAIN_41,
	NODE_MAIN_42,
	NODE_MAIN_43,
	NODE_MAIN_44,
	NODE_MAIN_45,
	NODE_MAIN_46,
	NODE_MAIN_47,
	NODE_MAIN_48,
	NODE_MAIN_49,
	NODE_MAIN_50
};

const uint32_t ui32MainNodesD[MAX_NODES]=
{
	NODE_MAIN_1^NODE_MAIN_2  ,
	NODE_MAIN_2^NODE_MAIN_3  ,
	NODE_MAIN_3^NODE_MAIN_4  ,
	NODE_MAIN_4^NODE_MAIN_5  ,
	NODE_MAIN_5^NODE_MAIN_6  ,
	NODE_MAIN_6^NODE_MAIN_7  ,
	NODE_MAIN_7^NODE_MAIN_8  ,
	NODE_MAIN_8^NODE_MAIN_9  ,
	NODE_MAIN_9^NODE_MAIN_10 ,
	NODE_MAIN_10^NODE_MAIN_11,
	NODE_MAIN_11^NODE_MAIN_12,
	NODE_MAIN_12^NODE_MAIN_13,
	NODE_MAIN_13^NODE_MAIN_14,
	NODE_MAIN_14^NODE_MAIN_15,
	NODE_MAIN_15^NODE_MAIN_16,
	NODE_MAIN_16^NODE_MAIN_17,
	NODE_MAIN_17^NODE_MAIN_18,
	NODE_MAIN_18^NODE_MAIN_19,
	NODE_MAIN_19^NODE_MAIN_20,
	NODE_MAIN_20^NODE_MAIN_21,
	NODE_MAIN_21^NODE_MAIN_22,
	NODE_MAIN_22^NODE_MAIN_23,
	NODE_MAIN_23^NODE_MAIN_24,
	NODE_MAIN_24^NODE_MAIN_25,
	NODE_MAIN_25^NODE_MAIN_26,
	NODE_MAIN_26^NODE_MAIN_27,
	NODE_MAIN_27^NODE_MAIN_28,
	NODE_MAIN_28^NODE_MAIN_29,
	NODE_MAIN_29^NODE_MAIN_30,
	NODE_MAIN_30^NODE_MAIN_31,
	NODE_MAIN_31^NODE_MAIN_32,
	NODE_MAIN_32^NODE_MAIN_33,
	NODE_MAIN_33^NODE_MAIN_34,
	NODE_MAIN_34^NODE_MAIN_35,
	NODE_MAIN_35^NODE_MAIN_36,
	NODE_MAIN_36^NODE_MAIN_37,
	NODE_MAIN_37^NODE_MAIN_38,
	NODE_MAIN_38^NODE_MAIN_39,
	NODE_MAIN_39^NODE_MAIN_40,
	NODE_MAIN_40^NODE_MAIN_41,
	NODE_MAIN_41^NODE_MAIN_42,
	NODE_MAIN_42^NODE_MAIN_43,
	NODE_MAIN_43^NODE_MAIN_44,
	NODE_MAIN_44^NODE_MAIN_45,
	NODE_MAIN_45^NODE_MAIN_46,
	NODE_MAIN_46^NODE_MAIN_47,
	NODE_MAIN_47^NODE_MAIN_48,
	NODE_MAIN_48^NODE_MAIN_49,
	NODE_MAIN_49^NODE_MAIN_50
};

const uint32_t ui32FastLoopNodes[MAX_NODES]=
{
	NODE_FAST_LOOP_1 ,
	NODE_FAST_LOOP_2 ,
	NODE_FAST_LOOP_3 ,
	NODE_FAST_LOOP_4 ,
	NODE_FAST_LOOP_5 ,
	NODE_FAST_LOOP_6 ,
	NODE_FAST_LOOP_7 ,
	NODE_FAST_LOOP_8 ,
	NODE_FAST_LOOP_9 ,
	NODE_FAST_LOOP_10,
	NODE_FAST_LOOP_11,
	NODE_FAST_LOOP_12,
	NODE_FAST_LOOP_13,
	NODE_FAST_LOOP_14,
	NODE_FAST_LOOP_15,
	NODE_FAST_LOOP_16,
	NODE_FAST_LOOP_17,
	NODE_FAST_LOOP_18,
	NODE_FAST_LOOP_19,
	NODE_FAST_LOOP_20,
	NODE_FAST_LOOP_21,
	NODE_FAST_LOOP_22,
	NODE_FAST_LOOP_23,
	NODE_FAST_LOOP_24,
	NODE_FAST_LOOP_25,
	NODE_FAST_LOOP_26,
	NODE_FAST_LOOP_27,
	NODE_FAST_LOOP_28,
	NODE_FAST_LOOP_29,
	NODE_FAST_LOOP_30,
	NODE_FAST_LOOP_31,
	NODE_FAST_LOOP_32,
	NODE_FAST_LOOP_33,
	NODE_FAST_LOOP_34,
	NODE_FAST_LOOP_35,
	NODE_FAST_LOOP_36,
	NODE_FAST_LOOP_37,
	NODE_FAST_LOOP_38,
	NODE_FAST_LOOP_39,
	NODE_FAST_LOOP_40,
	NODE_FAST_LOOP_41,
	NODE_FAST_LOOP_42,
	NODE_FAST_LOOP_43,
	NODE_FAST_LOOP_44,
	NODE_FAST_LOOP_45,
	NODE_FAST_LOOP_46,
	NODE_FAST_LOOP_47,
	NODE_FAST_LOOP_48,
	NODE_FAST_LOOP_49,
	NODE_FAST_LOOP_50
};

const uint32_t ui32FastLoopNodesD[MAX_NODES]=
{
	NODE_FAST_LOOP_1^NODE_FAST_LOOP_2  ,
	NODE_FAST_LOOP_2^NODE_FAST_LOOP_3  ,
	NODE_FAST_LOOP_3^NODE_FAST_LOOP_4  ,
	NODE_FAST_LOOP_4^NODE_FAST_LOOP_5  ,
	NODE_FAST_LOOP_5^NODE_FAST_LOOP_6  ,
	NODE_FAST_LOOP_6^NODE_FAST_LOOP_7  ,
	NODE_FAST_LOOP_7^NODE_FAST_LOOP_8  ,
	NODE_FAST_LOOP_8^NODE_FAST_LOOP_9  ,
	NODE_FAST_LOOP_9^NODE_FAST_LOOP_10 ,
	NODE_FAST_LOOP_10^NODE_FAST_LOOP_11,
	NODE_FAST_LOOP_11^NODE_FAST_LOOP_12,
	NODE_FAST_LOOP_12^NODE_FAST_LOOP_13,
	NODE_FAST_LOOP_13^NODE_FAST_LOOP_14,
	NODE_FAST_LOOP_14^NODE_FAST_LOOP_15,
	NODE_FAST_LOOP_15^NODE_FAST_LOOP_16,
	NODE_FAST_LOOP_16^NODE_FAST_LOOP_17,
	NODE_FAST_LOOP_17^NODE_FAST_LOOP_18,
	NODE_FAST_LOOP_18^NODE_FAST_LOOP_19,
	NODE_FAST_LOOP_19^NODE_FAST_LOOP_20,
	NODE_FAST_LOOP_20^NODE_FAST_LOOP_21,
	NODE_FAST_LOOP_21^NODE_FAST_LOOP_22,
	NODE_FAST_LOOP_22^NODE_FAST_LOOP_23,
	NODE_FAST_LOOP_23^NODE_FAST_LOOP_24,
	NODE_FAST_LOOP_24^NODE_FAST_LOOP_25,
	NODE_FAST_LOOP_25^NODE_FAST_LOOP_26,
	NODE_FAST_LOOP_26^NODE_FAST_LOOP_27,
	NODE_FAST_LOOP_27^NODE_FAST_LOOP_28,
	NODE_FAST_LOOP_28^NODE_FAST_LOOP_29,
	NODE_FAST_LOOP_29^NODE_FAST_LOOP_30,
	NODE_FAST_LOOP_30^NODE_FAST_LOOP_31,
	NODE_FAST_LOOP_31^NODE_FAST_LOOP_32,
	NODE_FAST_LOOP_32^NODE_FAST_LOOP_33,
	NODE_FAST_LOOP_33^NODE_FAST_LOOP_34,
	NODE_FAST_LOOP_34^NODE_FAST_LOOP_35,
	NODE_FAST_LOOP_35^NODE_FAST_LOOP_36,
	NODE_FAST_LOOP_36^NODE_FAST_LOOP_37,
	NODE_FAST_LOOP_37^NODE_FAST_LOOP_38,
	NODE_FAST_LOOP_38^NODE_FAST_LOOP_39,
	NODE_FAST_LOOP_39^NODE_FAST_LOOP_40,
	NODE_FAST_LOOP_40^NODE_FAST_LOOP_41,
	NODE_FAST_LOOP_41^NODE_FAST_LOOP_42,
	NODE_FAST_LOOP_42^NODE_FAST_LOOP_43,
	NODE_FAST_LOOP_43^NODE_FAST_LOOP_44,
	NODE_FAST_LOOP_44^NODE_FAST_LOOP_45,
	NODE_FAST_LOOP_45^NODE_FAST_LOOP_46,
	NODE_FAST_LOOP_46^NODE_FAST_LOOP_47,
	NODE_FAST_LOOP_47^NODE_FAST_LOOP_48,
	NODE_FAST_LOOP_48^NODE_FAST_LOOP_49,
	NODE_FAST_LOOP_49^NODE_FAST_LOOP_50
};

const uint32_t ui32SlowLoopNodes[MAX_NODES]=
{
	NODE_SLOW_LOOP_1 ,
	NODE_SLOW_LOOP_2 ,
	NODE_SLOW_LOOP_3 ,
	NODE_SLOW_LOOP_4 ,
	NODE_SLOW_LOOP_5 ,
	NODE_SLOW_LOOP_6 ,
	NODE_SLOW_LOOP_7 ,
	NODE_SLOW_LOOP_8 ,
	NODE_SLOW_LOOP_9 ,
	NODE_SLOW_LOOP_10,
	NODE_SLOW_LOOP_11,
	NODE_SLOW_LOOP_12,
	NODE_SLOW_LOOP_13,
	NODE_SLOW_LOOP_14,
	NODE_SLOW_LOOP_15,
	NODE_SLOW_LOOP_16,
	NODE_SLOW_LOOP_17,
	NODE_SLOW_LOOP_18,
	NODE_SLOW_LOOP_19,
	NODE_SLOW_LOOP_20,
	NODE_SLOW_LOOP_21,
	NODE_SLOW_LOOP_22,
	NODE_SLOW_LOOP_23,
	NODE_SLOW_LOOP_24,
	NODE_SLOW_LOOP_25,
	NODE_SLOW_LOOP_26,
	NODE_SLOW_LOOP_27,
	NODE_SLOW_LOOP_28,
	NODE_SLOW_LOOP_29,
	NODE_SLOW_LOOP_30,
	NODE_SLOW_LOOP_31,
	NODE_SLOW_LOOP_32,
	NODE_SLOW_LOOP_33,
	NODE_SLOW_LOOP_34,
	NODE_SLOW_LOOP_35,
	NODE_SLOW_LOOP_36,
	NODE_SLOW_LOOP_37,
	NODE_SLOW_LOOP_38,
	NODE_SLOW_LOOP_39,
	NODE_SLOW_LOOP_40,
	NODE_SLOW_LOOP_41,
	NODE_SLOW_LOOP_42,
	NODE_SLOW_LOOP_43,
	NODE_SLOW_LOOP_44,
	NODE_SLOW_LOOP_45,
	NODE_SLOW_LOOP_46,
	NODE_SLOW_LOOP_47,
	NODE_SLOW_LOOP_48,
	NODE_SLOW_LOOP_49,
	NODE_SLOW_LOOP_50
};

const uint32_t ui32SlowLoopNodesD[MAX_NODES]=
{
	NODE_SLOW_LOOP_1^NODE_SLOW_LOOP_2  ,
	NODE_SLOW_LOOP_2^NODE_SLOW_LOOP_3  ,
	NODE_SLOW_LOOP_3^NODE_SLOW_LOOP_4  ,
	NODE_SLOW_LOOP_4^NODE_SLOW_LOOP_5  ,
	NODE_SLOW_LOOP_5^NODE_SLOW_LOOP_6  ,
	NODE_SLOW_LOOP_6^NODE_SLOW_LOOP_7  ,
	NODE_SLOW_LOOP_7^NODE_SLOW_LOOP_8  ,
	NODE_SLOW_LOOP_8^NODE_SLOW_LOOP_9  ,
	NODE_SLOW_LOOP_9^NODE_SLOW_LOOP_10 ,
	NODE_SLOW_LOOP_10^NODE_SLOW_LOOP_11,
	NODE_SLOW_LOOP_11^NODE_SLOW_LOOP_12,
	NODE_SLOW_LOOP_12^NODE_SLOW_LOOP_13,
	NODE_SLOW_LOOP_13^NODE_SLOW_LOOP_14,
	NODE_SLOW_LOOP_14^NODE_SLOW_LOOP_15,
	NODE_SLOW_LOOP_15^NODE_SLOW_LOOP_16,
	NODE_SLOW_LOOP_16^NODE_SLOW_LOOP_17,
	NODE_SLOW_LOOP_17^NODE_SLOW_LOOP_18,
	NODE_SLOW_LOOP_18^NODE_SLOW_LOOP_19,
	NODE_SLOW_LOOP_19^NODE_SLOW_LOOP_20,
	NODE_SLOW_LOOP_20^NODE_SLOW_LOOP_21,
	NODE_SLOW_LOOP_21^NODE_SLOW_LOOP_22,
	NODE_SLOW_LOOP_22^NODE_SLOW_LOOP_23,
	NODE_SLOW_LOOP_23^NODE_SLOW_LOOP_24,
	NODE_SLOW_LOOP_24^NODE_SLOW_LOOP_25,
	NODE_SLOW_LOOP_25^NODE_SLOW_LOOP_26,
	NODE_SLOW_LOOP_26^NODE_SLOW_LOOP_27,
	NODE_SLOW_LOOP_27^NODE_SLOW_LOOP_28,
	NODE_SLOW_LOOP_28^NODE_SLOW_LOOP_29,
	NODE_SLOW_LOOP_29^NODE_SLOW_LOOP_30,
	NODE_SLOW_LOOP_30^NODE_SLOW_LOOP_31,
	NODE_SLOW_LOOP_31^NODE_SLOW_LOOP_32,
	NODE_SLOW_LOOP_32^NODE_SLOW_LOOP_33,
	NODE_SLOW_LOOP_33^NODE_SLOW_LOOP_34,
	NODE_SLOW_LOOP_34^NODE_SLOW_LOOP_35,
	NODE_SLOW_LOOP_35^NODE_SLOW_LOOP_36,
	NODE_SLOW_LOOP_36^NODE_SLOW_LOOP_37,
	NODE_SLOW_LOOP_37^NODE_SLOW_LOOP_38,
	NODE_SLOW_LOOP_38^NODE_SLOW_LOOP_39,
	NODE_SLOW_LOOP_39^NODE_SLOW_LOOP_40,
	NODE_SLOW_LOOP_40^NODE_SLOW_LOOP_41,
	NODE_SLOW_LOOP_41^NODE_SLOW_LOOP_42,
	NODE_SLOW_LOOP_42^NODE_SLOW_LOOP_43,
	NODE_SLOW_LOOP_43^NODE_SLOW_LOOP_44,
	NODE_SLOW_LOOP_44^NODE_SLOW_LOOP_45,
	NODE_SLOW_LOOP_45^NODE_SLOW_LOOP_46,
	NODE_SLOW_LOOP_46^NODE_SLOW_LOOP_47,
	NODE_SLOW_LOOP_47^NODE_SLOW_LOOP_48,
	NODE_SLOW_LOOP_48^NODE_SLOW_LOOP_49,
	NODE_SLOW_LOOP_49^NODE_SLOW_LOOP_50
};
/*!
 * @brief  Initializes a functional safety flow by setting the current node and resetting the node counter.
 *
 * This function sets the global flow variable to the specified node identifier and resets the node counter to zero.
 * It is typically used at the beginning of a safety flow to establish the starting point and prepare for node tracking.
 *
 * @param[out] G        Pointer to the global flow variable to be initialized with the starting node.
 * @param[in]  node     The identifier of the starting node in the safety flow.
 * @param[out] nodeCnt  Pointer to the node counter variable to be reset to zero.
 *
 * @return None.
 */

void FsFlowInit(uint32_t *G, uint32_t node, uint32_t *nodeCnt)
{
	*G = node;
	*nodeCnt = 0;
}

/*!
 * @brief  Updates the functional safety main flow by validating the current node.
 *
 * This function performs a node integrity check by XORing the provided node with a difference value
 * and comparing the result against an expected node value from a predefined table. If the result matches,
 * the node counter is incremented. Otherwise, a flow fault counter is incremented. If the node counter
 * exceeds the maximum allowed nodes, a fault is also recorded.
 *
 * @param[in,out] G     Pointer to the global flow variable to be updated with the XOR result.
 * @param[in]     node  The current node identifier to validate in the safety flow.
 *
 * @return None.
 */
void FsFlowMainUpdate(uint32_t *G, uint32_t node)
{
	if(ui32MainNodeCnt < MAX_NODES)
	{
		/* XOR actual node from table with difference */
		*G = node ^ ui32MainNodesD[ui32MainNodeCnt];
		if (*G != ui32MainNodes[ui32MainNodeCnt])
		{
			/* Fault */
			ui32MainFlowFault++;
		}
		else
		{
			/* No fault */
			ui32MainNodeCnt++;
		}
	}
	else
	{
		/* Fault */
		ui32MainFlowFault++;
	}
}

/*!
 * @brief  Updates the functional safety fast loop flow by validating the current node.
 *
 * This function performs a node integrity check by XORing the provided node with a difference value
 * and comparing the result against an expected node value from a predefined table. If the result matches,
 * the node counter is incremented. Otherwise, a flow fault counter is incremented. If the node counter
 * exceeds the maximum allowed nodes, a fault is also recorded.
 *
 * @param[in,out] G     Pointer to the global flow variable to be updated with the XOR result.
 * @param[in]     node  The current node identifier to validate in the safety flow.
 *
 * @return None.
 */
void FsFlowFastLoopUpdate(uint32_t *G, uint32_t node)
{
	if(ui32FastLoopNodeCnt < MAX_NODES)
	{
		/* XOR actual node from table with difference */
		*G = node ^ ui32FastLoopNodesD[ui32FastLoopNodeCnt];
		if (*G != ui32FastLoopNodes[ui32FastLoopNodeCnt])
		{
			/* Fault */
			ui32FastLoopFlowFault++;
		}
		else
		{
			/* No fault */
			ui32FastLoopNodeCnt++;
		}
	}
	else
	{
		/* Fault */
		ui32FastLoopFlowFault++;
	}
}

/*!
 * @brief  Updates the functional safety slow loop flow by validating the current node.
 *
 * This function performs a node integrity check by XORing the provided node with a difference value
 * and comparing the result against an expected node value from a predefined table. If the result matches,
 * the node counter is incremented. Otherwise, a flow fault counter is incremented. If the node counter
 * exceeds the maximum allowed nodes, a fault is also recorded.
 *
 * @param[in,out] G     Pointer to the global flow variable to be updated with the XOR result.
 * @param[in]     node  The current node identifier to validate in the safety flow.
 *
 * @return None.
 */
void FsFlowSlowLoopUpdate(uint32_t *G, uint32_t node)
{
	if(ui32SlowLoopNodeCnt < MAX_NODES)
	{
		/* XOR actual node from table with difference */
		*G = node ^ ui32SlowLoopNodesD[ui32SlowLoopNodeCnt];
		if (*G != ui32SlowLoopNodes[ui32SlowLoopNodeCnt])
		{
			/* Fault */
			ui32SlowLoopFlowFault++;
		}
		else
		{
			/* No fault */
			ui32SlowLoopNodeCnt++;
		}
	}
	else
	{
		/* Fault */
		ui32SlowLoopFlowFault++;
	}
}

























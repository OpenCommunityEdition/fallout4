#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "Actor.h"
#include "BSTArray_inst.h"
#include <stdint.h>
#include <stdlib.h>
#include "BSUntypedPointerHandle_21_5.h"
#include "BSExtraData.h"
#include <new>
#include <intrin.h>
#include <cstdint>
#include <string.h>
#include <stddef.h>
#include "MemoryManager.h"

// @f4 0x140b03990
// BGSInventoryItem::GetInventoryValue   bgsinventoryitem.h:234
namespace f4m_140b039a0 {
// BGSInventoryItem_GetInventoryValue: receives the forwarded first argument and the zero-extended second.
int BGSInventoryItem_GetInventoryValue(int a, unsigned int b);

// BGSInventoryItem_GetInventoryValue_2: forwards its first argument unchanged, truncates its second
// argument to an unsigned short, and tails into BGSInventoryItem_GetInventoryValue.
int BGSInventoryItem_GetInventoryValue_2(int a, int b) {
    return BGSInventoryItem_GetInventoryValue(a, (unsigned short)b);
}
}   // namespace f4m_140b039a0

// @f4 0x140b03a90
// BSTScatterTableDefaultHashPolicy<InventoryInterface::Handle const >::Hash   bstscattertable.h:1634
namespace f4m_140b03aa0 {
void BSCRC32_GenerateCRC(int* apOut, int aiA, int aiB);

int BSTScatterTableDefaultHashPolicy_Hash(void* apThis, int* apValue)
{
	int iResult;
	BSCRC32_GenerateCRC(&iResult, *apValue, 0);
	return iResult;
}
}   // namespace f4m_140b03aa0

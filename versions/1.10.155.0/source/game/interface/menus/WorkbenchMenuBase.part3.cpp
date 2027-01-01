#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <intrin.h>
#include <type_traits>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <new>
#include <cstring>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140bedcc0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::Swap   bstarray.inl:1300
namespace f4m_140bedcd0 {
struct Record16 {
    uint8_t unknown000[0x10];
};

struct RecordArray {
    Record16* elements;
};

void BSTArrayInternal_SwapElements(Record16* first, Record16* second, Record16* result, uint64_t size);

void BSTArray_Swap(RecordArray* object, uint32_t firstIndex, uint32_t secondIndex)
{
    Record16 result;
    BSTArrayInternal_SwapElements(object->elements + firstIndex, object->elements + secondIndex, &result, sizeof(Record16));
}
}   // namespace f4m_140bedcd0

// @f4 0x140bedd00
// BSTArrayInternal::SwapItems<BGSInventoryItem,16>::Swap   bstarray.inl:1231
namespace f4m_140bedd10 {
void BSTArrayInternal_SwapElements(void* apA, void* apB, void* apBuffer, unsigned int auiSize);

void BSTArrayInternal_SwapItems_Swap(void* apA, void* apB)
{
	char acBuffer[16];
	BSTArrayInternal_SwapElements(apA, apB, acBuffer, 16);
}
}   // namespace f4m_140bedd10

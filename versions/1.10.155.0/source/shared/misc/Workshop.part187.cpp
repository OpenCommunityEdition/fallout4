#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include "BSFixedString.h"
#include "NiExtraData.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include <stdlib.h>
#include "havok_base.h"
#include "TESObjectREFR.h"
#include "BSTSmartPointer_BSConnectPoint_Parent_BSTSmartPointerIntrusiveRefCount.h"
#include "TESForm.h"
#include <type_traits>
#include "MemoryManager.h"
#include <vector>

// @f4 0x140251020
// hkArrayBase<hkAabb>::_pushBack   hkarray.inl:274
namespace f4m_140251030 {
// 32-byte vector pair (two 16-byte SIMD values).
struct VectorPair
{
    __m128 first;
    __m128 second;  // 0x10
};

struct Heap;

// Growable array whose capacity word keeps two flag bits at the top.
struct VectorPairArray
{
    VectorPair* data;
    int size;            // 0x08
    uint32_t capacity;   // 0x0c

    void hkArrayBase_pushBack(Heap* heap, const VectorPair& value);
};

void hkArrayUtil_reserveMore(Heap* heap, VectorPairArray* array, uint32_t itemSize);

// Appends a copy of the value, growing the array first when it is full.
void VectorPairArray::hkArrayBase_pushBack(Heap* heap, const VectorPair& value)
{
    if (size == (capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(heap, this, sizeof(VectorPair));
    new (&data[size]) VectorPair(value);
    ++size;
}
}   // namespace f4m_140251030

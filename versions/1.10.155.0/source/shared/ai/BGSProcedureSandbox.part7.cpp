#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include <float.h>
#include "BSScrapArray.h"
#include <cstdint>
#include <string.h>
#include "BSSpinLock.h"

// @f4 0x1406fd3c0
// BSTArray<BSTTuple<unsigned int,float>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1406fd3d0 {
struct BSTTupleUintFloat;  // BSTTuple<uint,float>

// BSTArray<BSTTuple<uint,float>, BSTArrayHeapAllocator>
struct BSTTupleUintFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleUintFloatArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSTTuple<uint,float>) */);
}
}   // namespace f4m_1406fd3d0

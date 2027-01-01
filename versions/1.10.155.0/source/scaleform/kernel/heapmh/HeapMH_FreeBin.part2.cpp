#include "f4_common.h"
#include <windows.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <errno.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <cstring>

// @f4 0x14241cce0
// Scaleform::HeapMH::ListBinMH::GetAlignedPtr   heapmh_freebin.cpp:80
namespace f4m_14241ccf0 {
// src: reasoned - rounds up using the supplied alignment mask.
unsigned __int64 RoundUpByMask(unsigned __int64 value, unsigned __int64 mask)
{
    return (value + mask) & ~mask;
}
}   // namespace f4m_14241ccf0

// @f4 0x14241cd10
// Scaleform::HeapMH::BinNodeMH::GetPrevBlocks   heapmh_freebin.h:55
namespace f4m_14241cd20 {
struct Source
{
    uint32_t unknown000;
    uint8_t unknown004[4];
    uint32_t unknown008;
    uint8_t unknown00c[4];
};

uint64_t HeapMH_BinNodeMH_GetPrevBlocks(Source* source)
{
    uint64_t high = source[-1].unknown008 & 0xf;
    uint64_t low = source[-1].unknown000 & 0xf;
    return (high << 4) | low;
}
}   // namespace f4m_14241cd20

// @f4 0x14241cd30
// Scaleform::HeapMH::BinNodeMH::GetPrevBytes   heapmh_freebin.h:61
namespace f4m_14241cd40 {
uint64_t HeapMH_BinNodeMH_GetPrevBytes(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 - 0x8);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 - 0x10);
    return (((static_cast<uint64_t>((value1 & 15)) << 4) | static_cast<uint64_t>((value2 & 15))) << 4);
}
}   // namespace f4m_14241cd40

// @f4 0x14241d320
// Scaleform::HeapMH::BinNodeMH::SetBlocks   heapmh_freebin.h:66
namespace f4m_14241d330 {
// src: PC_PDB_2019 0x14241d330 void Scaleform::HeapMH::BinNodeMH::SetBlocks(unsigned __int64 blocks)
// (Scaleform/Kernel/HeapMH/HeapMH_FreeBin.cpp). Layout from the PDB.

namespace Scaleform {
namespace HeapMH {

class PageMH;

// src: PC_PDB_2019 Scaleform::HeapMH::BinNodeMH (24 bytes). The low 4 bits of Prev and Next hold the block count;
// the game loads Prev and then updates it in memory, which a volatile Prev reproduces.
struct BinNodeMH
{
    void SetBlocks(unsigned __int64 blocks);

    volatile unsigned __int64 Prev;
    unsigned __int64 Next;
    PageMH* Page;
};

void BinNodeMH::SetBlocks(unsigned __int64 blocks)
{
    uint8_t* self = (uint8_t*)this;
    Prev ^= (Prev ^ blocks) & 0xf;
    *(unsigned __int64*)((self + ((0xfffffffffffffffull & blocks) + (0xfffffffffffffffull & blocks)) * 8) - 0x10) = Prev;
    unsigned __int64 next = Next;
    Next = (next & 0xfffffffffffffff0ull) | (blocks >> 4);
    *(unsigned __int64*)((self + ((0xfffffffffffffffull & blocks) + (0xfffffffffffffffull & blocks)) * 8) - 0x8) = (next & 0xfffffffffffffff0ull) | (blocks >> 4);
}

} // namespace HeapMH
} // namespace Scaleform
}   // namespace f4m_14241d330

// @f4 0x14241d360
// Scaleform::HeapMH::BinNodeMH::SetNext   heapmh_freebin.h:96
namespace f4m_14241d370 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
};



void HeapMH_BinNodeMH_SetNext(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u8 = apThis->u8 & 0xf;
	apThis->u8 = apThis->u8 | auiArg1;
}
}   // namespace f4m_14241d370

// @f4 0x14241d370
// Scaleform::HeapMH::BinNodeMH::SetPrev   heapmh_freebin.h:95
namespace f4m_14241d380 {
// Keep the low four bits of the word and merge in the supplied bits.
void HeapMH_BinNodeMH_SetPrev(uint64_t* word, uint64_t bits)
{
    *word = (*word & 0xF) | bits;
}
}   // namespace f4m_14241d380

// @f4 0x14241d380
// Scaleform::HeapMH::ListBinMH::findAligned   heapmh_freebin.cpp:95
namespace f4m_14241d390 {
// src: PC_PDB_2019 0x14241d390
namespace Scaleform { namespace HeapMH {

struct BinNodeMH
{
    unsigned __int64 GetBlocks() const { return (Prev & 0xF) | ((Next & 0xF) << 4); }
    unsigned __int64 GetBytes() const { return GetBlocks() << 4; }
    BinNodeMH* GetNext() const { return (BinNodeMH*)(Next & ~(unsigned __int64)0xF); }
    unsigned __int64 Prev;
    unsigned __int64 Next;
    unsigned __int64 Unused;
};

struct ListBinMH
{
private:
    BinNodeMH* findAligned(BinNodeMH* root, unsigned __int64 blocks, unsigned __int64 alignMask);
    char data[0x208];
};

BinNodeMH* ListBinMH::findAligned(BinNodeMH* root, unsigned __int64 blocks, unsigned __int64 alignMask)
{
    BinNodeMH* node = root;
    if (node)
    {
        do
        {
            unsigned char* end = (unsigned char*)node + node->GetBytes();
            unsigned char* aligned = (unsigned char*)(((unsigned __int64)node + alignMask) & ~alignMask);
            if (aligned + (blocks << 4) <= end)
                return node;
            node = node->GetNext();
        } while (node != root);
    }
    return 0;
}

} }
}   // namespace f4m_14241d390

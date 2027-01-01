// @f4 0x1419409f0
// hkArrayBase<hkResource::Export>::removeAt   hkarray.inl:202
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc
#include "hkPlanarPrelude.h"

namespace hkResource
{
struct Export
{
    unsigned __int64 m_a;
    unsigned __int64 m_b;
};
}

// src: PC_PDB_2019 0x141940a00
template void hkArrayBase<hkResource::Export>::removeAt(int);

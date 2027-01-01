// @f4 0x141a94da0
// hkArrayBase<hkServerDebugDisplayHandler::UnbuiltGeometryInfo>::removeAtAndCopy   hkarray.inl:225
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc
#include "hkPlanarPrelude.h"

namespace hkServerDebugDisplayHandler
{
struct UnbuiltGeometryInfo
{
    unsigned __int64 m_a;
    unsigned __int64 m_b;
    unsigned __int64 m_c;
};
}

// src: PC_PDB_2019 0x141a94db0
template void hkArrayBase<hkServerDebugDisplayHandler::UnbuiltGeometryInfo>::removeAtAndCopy(int, int);

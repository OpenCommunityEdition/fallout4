// @f4 0x141f5a870
// hkArrayBase<hkRefPtr<hkMeshTexture> >::_append   hkarray.inl:406
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc
#include "hkPlanarPrelude.h"

struct hkMeshTexture : hkReferencedObject
{
};

// src: PC_PDB_2019 0x141f5a880
template void hkArrayBase<hkRefPtr<hkMeshTexture> >::_append(hkMemoryAllocator &, hkRefPtr<hkMeshTexture> const *, int);

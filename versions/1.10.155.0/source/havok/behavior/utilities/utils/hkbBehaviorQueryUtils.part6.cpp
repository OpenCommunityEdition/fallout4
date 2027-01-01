// @f4 0x141a81e30
// hkArrayBase<hkbAssetBundleStringData>::removeAt   hkarray.inl:202
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc
#include "hkPlanarPrelude.h"

struct hkbAssetBundleStringData
{
	hkStringPtr m_name;
	hkArray<hkStringPtr,hkContainerHeapAllocator> m_strings;
};

// src: PC_PDB_2019 0x141a81e40
template void hkArrayBase<hkbAssetBundleStringData>::removeAt(int);

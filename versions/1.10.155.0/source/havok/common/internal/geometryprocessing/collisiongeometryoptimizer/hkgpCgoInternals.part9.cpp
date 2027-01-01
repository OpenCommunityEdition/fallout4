// @f4 0x1419f7110
// hkArray<hkAabb,hkContainerHeapAllocator>::setSize   hkarray.h:349
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc
#define setSize hkArray_setSize
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x1419f7120
template void hkArray<hkAabb, hkContainerHeapAllocator>::setSize(int, hkAabb const &);

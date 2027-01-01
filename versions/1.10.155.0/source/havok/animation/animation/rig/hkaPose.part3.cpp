// @f4 0x1418be2c0
// hkArray<float,hkContainerHeapAllocator>::setSize   hkarray.h:349
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc
#define setSize hkArray_setSize
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x1418be2d0
template void hkArray<float, hkContainerHeapAllocator>::setSize(int, float const &);

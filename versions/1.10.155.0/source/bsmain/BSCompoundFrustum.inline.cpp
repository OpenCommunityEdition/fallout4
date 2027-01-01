// The inline functions and templates of headers that the original's compiler wrote out for BSCompoundFrustum.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSOcclusionPlane;
class __declspec(dllexport) BSOcclusionBox;
class __declspec(dllexport) BSCompoundFrustum;

#include "bscore/bstarray.h"
#include "bsmain/bscompoundfrustum.h"
#include "bsmain/bsocclusionbox.h"
#include "bsmain/bsocclusionplane.h"
#include "gamebryo/corelibs/nimain/nifrustumplanes.h"

template BSTArray<BSCompoundFrustum::FunctionOp, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NiFrustumPlanes, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSCompoundFrustum::FunctionOp, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<NiFrustumPlanes, BSTArrayHeapAllocator>::~BSTArray();
template BSCompoundFrustum::FunctionOp & BSTArray<BSCompoundFrustum::FunctionOp, BSTArrayHeapAllocator>::operator[](unsigned int);
template NiFrustumPlanes & BSTArray<NiFrustumPlanes, BSTArrayHeapAllocator>::operator[](unsigned int);
template void BSTArray<BSCompoundFrustum::FunctionOp, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiFrustumPlanes, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSCompoundFrustum::FunctionOp, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<NiFrustumPlanes, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSCompoundFrustum::FunctionOp, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiFrustumPlanes, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<BSCompoundFrustum::FunctionOp, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<NiFrustumPlanes, BSTArrayHeapAllocator>::SetSize(unsigned int);

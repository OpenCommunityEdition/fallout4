// The inline functions and templates of headers that the original's compiler wrote out for BSGeometryListCullingProcess.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibound.h"

template unsigned int BSTArray<NiAVObject *, BSTArrayHeapAllocator>::Add<BSGeometry *>(BSGeometry *);
template void BSTArray<NiBound const *, BSTArrayHeapAllocator>::ConstructItems<NiBound const *const &>(unsigned int, unsigned int, NiBound const *const &);
template void BSTArray<NiAVObject *, BSTArrayHeapAllocator>::ConstructItems<BSGeometry *>(unsigned int, unsigned int, BSGeometry *);
template NiAVObject *const & BSTArray<NiAVObject *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template NiBound const *const & BSTArray<NiBound const *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bool const & BSTArray<bool, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template unsigned int BSTArray<NiAVObject *, BSTArrayHeapAllocator>::Add(NiAVObject *&&);
template unsigned int BSTArray<NiBound const *, BSTArrayHeapAllocator>::Add(NiBound const *const &);
template unsigned int BSTArray<bool, BSTArrayHeapAllocator>::Add(bool const &);
template unsigned int BSTArray<NiBound const *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<bool, BSTArrayHeapAllocator>::AddUninitialized();

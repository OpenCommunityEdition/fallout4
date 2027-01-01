// The inline functions and templates of headers that the original's compiler wrote out for bhkExtraData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#endif

#ifdef BETAVERSION
template unsigned int BSTArray<NiPointer<NiTimeController>, BSTArrayHeapAllocator>::Add<NiTimeController *>(NiTimeController *);
template void BSTArray<NiPointer<NiTimeController>, BSTArrayHeapAllocator>::ConstructItems<NiTimeController *>(unsigned int, unsigned int, NiTimeController *);
template BSTArray<NiPointer<NiTimeController>, BSTArrayHeapAllocator>::BSTArray<NiPointer<NiTimeController>, BSTArrayHeapAllocator>();
template BSTArray<NiPointer<NiTimeController>, BSTArrayHeapAllocator>::~BSTArray<NiPointer<NiTimeController>, BSTArrayHeapAllocator>();
template unsigned int BSTArray<NiPointer<NiTimeController>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<NiPointer<NiTimeController>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<NiTimeController>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<NiTimeController>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template NiPointer<NiTimeController> const & BSTArray<NiPointer<NiTimeController>, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template void BSTArray<NiPointer<NiTimeController>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<NiPointer<NiTimeController>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTArray<NiPointer<NiTimeController>, BSTArrayHeapAllocator>::SetSize(unsigned int);
#endif

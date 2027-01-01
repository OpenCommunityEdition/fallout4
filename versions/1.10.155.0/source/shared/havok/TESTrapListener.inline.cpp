// The inline functions and templates of headers that the original's compiler wrote out for TESTrapListener.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSPrecisionTimeStamp;
class __declspec(dllexport) BSPrecisionTimer;
class __declspec(dllexport) BGSDestructibleObjectForm;
class __declspec(dllexport) TESRace;

#include "bscore/bsprecisiontimer.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsmallarray.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "shared/formcomponents/bgsdestructibleobjectform.h"
#include "shared/tesforms/character/tesrace.h"

template unsigned int AddUnique<hknpBodyId, BSTSmallArrayHeapAllocator<4>>(BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>> &, hknpBodyId const &);
template void BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>>::ConstructItems<hknpBodyId const &>(unsigned int, unsigned int, hknpBodyId const &);
template unsigned int Find<hknpBodyId, ArrayEqualFunctor<hknpBodyId, hknpBodyId>, BSTSmallArrayHeapAllocator<4>, hknpBodyId>(BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>> const &, hknpBodyId const &, unsigned int, ArrayEqualFunctor<hknpBodyId, hknpBodyId> const &);
template unsigned int Find<hknpBodyId, BSTSmallArrayHeapAllocator<4>, hknpBodyId>(BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>> const &, hknpBodyId const &);
template BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>>::BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>>(BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>> const &);
template BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>>::BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>>();
template BSTSmallArray<hknpBodyId, 1>::BSTSmallArray(BSTSmallArray<hknpBodyId, 1> const &);
template BSTSmallArray<hknpBodyId, 1>::BSTSmallArray();
template BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>>::~BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>>();
template hknpBodyId const & BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>>::operator[](unsigned int) const;
template unsigned int BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>>::Add(hknpBodyId const &);
template unsigned int BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>>::AddUninitialized();
template void BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>>::Clear(bool);
template void BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>>::InitialReserve(unsigned int);
template void BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>>::RemoveFast(unsigned int, unsigned int);
template BSTArrayConstIterator<hknpBodyId> BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>>::begin() const;
template BSTArrayConstIterator<hknpBodyId> BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4>>::end() const;

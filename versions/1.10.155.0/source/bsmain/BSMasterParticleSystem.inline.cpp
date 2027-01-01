// The inline functions and templates of headers that the original's compiler wrote out for BSMasterParticleSystem.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiParticleSystem;
class __declspec(dllexport) BSMasterParticleSystem;
class __declspec(dllexport) BSValueNode;
class __declspec(dllexport) BSPSysMultiTargetEmitterCtlr;

#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bsmain/bsmasterparticlesystem.h"
#include "bsmain/bsmasterparticlesystem.local.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspsysmultitargetemitterctlr.h"
#include "bsmain/bsvaluenode.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niparticles.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/niparticle/niparticlesystem.h"
#include "gamebryo/gamebryoenums.h"

template void ArrayQuickSortRecursive<NiPointer<NiAVObject>, SortFunctor, BSTArrayHeapAllocator>(BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> &, SortFunctor const &, unsigned int, unsigned int);
template void QuickSort<NiPointer<NiAVObject>, SortFunctor, BSTArrayHeapAllocator>(BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> &, SortFunctor const &);
template BSVisit::BSVisitControl BSVisit::TraverseScenegraphAVObjects<FindNiParticlesFunctor>(NiAVObject *, FindNiParticlesFunctor &);
template NiParticles *&& std::move<NiParticles *&>(NiParticles *&);
template BSTArray<NiParticles *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<NiParticles *>::BSTArrayConstIterator(NiParticles *const *);
template BSTArrayConstIterator<NiPointer<NiAVObject>>::BSTArrayConstIterator(BSTArrayConstIterator<NiPointer<NiAVObject>> const &);
template BSTArrayIterator<NiPointer<NiAVObject>>::BSTArrayIterator(BSTArrayIterator<NiPointer<NiAVObject>> const &);
template BSTArray<NiParticles *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<NiParticles *>::~BSTArrayConstIterator();
template BSTArrayIterator<NiPointer<NiAVObject>> const & BSTArrayIterator<NiPointer<NiAVObject>>::operator=(BSTArrayIterator<NiPointer<NiAVObject>> const &);
template bool BSTArrayConstIterator<NiParticles *>::operator!=(BSTArrayConstIterator<NiParticles *> const &) const;
template NiParticles *const & BSTArrayConstIterator<NiParticles *>::operator*() const;
template BSTArrayConstIterator<NiParticles *> & BSTArrayConstIterator<NiParticles *>::operator++();
template unsigned int BSTArray<NiParticles *, BSTArrayHeapAllocator>::Add(NiParticles *&&);
template unsigned int BSTArray<NiParticles *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<NiParticles *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiParticles *, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<NiParticles *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<NiPointer<NiAVObject>>);
template void BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<NiPointer<NiAVObject>> BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<NiPointer<NiAVObject>>);
template BSTArrayIterator<NiPointer<NiAVObject>> BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<NiPointer<NiAVObject>>);
template void BSTArray<NiParticles *, BSTArrayHeapAllocator>::SetAt(unsigned int, NiParticles *const &);
template bool BSTArray<NiParticles *, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<NiPointer<NiAVObject>, 8>::Swap(NiPointer<NiAVObject> *, NiPointer<NiAVObject> *);
template BSTArrayConstIterator<NiParticles *> BSTArray<NiParticles *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<NiParticles *> BSTArray<NiParticles *, BSTArrayHeapAllocator>::end() const;

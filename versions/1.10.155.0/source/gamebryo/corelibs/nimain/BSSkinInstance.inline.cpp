// The inline functions and templates of headers that the original's compiler wrote out for BSSkinInstance.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSFlattenedBoneRef;
namespace BSSkin { class __declspec(dllexport) Instance; }
namespace BSSkin { class __declspec(dllexport) BoneData; }
#ifdef BETAVERSION
class __declspec(dllexport) NiSkinData;
class __declspec(dllexport) NiSkinPartition;
class __declspec(dllexport) BSTriShape;
#endif

#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/bsflattenedbonetree.h"
#include "gamebryo/corelibs/nimain/bsskininstance.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/niskindata.h"
#include "gamebryo/corelibs/nimain/niskinpartition.h"
#endif

template BSTArray<NiAVObject const *, BSTArrayHeapAllocator>::BSTArray<NiAVObject const *, BSTArrayHeapAllocator>();
template BSTArray<NiTransform const *, BSTArrayHeapAllocator>::BSTArray<NiTransform const *, BSTArrayHeapAllocator>();
template BSTArray<BSSkin::BoundTransform, BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray(unsigned int, unsigned int);
template BSTArray<BSSkin::BoundTransform, BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray<BSSkin::BoundTransform, BSTAlignedHeapArrayAllocator<16>::Allocator>();
template BSTArrayConstIterator<BSSkin::BoundTransform>::BSTArrayConstIterator(BSSkin::BoundTransform const *);
template BSTArrayIterator<NiAVObject const *>::BSTArrayIterator(NiAVObject const **);
template BSTArrayIterator<NiTransform const *>::BSTArrayIterator(NiTransform const **);
template BSTArrayIterator<BSSkin::BoundTransform>::BSTArrayIterator(BSSkin::BoundTransform *);
template NiPointer<BSSkin::BoneData>::NiPointer<BSSkin::BoneData>();
template BSTArray<NiAVObject const *, BSTArrayHeapAllocator>::~BSTArray<NiAVObject const *, BSTArrayHeapAllocator>();
template BSTArray<NiTransform const *, BSTArrayHeapAllocator>::~BSTArray<NiTransform const *, BSTArrayHeapAllocator>();
template BSTArray<BSSkin::BoundTransform, BSTAlignedHeapArrayAllocator<16>::Allocator>::~BSTArray<BSSkin::BoundTransform, BSTAlignedHeapArrayAllocator<16>::Allocator>();
template BSTArrayConstIterator<BSSkin::BoundTransform>::~BSTArrayConstIterator<BSSkin::BoundTransform>();
template BSTArrayIterator<NiAVObject const *>::~BSTArrayIterator<NiAVObject const *>();
template BSTArrayIterator<NiTransform const *>::~BSTArrayIterator<NiTransform const *>();
template BSTArrayIterator<BSSkin::BoundTransform>::~BSTArrayIterator<BSSkin::BoundTransform>();
template NiPointer<BSSkin::BoneData>::~NiPointer<BSSkin::BoneData>();
template NiPointer<BSSkin::BoneData> & NiPointer<BSSkin::BoneData>::operator=(NiPointer<BSSkin::BoneData> const &);
template NiPointer<BSSkin::BoneData> & NiPointer<BSSkin::BoneData>::operator=(BSSkin::BoneData *);
template bool BSTArrayConstIterator<BSSkin::BoundTransform>::operator!=(BSTArrayConstIterator<BSSkin::BoundTransform> const &) const;
template BSSkin::BoundTransform * BSTArrayIterator<BSSkin::BoundTransform>::operator->() const;
template BSSkin::BoneData * NiPointer<BSSkin::BoneData>::operator->() const;
template NiAVObject const *& BSTArrayIterator<NiAVObject const *>::operator*() const;
template NiTransform const *& BSTArrayIterator<NiTransform const *>::operator*() const;
template BSSkin::BoundTransform & BSTArrayIterator<BSSkin::BoundTransform>::operator*() const;
template BSTArrayIterator<NiAVObject const *> & BSTArrayIterator<NiAVObject const *>::operator++();
template BSTArrayIterator<NiTransform const *> & BSTArrayIterator<NiTransform const *>::operator++();
template BSTArrayIterator<BSSkin::BoundTransform> & BSTArrayIterator<BSSkin::BoundTransform>::operator++();
template BSSkin::BoneData * NiPointer<BSSkin::BoneData>::Acquire(BSSkin::BoneData *);
template bool BSTAlignedHeapArrayAllocator<16>::Allocator::Allocate(unsigned int, unsigned int);
template void BSTArray<NiAVObject const *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiTransform const *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSSkin::BoundTransform, BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear(bool);
template void BSTArray<NiAVObject const *, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<NiTransform const *, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSSkin::BoundTransform, BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<NiAVObject const *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiTransform const *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSSkin::BoundTransform, BSTAlignedHeapArrayAllocator<16>::Allocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<BSSkin::BoundTransform, BSTAlignedHeapArrayAllocator<16>::Allocator>::InitialReserve(unsigned int);
template bool BSTArray<BSSkin::BoundTransform, BSTAlignedHeapArrayAllocator<16>::Allocator>::InitialSetup(unsigned int, unsigned int);
template bool BSTAlignedHeapArrayAllocator<16>::Allocator::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template void NiPointer<BSSkin::BoneData>::Release(BSSkin::BoneData *);
template bool BSTArray<NiAVObject const *, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<NiTransform const *, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSSkin::BoundTransform, BSTAlignedHeapArrayAllocator<16>::Allocator>::SetSize(unsigned int);
template BSTArrayIterator<NiAVObject const *> BSTArray<NiAVObject const *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<NiTransform const *> BSTArray<NiTransform const *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSSkin::BoundTransform> BSTArray<BSSkin::BoundTransform, BSTAlignedHeapArrayAllocator<16>::Allocator>::begin();
template BSTArrayIterator<NiAVObject const *> BSTArray<NiAVObject const *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<NiTransform const *> BSTArray<NiTransform const *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSSkin::BoundTransform> BSTArray<BSSkin::BoundTransform, BSTAlignedHeapArrayAllocator<16>::Allocator>::end();

#ifdef BETAVERSION
template BSSkin::BoundTransform & BSTArray<BSSkin::BoundTransform, BSTAlignedHeapArrayAllocator<16>::Allocator>::operator[](unsigned int);
#endif

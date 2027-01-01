// The inline functions and templates of headers that the original's compiler wrote out for BSDismember.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSGeometry;
class __declspec(dllexport) NiMatrix3;
class __declspec(dllexport) BSTAlignedHeapArrayAllocatorBase;
namespace BSDismember { class __declspec(dllexport) BSShaderDismembermentExtraData; }

#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bsttuple.h"
#include "bsmain/bssubindextrishape.h"
#include "bsshader/bsshaderdismembermentdata.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/havok/havokstream.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"

template unsigned int BSTArray<NiPointer<BSSubIndexTriShape>, BSTArrayHeapAllocator>::Add<BSSubIndexTriShape *>(BSSubIndexTriShape *);
template unsigned int BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaHeapAlloc, 16>::Add<NiAVObject *>(NiAVObject *);
template void BSTArray<NiNode *, BSScrapArrayAllocator>::ConstructItems<NiNode *const &>(unsigned int, unsigned int, NiNode *const &);
template void BSTArray<NiPointer<BSSubIndexTriShape>, BSTArrayHeapAllocator>::ConstructItems<BSSubIndexTriShape *>(unsigned int, unsigned int, BSSubIndexTriShape *);
template void BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::CopyTo<BSTObjectArenaHeapAlloc, 16>(BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16> &) const;
template BSScrapArray<NiNode *>::BSScrapArray<NiNode *>();
template BSTArray<NiNode *, BSScrapArrayAllocator>::BSTArray<NiNode *, BSScrapArrayAllocator>();
template BSTArray<NiPointer<BSSubIndexTriShape>, BSTArrayHeapAllocator>::BSTArray<NiPointer<BSSubIndexTriShape>, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<NiNode *>::BSTArrayConstIterator(NiNode *const *);
template BSTArrayConstIterator<NiPointer<BSSubIndexTriShape>>::BSTArrayConstIterator(NiPointer<BSSubIndexTriShape> const *);
template BSTArrayIterator<NiNode *>::BSTArrayIterator(NiNode **);
template BSTArrayIterator<NiPointer<BSSubIndexTriShape>>::BSTArrayIterator(NiPointer<BSSubIndexTriShape> *);
template BSTAtomicValue<unsigned __int64>::BSTAtomicValue(unsigned __int64);
template BSTObjectArena<BSTTuple<NiPointer<NiAVObject>, bool>, BSTObjectArenaHeapAlloc, 16>::BSTObjectArena<BSTTuple<NiPointer<NiAVObject>, bool>, BSTObjectArenaHeapAlloc, 16>();
template BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>();
template BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaHeapAlloc, 16>::BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaHeapAlloc, 16>();
template NiPointer<BSSubIndexTriShape>::NiPointer(NiPointer<BSSubIndexTriShape> const &);
template NiPointer<BSSubIndexTriShape>::NiPointer<BSSubIndexTriShape>();
template BSTAlignedHeapArrayAllocator<16>::Allocator::Allocator();
template BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor::AllocatorFunctor(BSTAlignedHeapArrayAllocatorBase *);
template BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::Iterator::Iterator(HavokBodySaveLoad *, BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::Page *);
template BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::Iterator::Iterator(BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::Iterator const &);
template BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(HavokBodySaveLoad *, BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<BSTTuple<NiPointer<NiAVObject>, bool>, BSTObjectArenaHeapAlloc, 16>::Page::Page(BSTObjectArena<BSTTuple<NiPointer<NiAVObject>, bool>, BSTObjectArenaHeapAlloc, 16>::Page **&);
template BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::Page::Page(BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::Page **&);
template BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaHeapAlloc, 16>::Page::Page(BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaHeapAlloc, 16>::Page **&);
template BSTObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, 32>::Page::Page(BSTObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, 32>::Page **&);
template BSTArray<NiNode *, BSScrapArrayAllocator>::~BSTArray<NiNode *, BSScrapArrayAllocator>();
template BSTArray<NiPointer<BSSubIndexTriShape>, BSTArrayHeapAllocator>::~BSTArray<NiPointer<BSSubIndexTriShape>, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<NiNode *>::~BSTArrayConstIterator<NiNode *>();
template BSTArrayConstIterator<NiPointer<BSSubIndexTriShape>>::~BSTArrayConstIterator<NiPointer<BSSubIndexTriShape>>();
template BSTArrayIterator<NiNode *>::~BSTArrayIterator<NiNode *>();
template BSTArrayIterator<NiPointer<BSSubIndexTriShape>>::~BSTArrayIterator<NiPointer<BSSubIndexTriShape>>();
template BSTObjectArena<BSTTuple<NiPointer<NiAVObject>, bool>, BSTObjectArenaHeapAlloc, 16>::~BSTObjectArena<BSTTuple<NiPointer<NiAVObject>, bool>, BSTObjectArenaHeapAlloc, 16>();
template BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::~BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>();
template BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaHeapAlloc, 16>::~BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaHeapAlloc, 16>();
template BSTTuple<NiPointer<NiAVObject>, bool>::~BSTTuple<NiPointer<NiAVObject>, bool>();
template BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor::~AllocatorFunctor();
template NiPointer<BSSubIndexTriShape> & NiPointer<BSSubIndexTriShape>::operator=(NiPointer<BSSubIndexTriShape> const &);
template NiPointer<BSSubIndexTriShape> & NiPointer<BSSubIndexTriShape>::operator=(BSSubIndexTriShape *);
template bool BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::Iterator::operator==(BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::Iterator const &) const;
template bool BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTArrayConstIterator<NiNode *>::operator!=(BSTArrayConstIterator<NiNode *> const &) const;
template bool BSTArrayConstIterator<NiPointer<BSSubIndexTriShape>>::operator!=(BSTArrayConstIterator<NiPointer<BSSubIndexTriShape>> const &) const;
template bool NiPointer<NiNode>::operator!=(NiPointer<NiNode> const &) const;
template bool BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::Iterator::operator!=(BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::Iterator const &) const;
template bool BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template HavokBodySaveLoad * BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::Iterator::operator->();
template NiPointer<BSSubIndexTriShape> const & BSTArrayConstIterator<NiPointer<BSSubIndexTriShape>>::operator*() const;
template NiNode *& BSTArrayIterator<NiNode *>::operator*() const;
template NiPointer<BSSubIndexTriShape> & BSTArrayIterator<NiPointer<BSSubIndexTriShape>>::operator*() const;
template HavokBodySaveLoad & BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTArrayConstIterator<NiPointer<BSSubIndexTriShape>> & BSTArrayConstIterator<NiPointer<BSSubIndexTriShape>>::operator++();
template BSTArrayIterator<NiNode *> & BSTArrayIterator<NiNode *>::operator++();
template BSTArrayIterator<NiPointer<BSSubIndexTriShape>> & BSTArrayIterator<NiPointer<BSSubIndexTriShape>>::operator++();
template BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::Iterator & BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::Iterator::operator++();
template BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template unsigned int BSTArray<NiNode *, BSScrapArrayAllocator>::Add(NiNode *const &);
template unsigned int BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::Add(HavokBodySaveLoad const &);
template unsigned int BSTObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, 32>::Add(BGSBodyPartDefs::LIMB_ENUM const &);
template unsigned int BSTArray<NiNode *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPointer<BSSubIndexTriShape>, BSTArrayHeapAllocator>::AddUninitialized();
template bool BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor::Allocate(unsigned int, unsigned int) const;
template void BSTAtomicValue<unsigned __int64>::AtomicSet(unsigned __int64);
template BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::Iterator BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::Begin() const;
template BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template unsigned __int64 BSTAtomicValue<unsigned __int64>::CAS(unsigned __int64, unsigned __int64);
template void BSTArray<NiNode *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<NiPointer<BSSubIndexTriShape>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTObjectArena<BSTTuple<NiPointer<NiAVObject>, bool>, BSTObjectArenaHeapAlloc, 16>::Clear(bool);
template void BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::Clear(bool);
template void BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaHeapAlloc, 16>::Clear(bool);
template void BSTObjectArena<BSTTuple<NiPointer<NiAVObject>, bool>, BSTObjectArenaHeapAlloc, 16>::ClearFront(bool);
template void BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaHeapAlloc, 16>::ClearFront(bool);
template void BSTAlignedHeapArrayAllocator<16>::Allocator::Deallocate();
template void BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor::Deallocate() const;
template unsigned __int64 BSTAtomicValue<unsigned __int64>::Decrement();
template void BSTArray<NiNode *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<BSSubIndexTriShape>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::Iterator BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::End() const;
template BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::End() const;
template unsigned __int64 BSTAtomicValue<unsigned __int64>::Get() const;
template NiNode *const & BSTArray<NiNode *, BSScrapArrayAllocator>::GetAt(unsigned int) const;
template char const * BSTObjectArena<BSTTuple<NiPointer<NiAVObject>, bool>, BSTObjectArenaHeapAlloc, 16>::PageEnd(BSTObjectArena<BSTTuple<NiPointer<NiAVObject>, bool>, BSTObjectArenaHeapAlloc, 16>::Page const *);
template char const * BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::PageEnd(BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::Page const *);
template char const * BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Page const *);
template char const * BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaHeapAlloc, 16>::PageEnd(BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaHeapAlloc, 16>::Page const *);
template char const * BSTObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, 32>::PageEnd(BSTObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, 32>::Page const *);
template BSTTuple<NiPointer<NiAVObject>, bool> const * BSTObjectArena<BSTTuple<NiPointer<NiAVObject>, bool>, BSTObjectArenaHeapAlloc, 16>::PageEndT(BSTObjectArena<BSTTuple<NiPointer<NiAVObject>, bool>, BSTObjectArenaHeapAlloc, 16>::Page const *);
template HavokBodySaveLoad const * BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::PageEndT(BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::Page const *);
template HavokBodySaveLoad const * BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Page const *);
template NiPointer<NiAVObject> const * BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaHeapAlloc, 16>::PageEndT(BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaHeapAlloc, 16>::Page const *);
template bool BSTObjectArena<BSTTuple<NiPointer<NiAVObject>, bool>, BSTObjectArenaHeapAlloc, 16>::QEmpty() const;
template bool BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::QEmpty() const;
template bool BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaHeapAlloc, 16>::QEmpty() const;
template unsigned int BSTObjectArena<BSTTuple<NiPointer<NiAVObject>, bool>, BSTObjectArenaHeapAlloc, 16>::QSize() const;
template unsigned int BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::QSize() const;
template unsigned int BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaHeapAlloc, 16>::QSize() const;
template unsigned int BSTObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, 32>::QSize() const;
template bool BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template void BSTObjectArena<BSTTuple<NiPointer<NiAVObject>, bool>, BSTObjectArenaHeapAlloc, 16>::RemoveHeadPage(bool);
template void BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::RemoveHeadPage(bool);
template void BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaHeapAlloc, 16>::RemoveHeadPage(bool);
template void * BSTObjectArena<BSTTuple<NiPointer<NiAVObject>, bool>, BSTObjectArenaHeapAlloc, 16>::Reserve();
template void * BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16>::Reserve();
template void * BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaHeapAlloc, 16>::Reserve();
template void * BSTObjectArena<BGSBodyPartDefs::LIMB_ENUM, BSTObjectArenaScrapAlignAlloc<16>, 32>::Reserve();
template BSTArrayIterator<NiNode *> BSTArray<NiNode *, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<NiPointer<BSSubIndexTriShape>> BSTArray<NiPointer<BSSubIndexTriShape>, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<NiPointer<BSSubIndexTriShape>> BSTArray<NiPointer<BSSubIndexTriShape>, BSTArrayHeapAllocator>::begin() const;
template BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTArrayIterator<NiNode *> BSTArray<NiNode *, BSScrapArrayAllocator>::end();
template BSTArrayIterator<NiPointer<BSSubIndexTriShape>> BSTArray<NiPointer<BSSubIndexTriShape>, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<NiPointer<BSSubIndexTriShape>> BSTArray<NiPointer<BSSubIndexTriShape>, BSTArrayHeapAllocator>::end() const;
template BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::end() const;
template NiNode * NiPointer<NiNode>::getPtr() const;

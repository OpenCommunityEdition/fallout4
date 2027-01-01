// The inline functions and templates of headers that the original's compiler wrote out for NiCollisionTraversals.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiPick;
class __declspec(dllexport) NiCollisionData;
class __declspec(dllexport) NiAVObject;

#include <new>
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nicollision/nicollisiondata.h"
#include "gamebryo/corelibs/nicollision/nicollisiongroup.h"
#include "gamebryo/corelibs/nicollision/nicollisiontraversals.h"
#include "gamebryo/corelibs/nicollision/nicollisiontraversals.local.h"
#include "gamebryo/corelibs/nicollision/nipick.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template bool BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>::operator==<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template void BSTArray<BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ConstructItems<BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount> const &>(unsigned int, unsigned int, BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int Find<BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>, ArrayEqualFunctor<BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>>, BSTArrayHeapAllocator, BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> const &, BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount> const &, unsigned int, ArrayEqualFunctor<BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>> const &);
template unsigned int Find<BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator, BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> const &, BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool IsInArray<BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>, ArrayEqualFunctor<BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>>, BSTArrayHeapAllocator, BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> const &, BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount> const &, ArrayEqualFunctor<BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>> const &);
template bool IsInArray<BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator, BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> const &, BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTArray<BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount> const *);
template BSTArrayIterator<BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayIterator(BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount> *);
template BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTArray<BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayIterator();
template BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>::operator==(NiCollisionTraversals::IFindIntersections const *) const;
template bool BSTArrayConstIterator<BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>>::operator!=(BSTArrayConstIterator<BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>> const &) const;
template bool BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>::operator!=(NiCollisionTraversals::IFindIntersections const *) const;
template BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount> const & BSTArray<BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template NiCollisionTraversals::IFindIntersections * BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount> & BSTArrayIterator<BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>>::operator*() const;
template BSTArrayIterator<BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>> & BSTArrayIterator<BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>>::operator++();
template bool ArrayEqualFunctor<BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>>::operator()(BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount> const &, BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template NiCollisionTraversals::IFindIntersections * BSTSmartPointerIntrusiveRefCount<NiCollisionTraversals::IFindIntersections>::Acquire(NiCollisionTraversals::IFindIntersections *);
template unsigned int BSTArray<BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Add(BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int NiTArray<NiPick::Record *, NiTScrapHeapInterface<NiPick::Record *>>::Add(NiPick::Record *const &);
template struct Emit<NiPick::Record * (NiPick::Results::*)(NiAVObject *), &NiPick::Results::AddNew>;
template unsigned int BSTArray<BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::AddUninitialized();
template NiPick::Record * NiTScrapHeapInterface<NiPick::Record>::Allocate(unsigned int);
template void BSTArray<BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template struct Emit<NiAVObject * (NiCollisionGroup::Record::*)(), &NiCollisionGroup::Record::GetAVObject>;
template struct Emit<int (NiCollisionGroup::Record::*)(), &NiCollisionGroup::Record::GetBinSize>;
template struct Emit<int (NiCollisionGroup::Record::*)(), &NiCollisionGroup::Record::GetMaxDepth>;
template struct Emit<NiAVObject * (NiCollisionGroup::Record::*)(), &NiCollisionGroup::Record::GetRoot>;
template void BSTArray<BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTSmartPointerIntrusiveRefCount<NiCollisionTraversals::IFindIntersections>::Release(NiCollisionTraversals::IFindIntersections *);
template void BSTArray<BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template unsigned int NiTArray<NiPick::Record *, NiTScrapHeapInterface<NiPick::Record *>>::SetAtGrow(unsigned int, NiPick::Record *const &);
template struct Emit<void (NiPick::Record::*)(float), &NiPick::Record::SetDistance>;
template struct Emit<void (NiPick::Record::*)(const NiPoint3 &), &NiPick::Record::SetIntersection>;
template void NiTArray<NiPick::Record *, NiTScrapHeapInterface<NiPick::Record *>>::SetSize(unsigned int);
template BSTArrayIterator<BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<NiCollisionTraversals::IFindIntersections, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::end();

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) NiCollisionGroup::Intersect(); }
void EmitCall2(void *p, NiAVObject * a0, NiAVObject * a1, int a2, int a3) { ::new (p) NiCollisionGroup::Record(a0, a1, a2, a3); }
void EmitCall3(void *p, NiAVObject * a0) { ::new (p) NiPick::Record(a0); }
#pragma inline_depth()

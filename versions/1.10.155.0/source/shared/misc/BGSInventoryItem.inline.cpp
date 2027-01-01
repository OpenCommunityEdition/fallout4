// The inline functions and templates of headers that the original's compiler wrote out for BGSInventoryItem.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSInventoryEquipSlotIndex;
class __declspec(dllexport) BGSInventoryEquipSlots;
class __declspec(dllexport) BGSInventoryItem;
class __declspec(dllexport) TESObjectWEAP;
class __declspec(dllexport) BGSLoadFormData;

#include <new>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscoreutils.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bstsmartpointer.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/extradata/extradatalist.h"
#include "shared/misc/bgsinventoryequipslots.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventoryitem.local.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#ifdef BETAVERSION
#include "bscore/bscoremessage.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A constructor that is a template, used for an object of the same type, cannot be named in an explicit instantiation.
template <class Object>
Object EmitCopy(const Object &aOther) {
    return aOther;
}

template BSTSmartPointer<BGSInventoryItem::Stack, BSTSmartPointerIntrusiveRefCount> EmitCopy<BSTSmartPointer<BGSInventoryItem::Stack, BSTSmartPointerIntrusiveRefCount>>(const BSTSmartPointer<BGSInventoryItem::Stack, BSTSmartPointerIntrusiveRefCount> &);
template bool BSTSmartPointer<BGSInventoryItem::Stack, ::BSTSmartPointerIntrusiveRefCount>::operator==<BGSInventoryItem::Stack, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BGSInventoryItem::Stack, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template bool BSTSmartPointer<BGSInventoryItem::Stack, ::BSTSmartPointerIntrusiveRefCount>::operator!=<BGSInventoryItem::Stack, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BGSInventoryItem::Stack, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template void BSSwap<TESBoundObject *>(TESBoundObject *&, TESBoundObject *&);
template void BSSwap<BSTSmartPointer<BGSInventoryItem::Stack, ::BSTSmartPointerIntrusiveRefCount>>(BSTSmartPointer<BGSInventoryItem::Stack, ::BSTSmartPointerIntrusiveRefCount> &, BSTSmartPointer<BGSInventoryItem::Stack, ::BSTSmartPointerIntrusiveRefCount> &);
template void BSTArray<BSTEventSink<BGSInventoryItemEvent::Event> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BGSInventoryItemEvent::Event> *const &>(unsigned int, unsigned int, BSTEventSink<BGSInventoryItemEvent::Event> *const &);
template unsigned int Find<BSTEventSink<BGSInventoryItemEvent::Event> *, ArrayEqualFunctor<BSTEventSink<BGSInventoryItemEvent::Event> *, BSTEventSink<BGSInventoryItemEvent::Event> *>, BSTArrayHeapAllocator, BSTEventSink<BGSInventoryItemEvent::Event> *>(BSTArray<BSTEventSink<BGSInventoryItemEvent::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<BGSInventoryItemEvent::Event> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BGSInventoryItemEvent::Event> *, BSTEventSink<BGSInventoryItemEvent::Event> *> const &);
template unsigned int Find<BSTEventSink<BGSInventoryItemEvent::Event> *, BSTArrayHeapAllocator, BSTEventSink<BGSInventoryItemEvent::Event> *>(BSTArray<BSTEventSink<BGSInventoryItemEvent::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<BGSInventoryItemEvent::Event> *const &);
template BSContainer::ForEachResult BGSInventoryItem::ForEachStack<BGSInventoryItem::GetEquippedStackFunctor>(BGSInventoryItem::GetEquippedStackFunctor &) const;
template bool IsInArray<BSTEventSink<BGSInventoryItemEvent::Event> *, ArrayEqualFunctor<BSTEventSink<BGSInventoryItemEvent::Event> *, BSTEventSink<BGSInventoryItemEvent::Event> *>, BSTArrayHeapAllocator, BSTEventSink<BGSInventoryItemEvent::Event> *>(BSTArray<BSTEventSink<BGSInventoryItemEvent::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<BGSInventoryItemEvent::Event> *const &, ArrayEqualFunctor<BSTEventSink<BGSInventoryItemEvent::Event> *, BSTEventSink<BGSInventoryItemEvent::Event> *> const &);
template bool IsInArray<BSTEventSink<BGSInventoryItemEvent::Event> *, BSTArrayHeapAllocator, BSTEventSink<BGSInventoryItemEvent::Event> *>(BSTArray<BSTEventSink<BGSInventoryItemEvent::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<BGSInventoryItemEvent::Event> *const &);
template bool BGSLoadGameBuffer::LoadFormID<TESBoundObject>(TESBoundObject *&);
template TESBoundObject *&& std::move<TESBoundObject *&>(TESBoundObject *&);
template BGSEquipSlot const *&& std::move<BGSEquipSlot const *&>(BGSEquipSlot const *&);
template BSTSmartPointer<BGSInventoryItem::Stack, ::BSTSmartPointerIntrusiveRefCount> && std::move<BSTSmartPointer<BGSInventoryItem::Stack, ::BSTSmartPointerIntrusiveRefCount> &>(BSTSmartPointer<BGSInventoryItem::Stack, ::BSTSmartPointerIntrusiveRefCount> &);
template BSTArray<BSTEventSink<BGSInventoryItemEvent::Event> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<BGSInventoryItemEvent::Event> *>::BSTArrayConstIterator(BSTEventSink<BGSInventoryItemEvent::Event> *const *);
template BSTArrayIterator<BSTEventSink<BGSInventoryItemEvent::Event> *>::BSTArrayIterator(BSTEventSink<BGSInventoryItemEvent::Event> **);
template BSTEventSource<BGSInventoryItemEvent::Event>::BSTEventSource();
template BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BGSInventoryItem::Stack, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BGSInventoryItem::Stack, ::BSTSmartPointerIntrusiveRefCount> &&);
template BSTSmartPointer<BGSInventoryItem::Stack, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BGSInventoryItem::Stack, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BGSInventoryItem::Stack, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BGSInventoryItem::Stack *);
template BSTSmartPointer<BGSInventoryItem::Stack, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTArray<BSTEventSink<BGSInventoryItemEvent::Event> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<BGSInventoryItemEvent::Event> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<BGSInventoryItemEvent::Event> *>::~BSTArrayIterator();
template BSTSmartPointer<BGSInventoryItem::Stack, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<BGSInventoryItem::Stack, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BGSInventoryItem::Stack, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BGSInventoryItem::Stack, ::BSTSmartPointerIntrusiveRefCount> &&);
template BSTSmartPointer<BGSInventoryItem::Stack, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BGSInventoryItem::Stack, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BGSInventoryItem::Stack, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BGSInventoryItem::Stack, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BGSInventoryItem::Stack, ::BSTSmartPointerIntrusiveRefCount>::operator=(BGSInventoryItem::Stack *);
template bool BSTSmartPointer<BGSInventoryItem::Stack, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTArrayConstIterator<BSTEventSink<BGSInventoryItemEvent::Event> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BGSInventoryItemEvent::Event> *> const &) const;
template BSTEventSink<BGSInventoryItemEvent::Event> *const & BSTArray<BSTEventSink<BGSInventoryItemEvent::Event> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<BGSInventoryItemEvent::Event> *& BSTArrayIterator<BSTEventSink<BGSInventoryItemEvent::Event> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<BGSInventoryItemEvent::Event> *> & BSTArrayIterator<BSTEventSink<BGSInventoryItemEvent::Event> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<BGSInventoryItemEvent::Event> *, BSTEventSink<BGSInventoryItemEvent::Event> *>::operator()(BSTEventSink<BGSInventoryItemEvent::Event> *const &, BSTEventSink<BGSInventoryItemEvent::Event> *const &) const;
template struct Emit<BSContainer::ForEachResult (BGSInventoryItem::GetEquippedStackFunctor::*)(const BGSInventoryItem::Stack &), &BGSInventoryItem::GetEquippedStackFunctor::operator()>;
template BGSInventoryItem::Stack * BSTSmartPointerIntrusiveRefCount<BGSInventoryItem::Stack>::Acquire(BGSInventoryItem::Stack *);
template unsigned int BSTArray<BSTEventSink<BGSInventoryItemEvent::Event> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BGSInventoryItemEvent::Event> *const &);
template unsigned int BSTArray<BGSEquipSlot const *, BSScrapArrayAllocator>::Add(BGSEquipSlot const *&&);
template unsigned int BSTArray<BSTEventSink<BGSInventoryItemEvent::Event> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BGSEquipSlot const *, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<BGSInventoryItemEvent::Event> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<BGSInventoryItemEvent::Event> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template struct Emit<unsigned short (BGSInventoryItem::Stack::*)(unsigned short) const, &BGSInventoryItem::Stack::GetFlags>;
template struct Emit<void (BGSInventoryItem::Stack::*)(BGSInventoryItem::Stack *), &BGSInventoryItem::Stack::InsertStack>;
template struct Emit<bool (BGSInventoryItem::Stack::*)(BGSInventoryEquipSlotIndex) const, &BGSInventoryItem::Stack::IsEquipped>;
template struct Emit<bool (BGSInventoryItem::Stack::*)() const, &BGSInventoryItem::Stack::IsEquipped>;
template void BSTArray<BSTEventSink<BGSInventoryItemEvent::Event> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<BGSInventoryItemEvent::Event>::Notify(BGSInventoryItemEvent::Event const &);
template struct Emit<int (BGSInventoryItem::ModCountFunctor::*)() const, &BGSInventoryItem::ModCountFunctor::QDelta>;
template struct Emit<unsigned short (*)(), &BGSInventoryItem::Stack::QExcludedFlags>;
template struct Emit<const BGSInventoryItem::Stack * (BGSInventoryItem::GetEquippedStackFunctor::*)() const, &BGSInventoryItem::GetEquippedStackFunctor::QFoundStack>;
template struct Emit<bool (BGSInventoryItem::StackDataWriteFunctor::*)() const, &BGSInventoryItem::StackDataWriteFunctor::QShouldSplitStacks>;
template struct Emit<unsigned int (BGSInventoryItem::GetEquippedStackFunctor::*)() const, &BGSInventoryItem::GetEquippedStackFunctor::QStackID>;
template struct Emit<bool (BGSInventoryItem::StackDataWriteFunctor::*)() const, &BGSInventoryItem::StackDataWriteFunctor::QTransferEquippedToSplitStack>;
template void BSTEventSource<BGSInventoryItemEvent::Event>::RegisterSink(BSTEventSink<BGSInventoryItemEvent::Event> *);
template void BSTSmartPointerIntrusiveRefCount<BGSInventoryItem::Stack>::Release(BGSInventoryItem::Stack *);
template void BSTArray<BSTEventSink<BGSInventoryItemEvent::Event> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template struct Emit<void (BGSInventoryItem::Stack::*)(ExtraDataList *), &BGSInventoryItem::Stack::SetExtra>;
template struct Emit<void (BGSInventoryItem::Stack::*)(BGSInventoryItem::Stack::Flag, bool), &BGSInventoryItem::Stack::SetFlag>;
template struct Emit<void (BGSInventoryItem::Stack::*)(unsigned short, bool), &BGSInventoryItem::Stack::SetFlags>;
template void BSTEventSource<BGSInventoryItemEvent::Event>::UnregisterSink(BSTEventSink<BGSInventoryItemEvent::Event> *);
template BSTArrayIterator<BSTEventSink<BGSInventoryItemEvent::Event> *> BSTArray<BSTEventSink<BGSInventoryItemEvent::Event> *, BSTArrayHeapAllocator>::begin();
template struct Emit<float (*)(float), &ceil>;
template BSTArrayIterator<BSTEventSink<BGSInventoryItemEvent::Event> *> BSTArray<BSTEventSink<BGSInventoryItemEvent::Event> *, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template TESBoundObject & mustDerefHelper::mustDerefT<TESBoundObject>(TESBoundObject *, char const *);
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, TESBoundObject * a0, const BGSEquipSlot * a1) { ::new (p) BGSInventoryItem::GetEquippedStackFunctor(a0, a1); }
void EmitCall2(void *p, BGSInventoryItem::Stack * a0) { ::new (p) BGSInventoryItem::IsUIEquivalentStackFunctor(a0); }
void EmitCall3(void *p, BGSInventoryItem::Stack::Flag a0, bool a1) { ::new (p) BGSInventoryItem::SetFlagFunctor(a0, a1); }
#pragma inline_depth()

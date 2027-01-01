// The inline functions and templates of headers that the original's compiler wrote out for BGSInventoryInterface.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSInventoryEquipSlots;
namespace InventoryInterface { struct __declspec(dllexport) FavoriteChangedEvent; }
class __declspec(dllexport) BGSInventoryInterface;
namespace InventoryInterface { class __declspec(dllexport) Handle; }
class __declspec(dllexport) BGSInventoryItem;

#include <new>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/extradata/extradatalist.h"
#include "shared/misc/bgsinventoryequipslots.h"
#include "shared/misc/bgsinventoryinterface.h"
#include "shared/misc/bgsinventoryinterface.local.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int BSTArray<BGSInventoryInterface::Agent, BSTArrayHeapAllocator>::Add<unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>(unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int);
template void BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *const &>(unsigned int, unsigned int, BSTEventSink<InventoryInterface::FavoriteChangedEvent> *const &);
template void BSTArray<BGSInventoryInterface::Agent, BSTArrayHeapAllocator>::ConstructItems<unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int>(unsigned int, unsigned int, unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int);
template unsigned int Find<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *, ArrayEqualFunctor<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *, BSTEventSink<InventoryInterface::FavoriteChangedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<InventoryInterface::FavoriteChangedEvent> *>(BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<InventoryInterface::FavoriteChangedEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *, BSTEventSink<InventoryInterface::FavoriteChangedEvent> *> const &);
template unsigned int Find<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *, BSTArrayHeapAllocator, BSTEventSink<InventoryInterface::FavoriteChangedEvent> *>(BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<InventoryInterface::FavoriteChangedEvent> *const &);
template unsigned int FindFirstGreaterEqualSorted<BGSInventoryInterface::Agent, BGSInventoryInterface, BSTArrayHeapAllocator, unsigned int>(BSTArray<BGSInventoryInterface::Agent, BSTArrayHeapAllocator> const &, unsigned int const &, BGSInventoryInterface const &, bool &);
template bool IsInArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *, ArrayEqualFunctor<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *, BSTEventSink<InventoryInterface::FavoriteChangedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<InventoryInterface::FavoriteChangedEvent> *>(BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<InventoryInterface::FavoriteChangedEvent> *const &, ArrayEqualFunctor<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *, BSTEventSink<InventoryInterface::FavoriteChangedEvent> *> const &);
template bool IsInArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *, BSTArrayHeapAllocator, BSTEventSink<InventoryInterface::FavoriteChangedEvent> *>(BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<InventoryInterface::FavoriteChangedEvent> *const &);
template BSTArrayConstIterator<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *>::BSTArrayConstIterator(BSTEventSink<InventoryInterface::FavoriteChangedEvent> *const *);
template BSTArrayConstIterator<BGSInventoryInterface::Agent>::BSTArrayConstIterator(BGSInventoryInterface::Agent const *);
template BSTArrayIterator<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *>::BSTArrayIterator(BSTEventSink<InventoryInterface::FavoriteChangedEvent> **);
template BSTArrayIterator<BGSInventoryInterface::Agent>::BSTArrayIterator(BGSInventoryInterface::Agent *);
template BSTArrayConstIterator<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BGSInventoryInterface::Agent>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BGSInventoryInterface::Agent>::~BSTArrayIterator();
template bool BSTArrayConstIterator<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *> const &) const;
template bool BSTArrayConstIterator<BGSInventoryInterface::Agent>::operator!=(BSTArrayConstIterator<BGSInventoryInterface::Agent> const &) const;
template BSTEventSink<InventoryInterface::FavoriteChangedEvent> *const & BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BGSInventoryInterface::Agent & BSTArray<BGSInventoryInterface::Agent, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSInventoryInterface::Agent const & BSTArray<BGSInventoryInterface::Agent, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<InventoryInterface::FavoriteChangedEvent> *& BSTArrayIterator<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *>::operator*() const;
template BGSInventoryInterface::Agent & BSTArrayIterator<BGSInventoryInterface::Agent>::operator*() const;
template BGSInventoryItem::Stack & BSTSmartPointer<BGSInventoryItem::Stack, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template BSTArrayIterator<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *> & BSTArrayIterator<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *>::operator++();
template BSTArrayIterator<BGSInventoryInterface::Agent> & BSTArrayIterator<BGSInventoryInterface::Agent>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *, BSTEventSink<InventoryInterface::FavoriteChangedEvent> *>::operator()(BSTEventSink<InventoryInterface::FavoriteChangedEvent> *const &, BSTEventSink<InventoryInterface::FavoriteChangedEvent> *const &) const;
template unsigned int BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<InventoryInterface::FavoriteChangedEvent> *const &);
template unsigned int BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BGSInventoryInterface::Agent, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSInventoryInterface::Agent, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSInventoryInterface::Agent, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template struct Emit<BGSInventoryEquipSlots (BGSInventoryItem::Stack::*)() const, &BGSInventoryItem::Stack::GetEquipSlots>;
template struct Emit<bool (BGSInventoryItem::Stack::*)() const, &BGSInventoryItem::Stack::IsEquipStateLocked>;
template struct Emit<bool (BGSInventoryItem::Stack::*)(BGSInventoryItem::Stack::Flag) const, &BGSInventoryItem::Stack::IsFlagSet>;
template void BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BGSInventoryInterface::Agent, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<InventoryInterface::FavoriteChangedEvent>::Notify(InventoryInterface::FavoriteChangedEvent const &);
template struct Emit<unsigned int (BGSInventoryItem::Stack::*)() const, &BGSInventoryItem::Stack::QCount>;
template struct Emit<ExtraDataList & (BGSInventoryItem::Stack::*)(), &BGSInventoryItem::Stack::QExtra>;
template bool BSTSingletonSDMBase<BSTSDMTraits<BGSInventoryInterface, BSTSingletonSDMOpStaticBuffer<BGSInventoryInterface>>>::QInitialized();
template BGSInventoryInterface & BSTSingletonSDM<BGSInventoryInterface, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BGSInventoryInterface & BSTSingletonSDMBase<BSTSDMTraits<BGSInventoryInterface, BSTSingletonSDMOpStaticBuffer<BGSInventoryInterface>>>::QInstance();
template BGSInventoryInterface *& BSTSingletonSDMBase<BSTSDMTraits<BGSInventoryInterface, BSTSingletonSDMOpStaticBuffer<BGSInventoryInterface>>>::QInstancePtr();
template void BSTArray<BGSInventoryInterface::Agent, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *> BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BGSInventoryInterface::Agent> BSTArray<BGSInventoryInterface::Agent, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *> BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BGSInventoryInterface::Agent> BSTArray<BGSInventoryInterface::Agent, BSTArrayHeapAllocator>::end();

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, const unsigned int & a0, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > a1, unsigned int a2) { ::new (p) BGSInventoryInterface::Agent(a0, a1, a2); }
void EmitCall2(void *p, const ExtraDataList * a0) { ::new (p) BGSInventoryItem::CheckExtraDataFunctor(a0); }
void EmitCall3(void *p, unsigned int a0) { ::new (p) BGSInventoryItem::CheckStackIDFunctor(a0); }
void EmitCall4(void *p, int a0) { ::new (p) BGSInventoryItem::ModCountFunctor(a0); }
void EmitCall5(const BGSInventoryItem::StackDataCompareFunctor *p) { p->BGSInventoryItem::StackDataCompareFunctor::UseDefaultStackIfNoMatch(); }
#pragma inline_depth()

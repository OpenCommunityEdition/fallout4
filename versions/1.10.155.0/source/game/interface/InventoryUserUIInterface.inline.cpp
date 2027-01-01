// The inline functions and templates of headers that the original's compiler wrote out for InventoryUserUIInterface.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace GFx { class __declspec(dllexport) Value; } }
class __declspec(dllexport) TESAmmo;
class __declspec(dllexport) TESWaterForm;
class __declspec(dllexport) ActorValue;

#include <new>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoreutils.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstcachedcalculation.h"
#include "bscore/bstoptional.h"
#include "bscore/bstsingleton.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/aiprocess.h"
#include "game/interface/inventoryuseruiinterface.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/gfx/gfx_playerimpl.h"
#include "scaleform/kernel/sf_refcount.h"
#include "shared/ai/actorvalue.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/formcomponents/tesenchantableform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"
#include "shared/misc/bgsinventoryinterface.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/gameplay/bgscomponent.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesammo.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectarmo.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/teswaterform.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template struct EmitConversion<BGSObjectInstance, TESAmmo const *>;
template unsigned int BSTArray<BSTTuple<BGSInventoryItem const *, unsigned int>, BSScrapArrayAllocator>::Add<BGSInventoryItem const *, unsigned int>(BGSInventoryItem const *, unsigned int);
template TESObjectWEAP::InstanceData const * BSBetaDyncast<TESObjectWEAP::InstanceData const *, TBO_InstanceData *>(TBO_InstanceData *);
template void BSTArray<BSTTuple<float, TESForm *>, BSTArrayHeapAllocator>::ConstructItems<BSTTuple<float, TESForm *> const &>(unsigned int, unsigned int, BSTTuple<float, TESForm *> const &);
template void BSTArray<BSTTuple<BGSInventoryItem const *, unsigned int>, BSScrapArrayAllocator>::ConstructItems<BGSInventoryItem const *, unsigned int>(unsigned int, unsigned int, BGSInventoryItem const *, unsigned int);
template unsigned int Find<TESBoundObject const *, ArrayEqualFunctor<TESBoundObject const *, TESBoundObject const *>, BSTArrayHeapAllocator, TESBoundObject const *>(BSTArray<TESBoundObject const *, BSTArrayHeapAllocator> const &, TESBoundObject const *const &, unsigned int, ArrayEqualFunctor<TESBoundObject const *, TESBoundObject const *> const &);
template unsigned int Find<TESBoundObject const *, BSTArrayHeapAllocator, TESBoundObject const *>(BSTArray<TESBoundObject const *, BSTArrayHeapAllocator> const &, TESBoundObject const *const &);
template BGSComponent const * GetFormAsTypeChecked<BGSComponent>(TESForm const *);
template BGSObjectInstanceT<TESObjectWEAP> && std::move<BGSObjectInstanceT<TESObjectWEAP> &>(BGSObjectInstanceT<TESObjectWEAP> &);
template BSScrapArray<BSTTuple<unsigned int, float>>::BSScrapArray();
template BSScrapArray<BSTTuple<BGSInventoryItem const *, unsigned int>>::BSScrapArray();
template BSScrapArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>>::BSScrapArray();
template BSTArray<BSTTuple<unsigned int, float>, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BSTTuple<float, TESForm *>, BSTArrayHeapAllocator>::BSTArray(BSTArray<BSTTuple<float, TESForm *>, BSTArrayHeapAllocator> const &);
template BSTArray<BSTTuple<float, TESForm *>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTTuple<BGSInventoryItem const *, unsigned int>, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSScrapArrayAllocator>::BSTArray();
template BSTArrayConstIterator<TESBoundObject const *>::BSTArrayConstIterator(TESBoundObject const *const *);
template BSTArrayConstIterator<BSTTuple<unsigned int, float>>::BSTArrayConstIterator(BSTTuple<unsigned int, float> const *);
template BSTArrayConstIterator<BSTTuple<float, TESForm *>>::BSTArrayConstIterator(BSTTuple<float, TESForm *> const *);
template BSTArrayConstIterator<BSTTuple<BGSInventoryItem const *, unsigned int>>::BSTArrayConstIterator(BSTTuple<BGSInventoryItem const *, unsigned int> const *);
template BSTArrayConstIterator<InventoryUserUIInterfaceEntry>::BSTArrayConstIterator(BSTArrayConstIterator<InventoryUserUIInterfaceEntry> const &);
template BSTArrayIterator<EffectItem *>::BSTArrayIterator(EffectItem **);
template BSTArrayIterator<BSTTuple<unsigned int, float>>::BSTArrayIterator(BSTTuple<unsigned int, float> *);
template BSTArrayIterator<BSTTuple<BGSInventoryItem const *, unsigned int>>::BSTArrayIterator(BSTTuple<BGSInventoryItem const *, unsigned int> *);
template BSTArrayIterator<InventoryUserUIInterfaceEntry>::BSTArrayIterator(BSTArrayIterator<InventoryUserUIInterfaceEntry> const &);
template BSTOptional<BGSObjectInstanceT<TESObjectWEAP>>::BSTOptional();
template BSTTuple<float, TESForm *>::BSTTuple(BSTTuple<float, TESForm *> const &);
template BSTTuple<float, TESForm *>::BSTTuple();
template BSTTuple<BGSInventoryItem const *, unsigned int>::BSTTuple(BGSInventoryItem const *const &, unsigned int const &);
template BSTTuple<BGSInventoryItem const *, unsigned int>::BSTTuple(BSTTuple<BGSInventoryItem const *, unsigned int> const &);
template Scaleform::Ptr<Scaleform::GFx::Movie>::Ptr(Scaleform::GFx::Movie *);
template BSTArray<BSTTuple<unsigned int, float>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTTuple<BGSInventoryItem const *, unsigned int>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<TESBoundObject const *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTTuple<unsigned int, float>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTTuple<float, TESForm *>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTTuple<BGSInventoryItem const *, unsigned int>>::~BSTArrayConstIterator();
template BSTArrayIterator<EffectItem *>::~BSTArrayIterator();
template BSTArrayIterator<BSTTuple<unsigned int, float>>::~BSTArrayIterator();
template BSTArrayIterator<BSTTuple<BGSInventoryItem const *, unsigned int>>::~BSTArrayIterator();
template BSTOptional<BGSObjectInstanceT<TESObjectWEAP>>::~BSTOptional();
template Scaleform::Ptr<Scaleform::GFx::Movie>::~Ptr();
template BSTArrayIterator<InventoryUserUIInterfaceEntry> const & BSTArrayIterator<InventoryUserUIInterfaceEntry>::operator=(BSTArrayIterator<InventoryUserUIInterfaceEntry> const &);
template bool BSTArrayConstIterator<TESBoundObject const *>::operator!=(BSTArrayConstIterator<TESBoundObject const *> const &) const;
template bool BSTArrayConstIterator<BSTTuple<unsigned int, float>>::operator!=(BSTArrayConstIterator<BSTTuple<unsigned int, float>> const &) const;
template bool BSTArrayConstIterator<BSTTuple<float, TESForm *>>::operator!=(BSTArrayConstIterator<BSTTuple<float, TESForm *>> const &) const;
template bool BSTArrayConstIterator<BSTTuple<BGSInventoryItem const *, unsigned int>>::operator!=(BSTArrayConstIterator<BSTTuple<BGSInventoryItem const *, unsigned int>> const &) const;
template TESBoundObject const *const & BSTArray<TESBoundObject const *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTTuple<float, TESForm *> & BSTArray<BSTTuple<float, TESForm *>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<float, TESForm *> const & BSTArray<BSTTuple<float, TESForm *>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTTuple<BGSInventoryItem const *, unsigned int> & BSTArray<BSTTuple<BGSInventoryItem const *, unsigned int>, BSScrapArrayAllocator>::operator[](unsigned int);
template Scaleform::GFx::Movie * Scaleform::Ptr<Scaleform::GFx::Movie>::operator->() const;
template TESBoundObject const *const & BSTArrayConstIterator<TESBoundObject const *>::operator*() const;
template BSTTuple<float, TESForm *> const & BSTArrayConstIterator<BSTTuple<float, TESForm *>>::operator*() const;
template EffectItem *& BSTArrayIterator<EffectItem *>::operator*() const;
template BSTTuple<unsigned int, float> & BSTArrayIterator<BSTTuple<unsigned int, float>>::operator*() const;
template BSTTuple<BGSInventoryItem const *, unsigned int> & BSTArrayIterator<BSTTuple<BGSInventoryItem const *, unsigned int>>::operator*() const;
template BSTArrayConstIterator<TESBoundObject const *> & BSTArrayConstIterator<TESBoundObject const *>::operator++();
template BSTArrayConstIterator<BSTTuple<float, TESForm *>> & BSTArrayConstIterator<BSTTuple<float, TESForm *>>::operator++();
template BSTArrayIterator<BSTTuple<unsigned int, float>> & BSTArrayIterator<BSTTuple<unsigned int, float>>::operator++();
template BSTArrayIterator<BSTTuple<BGSInventoryItem const *, unsigned int>> & BSTArrayIterator<BSTTuple<BGSInventoryItem const *, unsigned int>>::operator++();
template BSTArrayIterator<EffectItem *> & BSTArrayIterator<EffectItem *>::operator--();
template bool ArrayEqualFunctor<TESBoundObject const *, TESBoundObject const *>::operator()(TESBoundObject const *const &, TESBoundObject const *const &) const;
template unsigned int BSTArray<BSTTuple<float, TESForm *>, BSTArrayHeapAllocator>::Add(BSTTuple<float, TESForm *> const &);
template unsigned int BSTArray<BSTTuple<float, TESForm *>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<BGSInventoryItem const *, unsigned int>, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<BSTTuple<unsigned int, float>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTTuple<BGSInventoryItem const *, unsigned int>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSScrapArrayAllocator>::Clear(bool);
template void BSTOptional<BGSObjectInstanceT<TESObjectWEAP>>::ClearValue();
template void BSTArray<BSTTuple<float, TESForm *>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTOptional<BGSObjectInstanceT<TESObjectWEAP>>::Create(BGSObjectInstanceT<TESObjectWEAP> &&);
template void BSTArray<BSTTuple<unsigned int, float>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<BGSInventoryItem const *, unsigned int>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSStringT<char, -1, ::DynamicMemoryManagementPol>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTOptional<BGSObjectInstanceT<TESObjectWEAP>>::DestructValue();
template unsigned int BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<InventoryUserUIInterfaceEntry>);
template struct Emit<Scaleform::GFx::MovieImpl * (Scaleform::GFx::Value::ObjectInterface::*)() const, &Scaleform::GFx::Value::ObjectInterface::GetMovieImpl>;
template bool BSTArray<BSTTuple<float, TESForm *>, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTOptional<BGSObjectInstanceT<TESObjectWEAP>>::OnCreated();
template void BSTOptional<BGSObjectInstanceT<TESObjectWEAP>>::OnDestructed();
template void * BSTOptional<BGSObjectInstanceT<TESObjectWEAP>>::QBuffer();
template bool BSTOptional<BGSObjectInstanceT<TESObjectWEAP>>::QHasValue() const;
template BGSObjectInstanceT<TESObjectWEAP> & BSTOptional<BGSObjectInstanceT<TESObjectWEAP>>::QValue();
template BSTArrayIterator<EffectItem *> BSTArray<EffectItem *, BSTArrayHeapAllocator>::RBegin();
template BSTArrayIterator<EffectItem *> BSTArray<EffectItem *, BSTArrayHeapAllocator>::REnd();
template BSTArrayIterator<InventoryUserUIInterfaceEntry> BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<InventoryUserUIInterfaceEntry>);
template void BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTArray<BSTTuple<float, TESForm *>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void BSTOptional<BGSObjectInstanceT<TESObjectWEAP>>::SetValue(BGSObjectInstanceT<TESObjectWEAP> &&);
template BSTArrayConstIterator<TESBoundObject const *> BSTArray<TESBoundObject const *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSTTuple<unsigned int, float>> BSTArray<BSTTuple<unsigned int, float>, BSScrapArrayAllocator>::begin();
template BSTArrayConstIterator<BSTTuple<float, TESForm *>> BSTArray<BSTTuple<float, TESForm *>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSTTuple<BGSInventoryItem const *, unsigned int>> BSTArray<BSTTuple<BGSInventoryItem const *, unsigned int>, BSScrapArrayAllocator>::begin();
template BSTArrayConstIterator<TESBoundObject const *> BSTArray<TESBoundObject const *, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<BSTTuple<unsigned int, float>> BSTArray<BSTTuple<unsigned int, float>, BSScrapArrayAllocator>::end();
template BSTArrayConstIterator<BSTTuple<float, TESForm *>> BSTArray<BSTTuple<float, TESForm *>, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<BSTTuple<BGSInventoryItem const *, unsigned int>> BSTArray<BSTTuple<BGSInventoryItem const *, unsigned int>, BSScrapArrayAllocator>::end();

#ifdef BETAVERSION
template void BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<InventoryUserUIInterfaceEntry> BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<InventoryUserUIInterfaceEntry>);
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) BGSInventoryInterface::EquippedItemData(); }
#pragma inline_depth()

// The inline functions and templates of headers that the original's compiler wrote out for InventoryUserUIInterface.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace GFx { class __declspec(dllexport) Value; } }
class __declspec(dllexport) TESAmmo;
class __declspec(dllexport) TESWaterForm;
class __declspec(dllexport) ActorValue;

#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstoptional.h"
#include "bscore/bsttuple.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_refcount.h"
#include "shared/ai/actorvalue.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/gameplay/bgscomponent.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesammo.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/teswaterform.h"

template TESObjectWEAP::InstanceData const * BSBetaDyncast<TESObjectWEAP::InstanceData const *, TBO_InstanceData *>(TBO_InstanceData *);
template void BSTArray<BSTTuple<float, TESForm *>, BSTArrayHeapAllocator>::ConstructItems<BSTTuple<float, TESForm *> const &>(unsigned int, unsigned int, BSTTuple<float, TESForm *> const &);
template unsigned int Find<TESBoundObject const *, ArrayEqualFunctor<TESBoundObject const *, TESBoundObject const *>, BSTArrayHeapAllocator, TESBoundObject const *>(BSTArray<TESBoundObject const *, BSTArrayHeapAllocator> const &, TESBoundObject const *const &, unsigned int, ArrayEqualFunctor<TESBoundObject const *, TESBoundObject const *> const &);
template unsigned int Find<TESBoundObject const *, BSTArrayHeapAllocator, TESBoundObject const *>(BSTArray<TESBoundObject const *, BSTArrayHeapAllocator> const &, TESBoundObject const *const &);
template BGSComponent const * GetFormAsTypeChecked<BGSComponent>(TESForm const *);
template BGSObjectInstanceT<TESObjectWEAP> && std::move<BGSObjectInstanceT<TESObjectWEAP> &>(BGSObjectInstanceT<TESObjectWEAP> &);
template BSScrapArray<BSTTuple<unsigned int, float>>::BSScrapArray<BSTTuple<unsigned int, float>>();
template BSScrapArray<BSStringT<char, -1, DynamicMemoryManagementPol>>::BSScrapArray<BSStringT<char, -1, DynamicMemoryManagementPol>>();
template BSTArray<BSTTuple<unsigned int, float>, BSScrapArrayAllocator>::BSTArray<BSTTuple<unsigned int, float>, BSScrapArrayAllocator>();
template BSTArray<BSTTuple<float, TESForm *>, BSTArrayHeapAllocator>::BSTArray(BSTArray<BSTTuple<float, TESForm *>, BSTArrayHeapAllocator> const &);
template BSTArray<BSTTuple<float, TESForm *>, BSTArrayHeapAllocator>::BSTArray<BSTTuple<float, TESForm *>, BSTArrayHeapAllocator>();
template BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator>::BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator>();
template BSTArrayConstIterator<TESBoundObject const *>::BSTArrayConstIterator(TESBoundObject const *const *);
template BSTArrayConstIterator<BSTTuple<unsigned int, float>>::BSTArrayConstIterator(BSTTuple<unsigned int, float> const *);
template BSTArrayConstIterator<BSTTuple<float, TESForm *>>::BSTArrayConstIterator(BSTTuple<float, TESForm *> const *);
template BSTArrayIterator<BSTTuple<unsigned int, float>>::BSTArrayIterator(BSTTuple<unsigned int, float> *);
template BSTOptional<BGSObjectInstanceT<TESObjectWEAP>>::BSTOptional<BGSObjectInstanceT<TESObjectWEAP>>();
template BSTTuple<float, TESForm *>::BSTTuple(BSTTuple<float, TESForm *> const &);
template BSTTuple<float, TESForm *>::BSTTuple<float, TESForm *>();
template Scaleform::Ptr<Scaleform::GFx::Movie>::Ptr(Scaleform::GFx::Movie *);
template BSTArray<BSTTuple<unsigned int, float>, BSScrapArrayAllocator>::~BSTArray<BSTTuple<unsigned int, float>, BSScrapArrayAllocator>();
template BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator>::~BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator>();
template BSTArrayConstIterator<TESBoundObject const *>::~BSTArrayConstIterator<TESBoundObject const *>();
template BSTArrayConstIterator<BSTTuple<unsigned int, float>>::~BSTArrayConstIterator<BSTTuple<unsigned int, float>>();
template BSTArrayConstIterator<BSTTuple<float, TESForm *>>::~BSTArrayConstIterator<BSTTuple<float, TESForm *>>();
template BSTArrayIterator<BSTTuple<unsigned int, float>>::~BSTArrayIterator<BSTTuple<unsigned int, float>>();
template BSTOptional<BGSObjectInstanceT<TESObjectWEAP>>::~BSTOptional<BGSObjectInstanceT<TESObjectWEAP>>();
template Scaleform::Ptr<Scaleform::GFx::Movie>::~Ptr<Scaleform::GFx::Movie>();
template bool BSTArrayConstIterator<TESBoundObject const *>::operator!=(BSTArrayConstIterator<TESBoundObject const *> const &) const;
template bool BSTArrayConstIterator<BSTTuple<unsigned int, float>>::operator!=(BSTArrayConstIterator<BSTTuple<unsigned int, float>> const &) const;
template bool BSTArrayConstIterator<BSTTuple<float, TESForm *>>::operator!=(BSTArrayConstIterator<BSTTuple<float, TESForm *>> const &) const;
template TESBoundObject const *const & BSTArray<TESBoundObject const *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTTuple<float, TESForm *> & BSTArray<BSTTuple<float, TESForm *>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<float, TESForm *> const & BSTArray<BSTTuple<float, TESForm *>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template Scaleform::GFx::Movie * Scaleform::Ptr<Scaleform::GFx::Movie>::operator->() const;
template TESBoundObject const *const & BSTArrayConstIterator<TESBoundObject const *>::operator*() const;
template BSTTuple<float, TESForm *> const & BSTArrayConstIterator<BSTTuple<float, TESForm *>>::operator*() const;
template BSTTuple<unsigned int, float> & BSTArrayIterator<BSTTuple<unsigned int, float>>::operator*() const;
template BSTArrayConstIterator<TESBoundObject const *> & BSTArrayConstIterator<TESBoundObject const *>::operator++();
template BSTArrayConstIterator<BSTTuple<float, TESForm *>> & BSTArrayConstIterator<BSTTuple<float, TESForm *>>::operator++();
template BSTArrayIterator<BSTTuple<unsigned int, float>> & BSTArrayIterator<BSTTuple<unsigned int, float>>::operator++();
template bool ArrayEqualFunctor<TESBoundObject const *, TESBoundObject const *>::operator()(TESBoundObject const *const &, TESBoundObject const *const &) const;
template unsigned int BSTArray<BSTTuple<float, TESForm *>, BSTArrayHeapAllocator>::Add(BSTTuple<float, TESForm *> const &);
template unsigned int BSTArray<BSTTuple<float, TESForm *>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTTuple<unsigned int, float>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator>::Clear(bool);
template void BSTOptional<BGSObjectInstanceT<TESObjectWEAP>>::ClearValue();
template void BSTArray<BSTTuple<float, TESForm *>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTOptional<BGSObjectInstanceT<TESObjectWEAP>>::Create(BGSObjectInstanceT<TESObjectWEAP> &&);
template void BSTArray<BSTTuple<unsigned int, float>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTOptional<BGSObjectInstanceT<TESObjectWEAP>>::DestructValue();
template bool BSTArray<BSTTuple<float, TESForm *>, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSTOptional<BGSObjectInstanceT<TESObjectWEAP>>::OnCreated();
template void BSTOptional<BGSObjectInstanceT<TESObjectWEAP>>::OnDestructed();
template void * BSTOptional<BGSObjectInstanceT<TESObjectWEAP>>::QBuffer();
template bool BSTOptional<BGSObjectInstanceT<TESObjectWEAP>>::QHasValue() const;
template BGSObjectInstanceT<TESObjectWEAP> & BSTOptional<BGSObjectInstanceT<TESObjectWEAP>>::QValue();
template bool BSTArray<BSTTuple<float, TESForm *>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void BSTOptional<BGSObjectInstanceT<TESObjectWEAP>>::SetValue(BGSObjectInstanceT<TESObjectWEAP> &&);
template BSTArrayConstIterator<TESBoundObject const *> BSTArray<TESBoundObject const *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSTTuple<unsigned int, float>> BSTArray<BSTTuple<unsigned int, float>, BSScrapArrayAllocator>::begin();
template BSTArrayConstIterator<BSTTuple<float, TESForm *>> BSTArray<BSTTuple<float, TESForm *>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<TESBoundObject const *> BSTArray<TESBoundObject const *, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<BSTTuple<unsigned int, float>> BSTArray<BSTTuple<unsigned int, float>, BSScrapArrayAllocator>::end();
template BSTArrayConstIterator<BSTTuple<float, TESForm *>> BSTArray<BSTTuple<float, TESForm *>, BSTArrayHeapAllocator>::end() const;

// The inline functions and templates of headers that the original's compiler wrote out for EnchantmentItem.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) EnchantmentItem;
namespace BGSMod { namespace Property { class __declspec(dllexport) Mod; } }
class __declspec(dllexport) EffectSetting;
class __declspec(dllexport) EffectItem;
class __declspec(dllexport) MagicItem;
class __declspec(dllexport) ActorValue;
class __declspec(dllexport) TESObjectWEAP;

#include <new>
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsbasicstreamer.h"
#include "shared/ai/actorvalue.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/effectsetting.h"
#include "shared/magic/enchantmentitem.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/objects/bgsmod_property.h"
#include "shared/tesforms/objects/tesobjectdef.h"
#include "shared/tesforms/objects/tesobjectweap.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSStreamer::BaseT<BSStreamer::ScrapAllocator> const & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator>><MagicSystem::CastingType>(MagicSystem::CastingType &) const;
template BSStreamer::BaseT<BSStreamer::ScrapAllocator> const & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator>><MagicSystem::Delivery>(MagicSystem::Delivery &) const;
template BSStreamer::BaseT<BSStreamer::ScrapAllocator> const & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator>><MagicSystem::SpellType>(MagicSystem::SpellType &) const;
template void BSTArray<EnchantmentItem *, BSTArrayHeapAllocator>::ConstructItems<EnchantmentItem *const &>(unsigned int, unsigned int, EnchantmentItem *const &);
template bool TESFile::GetChunkDataStructStream<EnchantmentItem::Data>(EnchantmentItem::Data &);
template bool TESForm::InitItemT<BGSListForm>(BGSListForm *&, unsigned int &);
template bool TESForm::InitItemT<BGSListForm>(BGSListForm *&, unsigned int &, TESForm *);
template bool TESForm::InitItemT<EnchantmentItem>(EnchantmentItem *&, unsigned int &);
template bool TESForm::InitItemT<EnchantmentItem>(EnchantmentItem *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<BGSListForm, TESForm::DefaultFormIDResolver<BGSListForm>>(BGSListForm *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<EnchantmentItem, TESForm::DefaultFormIDResolver<EnchantmentItem>>(EnchantmentItem *&, unsigned int &, TESForm *);
template unsigned int RemoveAllEqual<EnchantmentItem *, ArrayEqualFunctor<EnchantmentItem *, EnchantmentItem *>, BSTArrayHeapAllocator, EnchantmentItem *>(BSTArray<EnchantmentItem *, BSTArrayHeapAllocator> &, EnchantmentItem *const &, ArrayEqualFunctor<EnchantmentItem *, EnchantmentItem *> const &);
template unsigned int RemoveAllEqual<EnchantmentItem *, BSTArrayHeapAllocator, EnchantmentItem *>(BSTArray<EnchantmentItem *, BSTArrayHeapAllocator> &, EnchantmentItem *const &);
template BSTArrayConstIterator<EnchantmentItem *>::BSTArrayConstIterator(EnchantmentItem *const *);
template BSTArrayConstIterator<EnchantmentItem *>::BSTArrayConstIterator(BSTArrayConstIterator<EnchantmentItem *> const &);
template BSTArrayIterator<EnchantmentItem *>::BSTArrayIterator(EnchantmentItem **);
template BSTArrayIterator<EnchantmentItem *>::BSTArrayIterator(BSTArrayIterator<EnchantmentItem *> const &);
template ConcreteFormFactory<EnchantmentItem, 24>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<EnchantmentItem, 24, 16, 2>::ConcreteObjectFormFactory(char const *);
template BSTArrayConstIterator<EnchantmentItem *>::~BSTArrayConstIterator();
template BSTArrayIterator<EnchantmentItem *>::~BSTArrayIterator();
template ConcreteFormFactory<EnchantmentItem, 24>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<EnchantmentItem, 24, 16, 2>::~ConcreteObjectFormFactory();
template BSTArrayIterator<EnchantmentItem *> const & BSTArrayIterator<EnchantmentItem *>::operator=(BSTArrayIterator<EnchantmentItem *> const &);
template struct Emit<EnchantmentItem::Data & (EnchantmentItem::Data::*)(const EnchantmentItem::Data &), &EnchantmentItem::Data::operator=>;
template bool BSTArrayConstIterator<EnchantmentItem *>::operator!=(BSTArrayConstIterator<EnchantmentItem *> const &) const;
template EffectItem *const & BSTArray<EffectItem *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template EnchantmentItem *& BSTArrayIterator<EnchantmentItem *>::operator*() const;
template BSTArrayIterator<EnchantmentItem *> & BSTArrayIterator<EnchantmentItem *>::operator++();
template bool ArrayEqualFunctor<EnchantmentItem *, EnchantmentItem *>::operator()(EnchantmentItem *const &, EnchantmentItem *const &) const;
template BGSListForm * TESForm::DefaultFormIDResolver<BGSListForm>::operator()(unsigned int &);
template EnchantmentItem * TESForm::DefaultFormIDResolver<EnchantmentItem>::operator()(unsigned int &);
template unsigned int BSTArray<EnchantmentItem *, BSTArrayHeapAllocator>::Add(EnchantmentItem *const &);
template unsigned int BSTArray<EnchantmentItem *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<EnchantmentItem *, BSTArrayHeapAllocator>::Clear(bool);
template TESForm * ConcreteFormFactory<EnchantmentItem, 24>::Create();
template void BSTArray<EnchantmentItem *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template ENUM_FORM_ID ConcreteFormFactory<EnchantmentItem, 24>::GetFormID() const;
template char const * ConcreteFormFactory<EnchantmentItem, 24>::GetFormName() const;
template unsigned int BSTArray<EnchantmentItem *, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<EnchantmentItem *>);
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<EnchantmentItem, 24, 16, 2>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<EnchantmentItem, 24, 16, 2>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<EnchantmentItem, 24, 16, 2>::GetObjectType() const;
template struct Emit<void (EnchantmentItem::Data::*)(), &EnchantmentItem::Data::Initialize>;
template void BSTArray<EnchantmentItem *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template struct Emit<EnchantmentItem * (EnchantmentItem::Data::*)() const, &EnchantmentItem::Data::QBaseEnchantment>;
template struct Emit<MagicSystem::CastingType (EnchantmentItem::Data::*)() const, &EnchantmentItem::Data::QCastingType>;
template struct Emit<int (EnchantmentItem::Data::*)() const, &EnchantmentItem::Data::QChargeOverride>;
template struct Emit<float (EnchantmentItem::Data::*)() const, &EnchantmentItem::Data::QChargeTime>;
template struct Emit<MagicSystem::Delivery (EnchantmentItem::Data::*)() const, &EnchantmentItem::Data::QDelivery>;
template struct Emit<MagicSystem::SpellType (EnchantmentItem::Data::*)() const, &EnchantmentItem::Data::QSpellType>;
template struct Emit<BGSListForm * (EnchantmentItem::Data::*)() const, &EnchantmentItem::Data::QWornRestrictions>;
template void BSTArray<EnchantmentItem *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<EnchantmentItem *> BSTArray<EnchantmentItem *, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<EnchantmentItem *>);
template struct Emit<void (EnchantmentItem::Data::*)(EnchantmentItem *), &EnchantmentItem::Data::SetBaseEnchantment>;
template struct Emit<void (EnchantmentItem::Data::*)(MagicSystem::CastingType), &EnchantmentItem::Data::SetCastingType>;
template struct Emit<void (EnchantmentItem::Data::*)(MagicSystem::Delivery), &EnchantmentItem::Data::SetDelivery>;
template struct Emit<void (EnchantmentItem::Data::*)(BGSListForm *), &EnchantmentItem::Data::SetWornRestrictions>;
template BSTArrayIterator<EnchantmentItem *> BSTArray<EnchantmentItem *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<EnchantmentItem *> BSTArray<EnchantmentItem *, BSTArrayHeapAllocator>::end();

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) EnchantmentItem::Data(); }
#pragma inline_depth()

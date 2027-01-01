// The inline functions and templates of headers that the original's compiler wrote out for TESObjectARMO.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESObjectARMO;
class __declspec(dllexport) TESRace;
namespace BGSMod { namespace Filter { class __declspec(dllexport) Value; } }

#include <new>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bststatichashmap.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsbasicstreamer.h"
#include "shared/extradata/bgsobjectinstanceextra.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/bgsmod_container.h"
#include "shared/formcomponents/bgsmod_filter.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/magic/enchantmentitem.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/gameplay/bgsmaterialswap.h"
#include "shared/tesforms/objects/bgsmod_bridge.h"
#include "shared/tesforms/objects/bgsmod_property.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectarma.h"
#include "shared/tesforms/objects/tesobjectarmo.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSStreamer::BaseT<BSStreamer::StaticAllocator<88>> const & BSStreamer::BaseT<BSStreamer::StaticAllocator<88>>::operator>><unsigned short>(unsigned short &) const;
template BSStreamer::BaseT<BSStreamer::StaticAllocator<88>> const & BSStreamer::BaseT<BSStreamer::StaticAllocator<88>>::operator>><STAGGER_MAGNITUDE>(STAGGER_MAGNITUDE &) const;
template void BGSMod::Property::Mod::Apply<unsigned short>(unsigned short &, unsigned short const &, unsigned char) const;
template void BGSMod::Property::Mod::Apply<int>(int &, int const &, unsigned char) const;
template void BGSMod::Property::Mod::Apply<float>(float &, float const &, unsigned char) const;
template void BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>::ConstructItems<TESObjectARMO::ArmorAddon const &>(unsigned int, unsigned int, TESObjectARMO::ArmorAddon const &);
template void TESForm::CopyMember<TESObjectARMO>(TESObjectARMO *, TESObjectARMO *&);
template void TESForm::CopyMember<TESObjectARMO>(TESObjectARMO *, TESObjectARMO *&, TESForm *);
template bool BSTArray<BGSMaterialSwap *, BSTArrayHeapAllocator>::CopyTo<BGSMaterialSwap *, BSTArrayHeapAllocator>(BSTArray<BGSMaterialSwap *, BSTArrayHeapAllocator> &) const;
template bool BSTArray<EnchantmentItem *, BSTArrayHeapAllocator>::CopyTo<EnchantmentItem *, BSTArrayHeapAllocator>(BSTArray<EnchantmentItem *, BSTArrayHeapAllocator> &) const;
template bool TESFile::GetChunkDataStruct<TESObjectARMO::ARMOComponentLoad>(TESObjectARMO::ARMOComponentLoad &);
template bool TESForm::InitItemT<TESObjectARMO>(TESObjectARMO *&, unsigned int &);
template bool TESForm::InitItemT<TESObjectARMO>(TESObjectARMO *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<TESObjectARMO, TESForm::DefaultFormIDResolver<TESObjectARMO>>(TESObjectARMO *&, unsigned int &, TESForm *);
template TESObjectARMO::ArmorAddon && std::move<TESObjectARMO::ArmorAddon &>(TESObjectARMO::ArmorAddon &);
template BSTArray<BGSMaterialSwap *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<EnchantmentItem *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>::BSTArray();
template BSStreamer::BaseT<BSStreamer::StaticAllocator<88>>::BaseT(bool);
template BSStreamer::BasicStreamer<88>::BasicStreamer(bool);
template ConcreteBoundObjectFormFactory<TESObjectARMO, 29, 1, 1>::ConcreteBoundObjectFormFactory(char const *, BGSMod::Property::BridgeI const *);
template ConcreteFormFactory<TESObjectARMO, 29>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<TESObjectARMO, 29, 1, 1>::ConcreteObjectFormFactory(char const *);
template BSStreamer::StaticAllocator<88>::StaticAllocator();
template BGSMod::Property::Bridge<TESObjectARMO::InstanceData>::Entry::Entry(char const *, SettingT<GameSettingCollection> *, SettingT<GameSettingCollection> *, void (*)(TESObjectARMO::InstanceData &, BGSMod::Property::Mod const &, TESBoundObject const *, unsigned char), bool (*)(TESObjectARMO::InstanceData const &, BGSMod::Filter::Value &), bool);
template BSTArray<BGSMaterialSwap *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<EnchantmentItem *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>::~BSTArray();
template ConcreteBoundObjectFormFactory<TESObjectARMO, 29, 1, 1>::~ConcreteBoundObjectFormFactory();
template ConcreteFormFactory<TESObjectARMO, 29>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<TESObjectARMO, 29, 1, 1>::~ConcreteObjectFormFactory();
template bool BGSMod::Property::Bridge<TESObjectARMO::InstanceData>::Entry::operator==(char const *) const;
template BGSMaterialSwap *& BSTArray<BGSMaterialSwap *, BSTArrayHeapAllocator>::operator[](unsigned int);
template EnchantmentItem *& BSTArray<EnchantmentItem *, BSTArrayHeapAllocator>::operator[](unsigned int);
template TESObjectARMO::ArmorAddon & BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSMaterialSwap *const & BSTArrayConstIterator<BGSMaterialSwap *>::operator*() const;
template EnchantmentItem *const & BSTArrayConstIterator<EnchantmentItem *>::operator*() const;
template BSTArrayConstIterator<BGSMaterialSwap *> & BSTArrayConstIterator<BGSMaterialSwap *>::operator++();
template BSTArrayConstIterator<EnchantmentItem *> & BSTArrayConstIterator<EnchantmentItem *>::operator++();
template TESObjectARMO * TESForm::DefaultFormIDResolver<TESObjectARMO>::operator()(unsigned int &);
template void BGSMod::Property::Bridge<TESObjectARMO::InstanceData>::Entry::operator()(TESObjectARMO::InstanceData &, BGSMod::Property::Mod const &, TESBoundObject const *, unsigned char) const;
template bool BGSMod::Property::Bridge<TESObjectARMO::InstanceData>::Entry::operator()(TESObjectARMO::InstanceData const &, BGSMod::Filter::Value &) const;
template unsigned int BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>::Add(TESObjectARMO::ArmorAddon &&);
template unsigned int BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>::Add(TESObjectARMO::ArmorAddon const &);
template unsigned int BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>::AddUninitialized();
template void BGSMod::Property::Bridge<TESObjectARMO::InstanceData>::ApplyMods(void *, BGSObjectInstanceExtra const &, TESBoundObject const *) const;
template void BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSMaterialSwap *, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<EnchantmentItem *, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template TESForm * ConcreteFormFactory<TESObjectARMO, 29>::Create();
template void BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template TESObjectARMO::ArmorAddon const & BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template ENUM_FORM_ID ConcreteFormFactory<TESObjectARMO, 29>::GetFormID() const;
template char const * ConcreteFormFactory<TESObjectARMO, 29>::GetFormName() const;
template struct Emit<const BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator> * (TESObjectARMO::*)() const, &TESObjectARMO::GetModelArray>;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESObjectARMO, 29, 1, 1>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESObjectARMO, 29, 1, 1>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESObjectARMO, 29, 1, 1>::GetObjectType() const;
template BGSMod::Property::BridgeI const * ConcreteBoundObjectFormFactory<TESObjectARMO, 29, 1, 1>::GetPropertyBridge() const;
template char const * BGSMod::Property::Bridge<TESObjectARMO::InstanceData>::GetPropertyDisplayName(unsigned int) const;
template SettingT<GameSettingCollection> const * BGSMod::Property::Bridge<TESObjectARMO::InstanceData>::GetPropertyDisplayNameGS(unsigned int) const;
template float BGSMod::Property::Bridge<TESObjectARMO::InstanceData>::GetPropertyDisplayScale(unsigned int) const;
template bool BGSMod::Property::Bridge<TESObjectARMO::InstanceData>::GetPropertyHigherIsBad(unsigned int) const;
template char const * BGSMod::Property::Bridge<TESObjectARMO::InstanceData>::GetPropertyName(unsigned int) const;
template bool BGSMod::Property::Bridge<TESObjectARMO::InstanceData>::GetPropertyValue(unsigned int, TBO_InstanceData const &, BGSMod::Filter::Value &) const;
template char const * BGSMod::Property::Bridge<TESObjectARMO::InstanceData>::GetViewablePropertyName(unsigned int) const;
template void BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template unsigned int BSTArray<BGSMaterialSwap *, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned int BSTArray<EnchantmentItem *, BSTArrayHeapAllocator>::QAllocSize() const;
template struct Emit<TESObjectARMA * (TESObjectARMO::ArmorAddon::*)() const, &TESObjectARMO::ArmorAddon::QArmorAddon>;
template unsigned char const * BSStreamer::StaticAllocator<88>::QBuffer() const;
template char const * BGSMod::Property::Bridge<TESObjectARMO::InstanceData>::Entry::QDisplayName() const;
template SettingT<GameSettingCollection> const * BGSMod::Property::Bridge<TESObjectARMO::InstanceData>::Entry::QDisplayNameGS() const;
template float BGSMod::Property::Bridge<TESObjectARMO::InstanceData>::Entry::QDisplayScale() const;
template bool BGSMod::Property::Bridge<TESObjectARMO::InstanceData>::Entry::QHigherIsBad() const;
template struct Emit<unsigned short (TESObjectARMO::ArmorAddon::*)() const, &TESObjectARMO::ArmorAddon::QIndex>;
template unsigned int BSStreamer::StaticAllocator<88>::QMaxSize();
template char const * BGSMod::Property::Bridge<TESObjectARMO::InstanceData>::Entry::QName() const;
template void BSStreamer::BaseT<BSStreamer::StaticAllocator<88>>::Read(unsigned char *, unsigned int) const;
template void BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSStreamer::BaseT<BSStreamer::StaticAllocator<88>>::Reset();
template bool BSTArray<BGSMaterialSwap *, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<EnchantmentItem *, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template struct Emit<void (TESObjectARMO::ArmorAddon::*)(TESObjectARMA *), &TESObjectARMO::ArmorAddon::SetArmorAddon>;
template bool BSTArray<BGSMaterialSwap *, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<EnchantmentItem *, BSTArrayHeapAllocator>::SetSize(unsigned int);
template BSTArrayConstIterator<BGSMaterialSwap *> BSTArray<BGSMaterialSwap *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<EnchantmentItem *> BSTArray<EnchantmentItem *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BGSMaterialSwap *> BSTArray<BGSMaterialSwap *, BSTArrayHeapAllocator>::end() const;
template BSTArrayConstIterator<EnchantmentItem *> BSTArray<EnchantmentItem *, BSTArrayHeapAllocator>::end() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) TESObjectARMO::ARMOComponentLoad(); }
void EmitCall2(void *p, unsigned short a0, TESObjectARMA * a1) { ::new (p) TESObjectARMO::ArmorAddon(a0, a1); }
#pragma inline_depth()

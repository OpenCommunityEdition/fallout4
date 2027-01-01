// The inline functions and templates of headers that the original's compiler wrote out for EffectSetting.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESForm;
class __declspec(dllexport) BGSKeywordForm;
class __declspec(dllexport) BGSExplosion;
class __declspec(dllexport) BGSMenuDisplayObject;
class __declspec(dllexport) BGSProjectile;
class __declspec(dllexport) EffectSetting;
class __declspec(dllexport) BGSDualCastData;
class __declspec(dllexport) BGSReferenceEffect;
class __declspec(dllexport) BGSDamageType;

#include <new>
#include "bscore/bscoremath.h"
#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsbasicstreamer.h"
#include "shared/ai/actorvalue.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/bgsmenudisplayobject.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/magic/bgsdualcastdata.h"
#include "shared/magic/effectsetting.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/magic/spellitem.h"
#include "shared/tesforms/character/bgsperk.h"
#include "shared/tesforms/gameplay/bgsdamagetype.h"
#include "shared/tesforms/gameplay/bgsimpactdataset.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/objects/bgsartobject.h"
#include "shared/tesforms/objects/bgsexplosion.h"
#include "shared/tesforms/objects/bgsprojectile.h"
#include "shared/tesforms/objects/teseffectshader.h"
#include "shared/tesforms/objects/teslight.h"
#include "shared/tesforms/objects/tesobjectdef.h"
#include "shared/tesforms/world/bgsreferenceeffect.h"
#include "shared/tesforms/world/tesimagespacemodifier.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSStreamer::BaseT<BSStreamer::ScrapAllocator> const & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator>><MagicSystem::SoundID>(MagicSystem::SoundID &) const;
template unsigned int BSTArray<EffectSetting::SoundPair, BSTArrayHeapAllocator>::Add<MagicSystem::SoundID, BGSSoundDescriptorForm *>(MagicSystem::SoundID, BGSSoundDescriptorForm *);
template int BSAbs<int>(int);
template void BSTArray<EffectSetting::SoundPair, BSTArrayHeapAllocator>::ConstructItems<EffectSetting::SoundPair const &>(unsigned int, unsigned int, EffectSetting::SoundPair const &);
template void BSTArray<EffectSetting::SoundPair, BSTArrayHeapAllocator>::ConstructItems<MagicSystem::SoundID, BGSSoundDescriptorForm *>(unsigned int, unsigned int, MagicSystem::SoundID, BGSSoundDescriptorForm *);
template void TESForm::CopyMember<ActorValueInfo>(ActorValueInfo *, ActorValueInfo *&);
template void TESForm::CopyMember<ActorValueInfo>(ActorValueInfo *, ActorValueInfo *&, TESForm *);
template void TESForm::CopyMember<BGSArtObject>(BGSArtObject *, BGSArtObject *&);
template void TESForm::CopyMember<BGSArtObject>(BGSArtObject *, BGSArtObject *&, TESForm *);
template void TESForm::CopyMember<BGSDualCastData>(BGSDualCastData *, BGSDualCastData *&);
template void TESForm::CopyMember<BGSDualCastData>(BGSDualCastData *, BGSDualCastData *&, TESForm *);
template void TESForm::CopyMember<BGSExplosion>(BGSExplosion *, BGSExplosion *&);
template void TESForm::CopyMember<BGSExplosion>(BGSExplosion *, BGSExplosion *&, TESForm *);
template void TESForm::CopyMember<BGSImpactDataSet>(BGSImpactDataSet *, BGSImpactDataSet *&);
template void TESForm::CopyMember<BGSImpactDataSet>(BGSImpactDataSet *, BGSImpactDataSet *&, TESForm *);
template void TESForm::CopyMember<BGSPerk>(BGSPerk *, BGSPerk *&);
template void TESForm::CopyMember<BGSPerk>(BGSPerk *, BGSPerk *&, TESForm *);
template void TESForm::CopyMember<BGSProjectile>(BGSProjectile *, BGSProjectile *&);
template void TESForm::CopyMember<BGSProjectile>(BGSProjectile *, BGSProjectile *&, TESForm *);
template void TESForm::CopyMember<BGSReferenceEffect>(BGSReferenceEffect *, BGSReferenceEffect *&);
template void TESForm::CopyMember<BGSReferenceEffect>(BGSReferenceEffect *, BGSReferenceEffect *&, TESForm *);
template void TESForm::CopyMember<SpellItem>(SpellItem *, SpellItem *&);
template void TESForm::CopyMember<SpellItem>(SpellItem *, SpellItem *&, TESForm *);
template void TESForm::CopyMember<TESEffectShader>(TESEffectShader *, TESEffectShader *&);
template void TESForm::CopyMember<TESEffectShader>(TESEffectShader *, TESEffectShader *&, TESForm *);
template void TESForm::CopyMember<TESForm>(TESForm *, TESForm *&);
template void TESForm::CopyMember<TESForm>(TESForm *, TESForm *&, TESForm *);
template void TESForm::CopyMember<TESImageSpaceModifier>(TESImageSpaceModifier *, TESImageSpaceModifier *&);
template void TESForm::CopyMember<TESImageSpaceModifier>(TESImageSpaceModifier *, TESImageSpaceModifier *&, TESForm *);
template void TESForm::CopyMember<TESObjectLIGH>(TESObjectLIGH *, TESObjectLIGH *&);
template void TESForm::CopyMember<TESObjectLIGH>(TESObjectLIGH *, TESObjectLIGH *&, TESForm *);
template bool TESFile::GetChunkDataStruct<EffectSettingDataSaveStruct>(EffectSettingDataSaveStruct &);
template bool TESForm::InitItemT<ActorValueInfo>(ActorValueInfo *&, unsigned int &);
template bool TESForm::InitItemT<ActorValueInfo>(ActorValueInfo *&, unsigned int &, TESForm *);
template bool TESForm::InitItemT<BGSDualCastData>(BGSDualCastData *&, unsigned int &);
template bool TESForm::InitItemT<BGSDualCastData>(BGSDualCastData *&, unsigned int &, TESForm *);
template bool TESForm::InitItemT<BGSPerk>(BGSPerk *&, unsigned int &);
template bool TESForm::InitItemT<BGSPerk>(BGSPerk *&, unsigned int &, TESForm *);
template bool TESForm::InitItemT<BGSReferenceEffect>(BGSReferenceEffect *&, unsigned int &);
template bool TESForm::InitItemT<BGSReferenceEffect>(BGSReferenceEffect *&, unsigned int &, TESForm *);
template bool TESForm::InitItemT<TESForm>(TESForm *&, unsigned int &);
template bool TESForm::InitItemT<TESForm>(TESForm *&, unsigned int &, TESForm *);
template bool TESForm::InitItemT<TESImageSpaceModifier>(TESImageSpaceModifier *&, unsigned int &);
template bool TESForm::InitItemT<TESImageSpaceModifier>(TESImageSpaceModifier *&, unsigned int &, TESForm *);
template bool TESForm::InitItemT<TESObjectLIGH>(TESObjectLIGH *&, unsigned int &);
template bool TESForm::InitItemT<TESObjectLIGH>(TESObjectLIGH *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<ActorValueInfo, TESForm::DefaultFormIDResolver<ActorValueInfo>>(ActorValueInfo *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<BGSDualCastData, TESForm::DefaultFormIDResolver<BGSDualCastData>>(BGSDualCastData *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<BGSPerk, TESForm::DefaultFormIDResolver<BGSPerk>>(BGSPerk *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<BGSReferenceEffect, TESForm::DefaultFormIDResolver<BGSReferenceEffect>>(BGSReferenceEffect *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<TESForm, TESForm::DefaultFormIDResolver<TESForm>>(TESForm *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<TESImageSpaceModifier, TESForm::DefaultFormIDResolver<TESImageSpaceModifier>>(TESImageSpaceModifier *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<TESObjectLIGH, TESForm::DefaultFormIDResolver<TESObjectLIGH>>(TESObjectLIGH *&, unsigned int &, TESForm *);
template BSSimpleList<EffectSetting *>::BSSimpleList(EffectSetting *const &);
template BSSimpleList<EffectSetting *>::BSSimpleList();
template BSTArray<EffectSetting::SoundPair, BSTArrayHeapAllocator>::BSTArray();
template ConcreteFormFactory<EffectSetting, 21>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<EffectSetting, 21, 67, 2>::ConcreteObjectFormFactory(char const *);
template BSSimpleList<EffectSetting *>::~BSSimpleList();
template BSTArray<EffectSetting::SoundPair, BSTArrayHeapAllocator>::~BSTArray();
template ConcreteFormFactory<EffectSetting, 21>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<EffectSetting, 21, 67, 2>::~ConcreteObjectFormFactory();
template EffectSetting::SoundPair & BSTArray<EffectSetting::SoundPair, BSTArrayHeapAllocator>::operator[](unsigned int);
template EffectSetting::SoundPair const & BSTArray<EffectSetting::SoundPair, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template ActorValueInfo * TESForm::DefaultFormIDResolver<ActorValueInfo>::operator()(unsigned int &);
template BGSDualCastData * TESForm::DefaultFormIDResolver<BGSDualCastData>::operator()(unsigned int &);
template BGSPerk * TESForm::DefaultFormIDResolver<BGSPerk>::operator()(unsigned int &);
template BGSReferenceEffect * TESForm::DefaultFormIDResolver<BGSReferenceEffect>::operator()(unsigned int &);
template TESForm * TESForm::DefaultFormIDResolver<TESForm>::operator()(unsigned int &);
template TESImageSpaceModifier * TESForm::DefaultFormIDResolver<TESImageSpaceModifier>::operator()(unsigned int &);
template TESObjectLIGH * TESForm::DefaultFormIDResolver<TESObjectLIGH>::operator()(unsigned int &);
template unsigned int BSTArray<EffectSetting::SoundPair, BSTArrayHeapAllocator>::Add(EffectSetting::SoundPair const &);
template void BSSimpleList<EffectSetting *>::AddHead(EffectSetting *const &, BSSimpleList<EffectSetting *> * (*)(EffectSetting *, void *), void *);
template unsigned int BSTArray<EffectSetting::SoundPair, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<EffectSetting::SoundPair, BSTArrayHeapAllocator>::Clear(bool);
template TESForm * ConcreteFormFactory<EffectSetting, 21>::Create();
template void BSTArray<EffectSetting::SoundPair, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template ENUM_FORM_ID ConcreteFormFactory<EffectSetting, 21>::GetFormID() const;
template char const * ConcreteFormFactory<EffectSetting, 21>::GetFormName() const;
template EffectSetting *const & BSSimpleList<EffectSetting *>::GetItem() const;
template BSSimpleList<EffectSetting *> * BSSimpleList<EffectSetting *>::GetNext() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<EffectSetting, 21, 67, 2>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<EffectSetting, 21, 67, 2>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<EffectSetting, 21, 67, 2>::GetObjectType() const;
template unsigned int BSSimpleList<EffectSetting *>::ItemsInList() const;
template void BSTArray<EffectSetting::SoundPair, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template struct Emit<const BSSimpleList<EffectSetting *> & (EffectSetting::*)() const, &EffectSetting::QCounterEffects>;
template void BSTArray<EffectSetting::SoundPair, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSSimpleList<EffectSetting *>::RemoveAll(void (*)(BSSimpleList<EffectSetting *> *, void *), void *);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) EffectSetting::EffectSettingData(); }
void EmitCall2(void *p, MagicSystem::SoundID a0, BGSSoundDescriptorForm * a1) { ::new (p) EffectSetting::SoundPair(a0, a1); }
#pragma inline_depth()

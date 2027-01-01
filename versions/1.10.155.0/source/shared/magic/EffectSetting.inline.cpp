// The inline functions and templates of headers that the original's compiler wrote out for EffectSetting.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESForm;
class __declspec(dllexport) BGSKeywordForm;
class __declspec(dllexport) BGSMenuDisplayObject;
class __declspec(dllexport) BGSProjectile;
class __declspec(dllexport) BGSReferenceEffect;

#include "bssystem/bsbasicstreamer.h"
#include "shared/ai/actorvalue.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/bgsmenudisplayobject.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/bgsdualcastdata.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/tesforms/character/bgsperk.h"
#include "shared/tesforms/gameplay/bgsimpactdataset.h"
#include "shared/tesforms/objects/bgsprojectile.h"
#include "shared/tesforms/objects/teseffectshader.h"
#include "shared/tesforms/objects/teslight.h"
#include "shared/tesforms/world/bgsreferenceeffect.h"
#include "shared/tesforms/world/tesimagespacemodifier.h"

template BSStreamer::BaseT<BSStreamer::ScrapAllocator> const & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator>><MagicSystem::SoundID>(MagicSystem::SoundID &) const;
template int BSAbs<int>(int);
template void TESForm::CopyMember<ActorValueInfo>(ActorValueInfo *, ActorValueInfo *&);
template void TESForm::CopyMember<ActorValueInfo>(ActorValueInfo *, ActorValueInfo *&, TESForm *);
template void TESForm::CopyMember<BGSDualCastData>(BGSDualCastData *, BGSDualCastData *&);
template void TESForm::CopyMember<BGSDualCastData>(BGSDualCastData *, BGSDualCastData *&, TESForm *);
template void TESForm::CopyMember<BGSImpactDataSet>(BGSImpactDataSet *, BGSImpactDataSet *&);
template void TESForm::CopyMember<BGSImpactDataSet>(BGSImpactDataSet *, BGSImpactDataSet *&, TESForm *);
template void TESForm::CopyMember<BGSPerk>(BGSPerk *, BGSPerk *&);
template void TESForm::CopyMember<BGSPerk>(BGSPerk *, BGSPerk *&, TESForm *);
template void TESForm::CopyMember<BGSProjectile>(BGSProjectile *, BGSProjectile *&);
template void TESForm::CopyMember<BGSProjectile>(BGSProjectile *, BGSProjectile *&, TESForm *);
template void TESForm::CopyMember<BGSReferenceEffect>(BGSReferenceEffect *, BGSReferenceEffect *&);
template void TESForm::CopyMember<BGSReferenceEffect>(BGSReferenceEffect *, BGSReferenceEffect *&, TESForm *);
template void TESForm::CopyMember<TESEffectShader>(TESEffectShader *, TESEffectShader *&);
template void TESForm::CopyMember<TESEffectShader>(TESEffectShader *, TESEffectShader *&, TESForm *);
template void TESForm::CopyMember<TESForm>(TESForm *, TESForm *&);
template void TESForm::CopyMember<TESForm>(TESForm *, TESForm *&, TESForm *);
template void TESForm::CopyMember<TESImageSpaceModifier>(TESImageSpaceModifier *, TESImageSpaceModifier *&);
template void TESForm::CopyMember<TESImageSpaceModifier>(TESImageSpaceModifier *, TESImageSpaceModifier *&, TESForm *);
template void TESForm::CopyMember<TESObjectLIGH>(TESObjectLIGH *, TESObjectLIGH *&);
template void TESForm::CopyMember<TESObjectLIGH>(TESObjectLIGH *, TESObjectLIGH *&, TESForm *);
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
template ActorValueInfo * TESForm::DefaultFormIDResolver<ActorValueInfo>::operator()(unsigned int &);
template BGSDualCastData * TESForm::DefaultFormIDResolver<BGSDualCastData>::operator()(unsigned int &);
template BGSPerk * TESForm::DefaultFormIDResolver<BGSPerk>::operator()(unsigned int &);
template BGSReferenceEffect * TESForm::DefaultFormIDResolver<BGSReferenceEffect>::operator()(unsigned int &);
template TESForm * TESForm::DefaultFormIDResolver<TESForm>::operator()(unsigned int &);
template TESImageSpaceModifier * TESForm::DefaultFormIDResolver<TESImageSpaceModifier>::operator()(unsigned int &);
template TESObjectLIGH * TESForm::DefaultFormIDResolver<TESObjectLIGH>::operator()(unsigned int &);

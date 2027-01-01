#include "bsmain/xinisetting.h"
#include "sdk/facefx/fxsdk/inc/fxphonemeenum.h"
#include "shared/facegen/bsfacegendef.h"
#include "shared/misc/bgsgrassmanager.local.h"
#include "shared/misc/lipsynchanim.h"
#include "shared/misc/lipsynchanim.local.h"
#include "shared/tesforms/character/tesnpcdef.h"

namespace LIP_SYNC { extern const char *pFaceGenModifierText[2][17]; }

namespace LIP_SYNC {

const char *GetFaceGenModifierText(SEX aeSex, BS_FACEGEN_MODIFIER aeWhich) {
    return static_cast<unsigned int>(aeWhich) <= 16 ? pFaceGenModifierText[aeSex][aeWhich] : 0;
}

}  // namespace LIP_SYNC

namespace {

SettingT<INISettingCollection> fDialogueLookingExaggeration("fDialogueLookingExaggeration:Audio", 0.0f);
SettingT<INISettingCollection> fDialogueHeadPitchExaggeration("fDialogueHeadPitchExaggeration:Audio", 2.0f);
SettingT<INISettingCollection> fDialogueHeadRollExaggeration("fDialogueHeadRollExaggeration:Audio", 2.0f);
SettingT<INISettingCollection> fDialogueHeadYawExaggeration("fDialogueHeadYawExaggeration:Audio", 2.0f);
SettingT<INISettingCollection> bEnableLipLookup("bEnableLipLookup", true);

}  // namespace

namespace LipSynchAnimDB { namespace {

NameContext::~NameContext() {}

}}  // namespace LipSynchAnimDB

float LipSynchAnim::GetModifierValue(BS_FACEGEN_MODIFIER aeModifier) const {
    return (*ppModifiers)[aeModifier];
}

float LipSynchAnim::GetPhonemeValue(OC3Ent::Face::FxPhoneme aePhoneme) const {
    return (*ppPhonemes)[aePhoneme];
}

#include <float.h>
#include "bsaudio/bsisounddescriptor.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/gameplay/bgsautoweaponsounddef.h"
#include "shared/tesforms/gameplay/bgssounddescriptor.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#ifdef BETAVERSION
#include "sdk/jsoncpp/include/json/json.h"
#endif

BGSAutoWeaponSoundDef::BGSAutoWeaponSoundDef() : pBaseDescriptor(0) {}

BGSAutoWeaponSoundDef::~BGSAutoWeaponSoundDef() {}

#ifdef BETAVERSION
void BGSAutoWeaponSoundDef::SetFromJSON(const Json::Value &arValue) {}

void BGSAutoWeaponSoundDef::GetJSON(Json::Value &arValue) const {}
#endif

float BGSAutoWeaponSoundDef::DoGetMaxAudibleDistance() const {
    if (pBaseDescriptor)
        return pBaseDescriptor->GetMaxAudibleDistance();
    return FLT_MAX;
}

bool BGSAutoWeaponSoundDef::DoGetIsLoop() const {
    return pBaseDescriptor && pBaseDescriptor->GetIsLoop();
}

bool BGSAutoWeaponSoundDef::DoHasChildForm(const TESForm *apFormToLookFor, unsigned int auiRecursionLimit) const {
    return pBaseDescriptor && auiRecursionLimit != 0 && pBaseDescriptor->HasChildForm(apFormToLookFor, auiRecursionLimit - 1);
}

bool BGSAutoWeaponSoundDef::DoMultiResolve(BSScrapArray<BSISoundDescriptor::Resolution> &arResolutionA,
                                           BSISoundDescriptor::ExtraResolutionData *apData) const {
    arResolutionA.SetSize(1);
    bool bDoResolve = DoResolve(arResolutionA[0], 0.0f, apData);
    return bDoResolve;
}

bool BGSAutoWeaponSoundDef::DoAudibilityTest(float afDistance) const {
    BGSSoundDescriptorForm *container = pBaseDescriptor;
    if (container && container->AudibilityTest(afDistance))
        return true;
    return false;
}

bool BGSAutoWeaponSoundDef::DoGetMultiResolves() const {
    return false;
}

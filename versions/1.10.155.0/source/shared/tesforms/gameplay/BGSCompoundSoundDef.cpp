#include "bsaudio/bsisounddescriptor.h"
#include "bsaudio/bsisoundoutputmodel.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstset.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/gameplay/bgscompoundsounddef.h"
#include "shared/tesforms/gameplay/bgscompoundsounddef.local.h"
#include "shared/tesforms/gameplay/bgssounddescriptor.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#ifdef BETAVERSION
#include "sdk/jsoncpp/include/json/json.h"
#endif

namespace {

ResolveDescriptorFormsFunctor::ResolveDescriptorFormsFunctor(TESForm *apOwner) : pOwner(apOwner) {}

void ResolveDescriptorFormsFunctor::SwapResults(BSTSet<BGSSoundDescriptorForm *> &arkToSwapWith) { arkToSwapWith.Swap(kResolvedForms); }

AudibilityTestFunctor::AudibilityTestFunctor(float afDistance) : fDistance(afDistance), bAudible(false) {}

bool AudibilityTestFunctor::QAudible() const {
    return bAudible;
}

MaxAudibleDistanceFunctor::MaxAudibleDistanceFunctor() : fMaxDistance(0.0f) {}

float MaxAudibleDistanceFunctor::QMaxDistance() const {
    return fMaxDistance;
}

HasChildFormFunctor::HasChildFormFunctor(const TESForm *apFormToCheckFor, unsigned int auiRecurseLimit) :
                                         pFormToCheckFor(apFormToCheckFor), uiRecurseLimit(auiRecurseLimit), bFound(false) {}

bool HasChildFormFunctor::QHasChildForm() const {
    return bFound;
}

}  // namespace

BGSCompoundSoundDef::BGSCompoundSoundDef() {}

BGSCompoundSoundDef::~BGSCompoundSoundDef() {}

#ifdef BETAVERSION
void BGSCompoundSoundDef::SetFromJSON(const Json::Value &arValue) {}

void BGSCompoundSoundDef::GetJSON(Json::Value &arValue) const {}
#endif

bool BGSCompoundSoundDef::DoGetIsLoop() const {
    bool bisLoop = false;
    if (kChildDescriptors.QSize() != 0) {
        // The first one decides for all of them.
        kChildDescriptors.ForEach([&](const BGSSoundDescriptorForm *apDesc) -> BSContainer::ForEachResult {
            bisLoop = apDesc->GetIsLoop();
            return BSContainer::Stop;
        });
    }
    return bisLoop;
}

bool BGSCompoundSoundDef::DoGetMultiResolves() const {
    return true;
}

bool BGSCompoundSoundDef::DoResolve(BSISoundDescriptor::Resolution &arkResolution, float afDistance, BSISoundDescriptor::ExtraResolutionData *apData) const {
    bool bresolved = false;
    float fcurrMaxVol = 0.0f;
    kChildDescriptors.ForEach([&](const BGSSoundDescriptorForm *apDescriptor) -> BSContainer::ForEachResult {
        if (apDescriptor && apDescriptor->AudibilityTest(afDistance)) {
            BSISoundDescriptor::Resolution knewResolution;
            if (apDescriptor->Resolve(knewResolution, afDistance, apData) && knewResolution.pOutput) {
                const BSISoundOutputModel::BSIAttenuationCharacteristics *pattenuation = knewResolution.pOutput->GetAttenuation();
                float fvolume = pattenuation ? pattenuation->GetVolumeFromDistance(afDistance) : 1.0f;
                if (fvolume > fcurrMaxVol) {
                    fcurrMaxVol = fvolume;
                    bresolved = true;
                    knewResolution.CopyTo(arkResolution);
                }
            }
        }
        return BSContainer::Continue;
    });
    return bresolved;
}

bool BGSCompoundSoundDef::DoMultiResolve(BSScrapArray<BSISoundDescriptor::Resolution> &arResolutionA, BSISoundDescriptor::ExtraResolutionData *apData) const {
    bool bresult = false;
    kChildDescriptors.ForEach([&](BGSSoundDescriptorForm *apDesc) -> BSContainer::ForEachResult {
        BSISoundDescriptor::Resolution res;
        if (apDesc->Resolve(res, 0.0f, apData)) {
            unsigned int uiindex = arResolutionA.Add();
            res.CopyTo(arResolutionA[uiindex]);
            bresult = true;
        }
        return BSContainer::Continue;
    });
    return bresult;
}

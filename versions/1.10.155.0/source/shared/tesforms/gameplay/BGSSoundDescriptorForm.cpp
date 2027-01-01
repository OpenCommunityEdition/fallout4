#include "bsaudio/bsisounddescriptor.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstevent.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/gameplay/bgssounddescriptor.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.local.h"

namespace { extern AlternatesInitializer s_AltsIniter; }
namespace MainStatus { void RegisterForStageEvents(BSTEventSink<StageEvent> *); }
namespace BGSAudio { void RegisterSoundForm(const char *, TESForm *); }

void BGSSoundDescriptorForm::InitSDM() {
    MainStatus::RegisterForStageEvents(&s_AltsIniter);
}

ENUM_FORM_ID BGSSoundDescriptorForm::GetClassFormType() {
    return SNDR_ID;
}

BGSSoundDescriptorForm::~BGSSoundDescriptorForm() {
    BGSSoundDescriptorForm::ClearData();
}

bool BGSSoundDescriptorForm::DoResolve(BSISoundDescriptor::Resolution &arResolution, float afDistance,
    BSISoundDescriptor::ExtraResolutionData *apData) const {
    if (pImpl) {
        arResolution.uiSourceID = GetFormID();
        return pImpl->Resolve(arResolution, afDistance, apData);
    }
    return false;
}

bool BGSSoundDescriptorForm::DoMultiResolve(BSScrapArray<BSISoundDescriptor::Resolution> &arResolutionA,
    BSISoundDescriptor::ExtraResolutionData *apData) const {
    return pImpl && pImpl->MultiResolve(arResolutionA, apData);
}

bool BGSSoundDescriptorForm::DoAudibilityTest(float afDistance) const {
    return pImpl && pImpl->AudibilityTest(afDistance);
}

bool BGSSoundDescriptorForm::DoGetMultiResolves() const {
    return pImpl && pImpl->GetMultiResolves();
}

#ifndef BETAVERSION
bool BGSSoundDescriptorForm::SetFormEditorID(const char *apString) {
    BGSAudio::RegisterSoundForm(apString, this);
    return true;
}
#endif

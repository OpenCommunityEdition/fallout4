#include "bscore/bstevent.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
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

#ifndef BETAVERSION
bool BGSSoundDescriptorForm::SetFormEditorID(const char *apString) {
    BGSAudio::RegisterSoundForm(apString, this);
    return true;
}
#endif

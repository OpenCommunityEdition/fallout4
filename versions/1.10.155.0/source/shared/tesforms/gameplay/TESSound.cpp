#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/gameplay/tessound.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace BGSAudio { void RegisterSoundForm(const char *, TESForm *); }

TESSound::~TESSound() {}

void TESSound::InitializeData() {
    pDescriptor = 0;
    RepeatData.MinDelay = 0.0f;
    RepeatData.MaxDelay = 0.0f;
    RepeatData.Stackable = false;
}

void TESSound::UnClone3D(TESObjectREFR *apRequester) {
    ClearRequesterHandle(apRequester);
}

#ifndef BETAVERSION
bool TESSound::SetFormEditorID(const char *apString) {
    BGSAudio::RegisterSoundForm(apString, this);
    return true;
}
#endif

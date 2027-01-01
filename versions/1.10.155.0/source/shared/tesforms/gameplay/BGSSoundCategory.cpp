#include "bscore/bstevent.h"
#include "shared/tesforms/gameplay/bgssoundcategory.h"

namespace BGSSoundCategoryUtils { extern BSTEventSource<MenuCategoryVolumeChangedEvent> MenuVolChangedSrc; }

namespace BGSSoundCategoryUtils {

void AddRemoveVolumeChangedSink(BSTEventSink<MenuCategoryVolumeChangedEvent> *apSink, bool aAdd) {
    if (aAdd)
        MenuVolChangedSrc.RegisterSink(apSink);
    else
        MenuVolChangedSrc.UnregisterSink(apSink);
}

}  // namespace BGSSoundCategoryUtils

BGSSoundCategory::~BGSSoundCategory() {}

void BGSSoundCategory::InitializeData() {
    fFullyCompressedMult = 1.0f;
    fMinFrequencyMult = 0.1f;
    uiAppFlags = 0;
    pParentCategory = 0;
    pSliderCategory = 0;
    usStaticMult = 0xFFFF;
    usDefaultMenuValue = 0xFFFF;
}

void BGSSoundCategory::LoadVolumeFromSettings(float aSettingValue) {
    fVolumeMult = aSettingValue;
}

void BGSSoundCategory::SetCategoryFrequency(float afNewFreq) {
    fFrequencyMult = afNewFreq;
}

const char *BGSSoundCategory::GetDebugID() const {
    return GetFormEditorID();
}

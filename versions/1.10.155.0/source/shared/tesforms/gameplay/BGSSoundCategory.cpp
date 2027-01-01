#include "bscore/bstevent.h"
#include "shared/tesforms/gameplay/bgssoundcategory.h"
#ifdef BETAVERSION
#include "bssystem/bsfixedstring.h"
#endif

namespace BGSSoundCategoryUtils { extern BSTEventSource<MenuCategoryVolumeChangedEvent> MenuVolChangedSrc; }

namespace {

#ifdef BETAVERSION
BSFixedString staticMultTag("usStaticMultiplier");

BSFixedString muteSubTag("muteSub");
#endif

}  // namespace

namespace BGSSoundCategoryUtils {

BSTEventSource<BGSSoundCategoryUtils::MenuCategoryVolumeChangedEvent> MenuVolChangedSrc;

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

bool BGSSoundCategory::GetBlockSpeedChange() const {
    return ((uiAppFlags >> 2) & 1) != 0;
}

bool BGSSoundCategory::GetSkipOPMOverrides() const {
    return ((uiAppFlags >> 5) & 1) != 0;
}

bool BGSSoundCategory::CategoryPaused() const {
    unsigned short flags = usStateFlags;
    unsigned char a = flags >> 3;
    unsigned char b = flags >> 2;
    bool bpaused = a & 1 || b & 1;
    for (BGSSoundCategory *pparentCat = QParentCategory(); !bpaused && pparentCat; pparentCat = pparentCat->QParentCategory())
        bpaused = (static_cast<unsigned char>(pparentCat->usStateFlags) & 4) != 0;
    return bpaused;
}

const char *BGSSoundCategory::GetDebugID() const {
    return GetFormEditorID();
}

#include "bsmain/setting.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/gameplay/bgsreverbparameters.h"

namespace { extern SettingT<GameSettingCollection> uiReverbClassCount; }

namespace {

SettingT<GameSettingCollection> uiReverbClassCount("uiReverbClassCount", 6u);
SettingT<GameSettingCollection> sReverbClassNames("sReverbClassNames", "Default|Class A|Class B|Class C|Class D|Class E");

}  // namespace

unsigned int BGSReverbParameters::QReverbClassCount() {
    return uiReverbClassCount.UInt();
}

bool BGSReverbParameters::ReverbParams::operator==(const BGSReverbParameters::ReverbParams &arOther) {
    return usDecayTime == arOther.usDecayTime && usHFReference == arOther.usHFReference && cRoomFilter == arOther.cRoomFilter &&
        cRoomHFFilter == arOther.cRoomHFFilter && cReflections == arOther.cReflections && cReverb == arOther.cReverb &&
        ucDecayHFRatio == arOther.ucDecayHFRatio && ucReflectionDelay == arOther.ucReflectionDelay && ucReverbDelay == arOther.cReverb &&
        ucDiffusionPct == arOther.ucDiffusionPct && ucDensityPct == arOther.ucDensityPct;
}

BGSReverbParameters::~BGSReverbParameters() {}

void BGSReverbParameters::InitializeData() {
    Data.usDecayTime = 1250;
    Data.usHFReference = 800;
    Data.cRoomFilter = 100;
    Data.cRoomHFFilter = 100;
    Data.cReflections = 0;
    Data.cReverb = 0;
    Data.ucDecayHFRatio = 100;
    Data.ucReflectionDelay = 0;
    Data.ucReverbDelay = 0;
    Data.ucDiffusionPct = 100;
    Data.ucDensityPct = 100;
    uiReverbClass = 0;
}

int BGSReverbParameters::DoGetRoomLevel() const {
    return Data.cRoomFilter * 100;
}

int BGSReverbParameters::DoGetRoomHFLevel() const {
    return Data.cRoomHFFilter * 100;
}

float BGSReverbParameters::DoGetDecayTime() const {
    return static_cast<float>(Data.usDecayTime) * 0.001f;
}

float BGSReverbParameters::DoGetDecayHFRatio() const {
    return static_cast<float>(Data.ucDecayHFRatio) * 0.01f;
}

int BGSReverbParameters::DoGetReflectionLevel() const {
    return Data.cReflections * 100;
}

float BGSReverbParameters::DoGetReflectionDelay() const {
    return static_cast<float>(Data.ucReflectionDelay) * 0.0012f;
}

int BGSReverbParameters::DoGetReverbLevel() const {
    return Data.cReverb * 100;
}

float BGSReverbParameters::DoGetReverbDelay() const {
    return static_cast<float>(Data.ucReverbDelay) * 0.001f;
}

float BGSReverbParameters::DoGetDiffusion() const {
    return static_cast<float>(Data.ucDiffusionPct);
}

float BGSReverbParameters::DoGetDensity() const {
    return static_cast<float>(Data.ucDensityPct);
}

float BGSReverbParameters::DoGetHFReference() const {
    return static_cast<float>(Data.usHFReference);
}

#include "bsaudio/bsaudio.h"
#include "bsaudio/bsaudiolistener.h"
#include "bsaudio/bsireverbtype.h"
#include "bscore/bsstring.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

BSAudio::BSAudio() : pListener(0), uiOutputChannels(0), bInitialized(false) {}

BSAudio::~BSAudio() {}

bool BSAudio::Init() {
    bInitialized = true;
    return true;
}

void BSAudio::Shutdown() {
    bInitialized = false;
}

const NiPoint3 &BSAudio::GetListenerPosition() const {
    if (pListener)
        return pListener->GetPosition();
    return NiPoint3::INFINITY_POINT3;
}

const NiPoint3 &BSAudio::GetListenerFront() const {
    if (pListener)
        return pListener->GetFrontOrientation();
    return NiPoint3::UNIT_X;
}

const NiPoint3 &BSAudio::GetListenerTop() const {
    if (pListener)
        return pListener->GetTopOrientation();
    return NiPoint3::UNIT_Z;
}

void BSAudio::ApplyReverbType(unsigned char aucValue, const BSIReverbType *apIReverbType, unsigned __int64 aiValue) {}

void BSAudio::SetSpeedOfSound(float afValue) {}

void BSAudio::PostGameSoundUpdates() {}

void BSAudio::GetDeviceInfo(BSStringT<char, -1, DynamicMemoryManagementPol> &arStringT) {}

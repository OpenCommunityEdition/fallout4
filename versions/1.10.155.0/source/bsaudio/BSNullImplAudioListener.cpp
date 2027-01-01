#include "bsaudio/bsaudiolistener.h"
#include "bsaudio/bsnullimplaudiolistener.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

BSNullImplAudioListener::BSNullImplAudioListener() {}

void BSNullImplAudioListener::SetPosition(const NiPoint3 &arNewPosition) {
    ListenerPosition = arNewPosition;
}

void BSNullImplAudioListener::SetOrientation(const NiPoint3 &aFront, const NiPoint3 &aTop) {
    TopOrientation = aTop;
    FrontOrientation = aFront;
}

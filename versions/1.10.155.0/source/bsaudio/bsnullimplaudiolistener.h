#pragma once
#include "bsaudio/bsaudiolistener.h"

class NiPoint3;

class BSNullImplAudioListener : public BSAudioListener {
public:
    BSNullImplAudioListener();
    virtual void SetPosition(const NiPoint3 & arNewPosition);
    virtual void SetOrientation(const NiPoint3 & aFront, const NiPoint3 & aTop);
};

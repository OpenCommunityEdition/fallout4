#pragma once
#include "bsaudio/bsaudiolistener.h"
#include "sdk/directx/include/x3daudio.h"

class NiPoint3;

class BSXAudio2AudioListener : public BSAudioListener {
protected:
    void SetVelocity(const NiPoint3 & arVelocity);
public:
    BSXAudio2AudioListener();
    virtual ~BSXAudio2AudioListener();
    virtual void SetPosition(const NiPoint3 & arNewPosition);
    virtual void SetOrientation(const NiPoint3 & arFront, const NiPoint3 & arTop);
    X3DAUDIO_LISTENER * GetX3DHandle() { return &X3DListener; }
protected:
    X3DAUDIO_LISTENER X3DListener;  // 0x48
};

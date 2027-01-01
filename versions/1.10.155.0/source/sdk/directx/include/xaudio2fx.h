#pragma once
#include <math.h>
#include <windows.h>
#include <objbase.h>
#include "sdk/directx/include/xaudio2.h"

// As in the SDK: no padding in the structures of XAudio2
#pragma pack(push, 1)

struct XAUDIO2FX_REVERB_PARAMETERS {
    float WetDryMix;  // 0x0
    unsigned int ReflectionsDelay;  // 0x4
    unsigned char ReverbDelay;  // 0x8
    unsigned char RearDelay;  // 0x9
    unsigned char PositionLeft;  // 0xa
    unsigned char PositionRight;  // 0xb
    unsigned char PositionMatrixLeft;  // 0xc
    unsigned char PositionMatrixRight;  // 0xd
    unsigned char EarlyDiffusion;  // 0xe
    unsigned char LateDiffusion;  // 0xf
    unsigned char LowEQGain;  // 0x10
    unsigned char LowEQCutoff;  // 0x11
    unsigned char HighEQGain;  // 0x12
    unsigned char HighEQCutoff;  // 0x13
    float RoomFilterFreq;  // 0x14
    float RoomFilterMain;  // 0x18
    float RoomFilterHF;  // 0x1c
    float ReflectionsGain;  // 0x20
    float ReverbGain;  // 0x24
    float DecayTime;  // 0x28
    float Density;  // 0x2c
    float RoomSize;  // 0x30
};

struct XAUDIO2FX_REVERB_I3DL2_PARAMETERS {
    float WetDryMix;  // 0x0
    int Room;  // 0x4
    int RoomHF;  // 0x8
    float RoomRolloffFactor;  // 0xc
    float DecayTime;  // 0x10
    float DecayHFRatio;  // 0x14
    int Reflections;  // 0x18
    float ReflectionsDelay;  // 0x1c
    int Reverb;  // 0x20
    float ReverbDelay;  // 0x24
    float Diffusion;  // 0x28
    float Density;  // 0x2c
    float HFReference;  // 0x30
};

class __declspec(uuid("6A93130E-1D53-41D1-A9CF-E758800BB179")) AudioReverb;
class __declspec(uuid("C4F82DD4-CB4E-4CE1-8BDB-EE32D4198269")) AudioReverb_Debug;

inline HRESULT XAudio2CreateReverb(IUnknown **ppApo, unsigned int Flags = 0) {
    return CoCreateInstance((Flags & XAUDIO2_DEBUG_ENGINE) ? __uuidof(AudioReverb_Debug) : __uuidof(AudioReverb), NULL, CLSCTX_INPROC_SERVER,
                            __uuidof(IUnknown), (void **)ppApo);
}

// The I3DL2 properties in those of the reverb. RoomRolloffFactor has no counterpart.
inline void ReverbConvertI3DL2ToNative(const XAUDIO2FX_REVERB_I3DL2_PARAMETERS *pI3DL2, XAUDIO2FX_REVERB_PARAMETERS *pNative) {
    float reflectionsDelay;
    float reverbDelay;

    pNative->RearDelay = 5;
    pNative->PositionLeft = 6;
    pNative->PositionRight = 6;
    pNative->PositionMatrixLeft = 27;
    pNative->PositionMatrixRight = 27;
    pNative->RoomSize = 100.0f;
    pNative->LowEQCutoff = 4;
    pNative->HighEQCutoff = 6;

    pNative->RoomFilterMain = (float)pI3DL2->Room / 100.0f;
    pNative->RoomFilterHF = (float)pI3DL2->RoomHF / 100.0f;

    if (pI3DL2->DecayHFRatio >= 1.0f) {
        int index = (int)(-4.0 * log10(pI3DL2->DecayHFRatio));
        if (index < -8)
            index = -8;
        pNative->LowEQGain = (unsigned char)((index < 0) ? index + 8 : 8);
        pNative->HighEQGain = 8;
        pNative->DecayTime = pI3DL2->DecayTime * pI3DL2->DecayHFRatio;
    } else {
        int index = (int)(4.0 * log10(pI3DL2->DecayHFRatio));
        if (index < -8)
            index = -8;
        pNative->LowEQGain = 8;
        pNative->HighEQGain = (unsigned char)((index < 0) ? index + 8 : 8);
        pNative->DecayTime = pI3DL2->DecayTime;
    }

    reflectionsDelay = pI3DL2->ReflectionsDelay * 1000.0f;
    if (reflectionsDelay >= 300)
        reflectionsDelay = (float)(300 - 1);
    else if (reflectionsDelay <= 1)
        reflectionsDelay = 1;
    pNative->ReflectionsDelay = (unsigned int)reflectionsDelay;

    reverbDelay = pI3DL2->ReverbDelay * 1000.0f;
    if (reverbDelay >= 85)
        reverbDelay = (float)(85 - 1);
    pNative->ReverbDelay = (unsigned char)reverbDelay;

    pNative->ReflectionsGain = pI3DL2->Reflections / 100.0f;
    pNative->ReverbGain = pI3DL2->Reverb / 100.0f;
    pNative->EarlyDiffusion = (unsigned char)(15.0f * pI3DL2->Diffusion / 100.0f);
    pNative->LateDiffusion = pNative->EarlyDiffusion;
    pNative->Density = pI3DL2->Density;
    pNative->RoomFilterFreq = pI3DL2->HFReference;
    pNative->WetDryMix = pI3DL2->WetDryMix;
}

#pragma pack(pop)

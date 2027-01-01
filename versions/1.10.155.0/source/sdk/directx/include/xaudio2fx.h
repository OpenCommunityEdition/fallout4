#pragma once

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

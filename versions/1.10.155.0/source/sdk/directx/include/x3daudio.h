#pragma once
#include "sdk/directx/include/d3d9types.h"

// As in the SDK: no padding in the structures of XAudio2
#pragma pack(push, 1)

struct X3DAUDIO_CONE;
struct X3DAUDIO_DISTANCE_CURVE;
struct X3DAUDIO_DISTANCE_CURVE_POINT;

struct X3DAUDIO_DISTANCE_CURVE_POINT {
    float Distance;  // 0x0
    float DSPSetting;  // 0x4
};

struct X3DAUDIO_DISTANCE_CURVE {
    X3DAUDIO_DISTANCE_CURVE_POINT * pPoints;  // 0x0
    unsigned int PointCount;  // 0x8
};

struct X3DAUDIO_CONE {
    float InnerAngle;  // 0x0
    float OuterAngle;  // 0x4
    float InnerVolume;  // 0x8
    float OuterVolume;  // 0xc
    float InnerLPF;  // 0x10
    float OuterLPF;  // 0x14
    float InnerReverb;  // 0x18
    float OuterReverb;  // 0x1c
};

struct X3DAUDIO_LISTENER {
    _D3DVECTOR OrientFront;  // 0x0
    _D3DVECTOR OrientTop;  // 0xc
    _D3DVECTOR Position;  // 0x18
    _D3DVECTOR Velocity;  // 0x24
    X3DAUDIO_CONE * pCone;  // 0x30
};

struct X3DAUDIO_EMITTER {
    X3DAUDIO_CONE * pCone;  // 0x0
    _D3DVECTOR OrientFront;  // 0x8
    _D3DVECTOR OrientTop;  // 0x14
    _D3DVECTOR Position;  // 0x20
    _D3DVECTOR Velocity;  // 0x2c
    float InnerRadius;  // 0x38
    float InnerRadiusAngle;  // 0x3c
    unsigned int ChannelCount;  // 0x40
    float ChannelRadius;  // 0x44
    float * pChannelAzimuths;  // 0x48
    X3DAUDIO_DISTANCE_CURVE * pVolumeCurve;  // 0x50
    X3DAUDIO_DISTANCE_CURVE * pLFECurve;  // 0x58
    X3DAUDIO_DISTANCE_CURVE * pLPFDirectCurve;  // 0x60
    X3DAUDIO_DISTANCE_CURVE * pLPFReverbCurve;  // 0x68
    X3DAUDIO_DISTANCE_CURVE * pReverbCurve;  // 0x70
    float CurveDistanceScaler;  // 0x78
    float DopplerScaler;  // 0x7c
};

struct X3DAUDIO_DSP_SETTINGS {
    float * pMatrixCoefficients;  // 0x0
    float * pDelayTimes;  // 0x8
    unsigned int SrcChannelCount;  // 0x10
    unsigned int DstChannelCount;  // 0x14
    float LPFDirectCoefficient;  // 0x18
    float LPFReverbCoefficient;  // 0x1c
    float ReverbLevel;  // 0x20
    float DopplerFactor;  // 0x24
    float EmitterToListenerAngle;  // 0x28
    float EmitterToListenerDistance;  // 0x2c
    float EmitterVelocityComponent;  // 0x30
    float ListenerVelocityComponent;  // 0x34
};

#pragma pack(pop)

#pragma once
#include "sdk/nvidia/include/gfsdk_common.h"

enum GFSDK_GodraysLib_Status {
    GFSDK_GodraysLib_Status_Ok,
    GFSDK_GodraysLib_Status_Fail = -1,
    GFSDK_GodraysLib_Status_Invalid_Version = -2,
    GFSDK_GodraysLib_Status_Invalid_Parameter = -3,
    GFSDK_GodraysLib_Status_Out_Of_Memory = -4,
    GFSDK_GodraysLib_Status_UnsupportedDevice = -5,
};

enum GFSDK_GodraysLib_ShadowMapFormat {
    GFSDK_GodraysLib_MapFormat_D16,
    GFSDK_GodraysLib_MapFormat_D32,
    GFSDK_GodraysLib_MapFormat_Max,
};

enum GFSDK_GodraysLib_BufferSize {
    GFSDK_GodraysLib_BufferSize_Full,
    GFSDK_GodraysLib_BufferSize_Half,
    GFSDK_GodraysLib_BufferSize_Quarter,
    GFSDK_GodraysLib_BufferSize_Max,
};

enum GFSDK_GodraysLib_Technique {
    GFSDK_GodraysLib_Technique_Polygonal,
    GFSDK_GodraysLib_Technique_Raymarching,
    GFSDK_GodraysLib_Technique_Max,
};

enum GFSDK_GodraysLib_ShadowMapType {
    GFSDK_GodraysLib_ShadowMapType_Simple,
    GFSDK_GodraysLib_ShadowMapType_2_Cascades,
    GFSDK_GodraysLib_ShadowMapType_3_Cascades,
    GFSDK_GodraysLib_ShadowMapType_4_Cascades,
    GFSDK_GodraysLib_ShadowMapType_Max,
    GFSDK_GodraysLib_ShadowMapType_Array_1_Cascade,
    GFSDK_GodraysLib_ShadowMapType_Array_2_Cascades,
    GFSDK_GodraysLib_ShadowMapType_Array_3_Cascades,
    GFSDK_GodraysLib_ShadowMapType_Array_4_Cascades,
};

enum GFSDK_GodraysLib_LightType {
    GFSDK_GodraysLib_LightType_Directional,
    GFSDK_GodraysLib_LightType_Spot,
    GFSDK_GodraysLib_LightType_Omni,
    GFSDK_GodraysLib_LightType_Max,
};

enum GFSDK_GodraysLib_AttenuationMode {
    GFSDK_GodraysLib_AttenuationMode_InversePolynomial,
    GFSDK_GodraysLib_AttenuationMode_Max,
};

enum GFSDK_GodraysLib_UpsampleQuality {
    GFSDK_GodraysLib_UpsampleQuality_Point,
    GFSDK_GodraysLib_UpsampleQuality_Bilinear,
    GFSDK_GodraysLib_UpsampleQuality_Bilateral,
    GFSDK_GodraysLib_UpsampleQuality_Max,
};

struct GFSDK_GodraysLib_ShadowMapCascadeDesc {
    unsigned int uOffsetX;  // 0x0
    unsigned int uOffsetY;  // 0x4
    unsigned int uWidth;  // 0x8
    unsigned int uHeight;  // 0xc
    gfsdk_float4x4 mViewProj;  // 0x10
    unsigned int mArrayIndex;  // 0x50
};

struct GFSDK_GodraysLib_ShadowMapDesc {
    GFSDK_GodraysLib_ShadowMapType eType;  // 0x0
    unsigned int uWidth;  // 0x4
    unsigned int uHeight;  // 0x8
    GFSDK_GodraysLib_ShadowMapCascadeDesc Cascades[4];  // 0xc
};

struct GFSDK_GodraysLib_ViewerDesc {
    gfsdk_float4x4 mProj;  // 0x0
    gfsdk_float4x4 mViewProj;  // 0x40
    gfsdk_float3 vViewPos;  // 0x80
    unsigned int uWidth;  // 0x8c
    unsigned int uHeight;  // 0x90
};

struct GFSDK_GodraysLib_LightDesc {
    GFSDK_GodraysLib_LightType eType;  // 0x0
    gfsdk_float4x4 mLightToWorld;  // 0x4
    gfsdk_float3 vIntensity;  // 0x44
    union {
        struct {
            gfsdk_float3 vDirection;
            float fLightToEyeDepth;
        } Directional;
        struct {
            gfsdk_float3 vDirection;
            gfsdk_float3 vPosition;
            float fFalloff_CosTheta;
            float fFalloff_Power;
            float fAttenuationFactors[4];
        } Spotlight;
        struct {
            gfsdk_float3 vPosition;
            float fAttenuationFactors[4];
        } Omni;
    };
};

struct GFSDK_GodraysLib_MediumDesc {
    gfsdk_float3 vAirScatter;  // 0x0
    gfsdk_float3 vFwdScatter;  // 0xc
    gfsdk_float3 vBackScatter;  // 0x18
    float fFwdScatterPhase;  // 0x24
    float fBackScatterPhase;  // 0x28
    gfsdk_float3 vAbsorption;  // 0x2c
};

struct GFSDK_GodraysLib_PostProcessDesc {
    gfsdk_float3 vFogLight;  // 0x0
    float vHazeIntensity;  // 0xc
    bool bDoFog;  // 0x10
    bool bIgnoreSkyFog;  // 0x11
    float fMultiScatter;  // 0x14
    float fTemporalFactor;  // 0x18
    float fFilterThreshold;  // 0x1c
    gfsdk_float4x4 mUnjitteredViewProj;  // 0x20
};

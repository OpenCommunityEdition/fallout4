#include "bsshader/shaders/bsdfprepassshadercommon.h"

namespace BSDFPrePassShaderVertexConstants {
enum {
    VC_WorldViewProj,
    VC_World,
    VC_PreviousWorld,
    VC_WorldView,
    VC_ViewProj,
    VC_TexcoordOffset,
    VC_HighDetailRange,
    VC_TreeParams,
    VC_DisplacementData,
    VC_DismemberHitLoc,
    VC_DismemberHitDir,
    VC_DismemberNormal,
    VC_DismemberBinormal,
    VC_DismemberTangent,
    VC_DismemberAdjustedHitLoc,
    VC_ScaleMask,
    VC_WindVector,
    VC_WindVectorEx,
    VC_AlphaParam,
    VC_AdditionalParam,
    VC_LandLODParamsVS,
    VC_BoneTintIndices,
    VC_VertexAttribOffsets1,
    VC_VertexAttribOffsets2,
    VC_ActorCollision,
    VC_ClipVolume,
    VC_Bones,
    VC_PreviousBones,
};
}
namespace BSDFPrePassShaderPixelConstants {
enum {
    PC_AlphaTestRef,
    PC_SpecularParam,
    PC_EmissiveColor,
    PC_AlphaScale,
    PC_TintColor,
    PC_WorldWetnessLevel,
    PC_WorldRainLevel,
    PC_SpecularParam2,
    PC_WetnessControl_Spec,
    PC_WetnessControl_Reflect,
    PC_WetnessControl_Spec1,
    PC_WetnessControl_Spec2,
    PC_WetnessControl_Spec3,
    PC_DismemberTransform,
    PC_MeatcuffBinormal,
    PC_MeatcuffTangent,
    PC_PipboyParams,
    PC_AdditionalAlphaMaskRef,
    PC_LandLODParamsPS,
    PC_BoneTintingTiming,
    PC_CubeMapIdxR_EnvmapScaleG,
};
}
namespace BSDFPrePassShaderSamplers {
enum {
    SAMPLER_Base,
    SAMPLER_Normal,
    SAMPLER_SmoothnessSpecMask,
    SAMPLER_Emissive,
    SAMPLER_Displacement = 7,
    SAMPLER_Wrinkle,
    SAMPLER_DismemberDiffuse,
    SAMPLER_DismemberNormal,
    SAMPLER_DismemberSpecular,
    SAMPLER_AdditionalAlphaMask,
    SAMPLER_LandscapeNoise,
    SAMPLER_Dissolve = 15,
};
}

namespace BSDFPrePassShaderVertexConstants {

const char * GetString(unsigned int auiIndex) {
    switch (auiIndex) {
    case VC_WorldViewProj:
        return "WorldViewProj";
    case VC_World:
        return "World";
    case VC_PreviousWorld:
        return "PreviousWorld";
    case VC_WorldView:
        return "WorldView";
    case VC_ViewProj:
        return "ViewProj";
    case VC_TexcoordOffset:
        return "TexcoordOffset";
    case VC_HighDetailRange:
        return "HighDetailRange";
    case VC_TreeParams:
        return "TreeParams";
    case VC_DisplacementData:
        return "DisplacementData";
    case VC_DismemberHitLoc:
        return "DismemberHitLoc";
    case VC_DismemberHitDir:
        return "DismemberHitDir";
    case VC_DismemberNormal:
        return "DismemberNormal";
    case VC_DismemberBinormal:
        return "DismemberBinormal";
    case VC_DismemberTangent:
        return "DismemberTangent";
    case VC_DismemberAdjustedHitLoc:
        return "DismemberAdjustedHitLoc";
    case VC_ScaleMask:
        return "ScaleMask";
    case VC_WindVector:
        return "WindVector";
    case VC_WindVectorEx:
        return "WindVectorEx";
    case VC_AlphaParam:
        return "AlphaParam";
    case VC_AdditionalParam:
        return "AdditionalParam";
    case VC_LandLODParamsVS:
        return "LandLODParamsVS";
    case VC_BoneTintIndices:
        return "BoneTintIndices";
    case VC_VertexAttribOffsets1:
        return "VertexAttribOffsets1";
    case VC_VertexAttribOffsets2:
        return "VertexAttribOffsets2";
    case VC_ClipVolume:
        return "ClipVolume";
    case VC_Bones:
        return "Bones";
    case VC_PreviousBones:
        return "PreviousBones";
    case VC_ActorCollision:
        return "ActorCollision";
    default:
        return "Add-your-constant-to-BSDFPrePassShaderVertexConstants::GetString()";
    }
}

unsigned int GetSize(unsigned int auiIndex) {
    switch (auiIndex) {
    case VC_WorldViewProj:
        return 4;
    case VC_World:
        return 4;
    case VC_PreviousWorld:
        return 4;
    case VC_WorldView:
        return 4;
    case VC_ViewProj:
        return 4;
    case VC_BoneTintIndices:
        return 4;
    case VC_ActorCollision:
        return 4;
    case VC_TexcoordOffset:
        return 1;
    case VC_HighDetailRange:
        return 1;
    case VC_TreeParams:
        return 1;
    case VC_DisplacementData:
        return 1;
    case VC_DismemberHitLoc:
        return 1;
    case VC_DismemberHitDir:
        return 1;
    case VC_DismemberNormal:
        return 1;
    case VC_DismemberBinormal:
        return 1;
    case VC_DismemberTangent:
        return 1;
    case VC_DismemberAdjustedHitLoc:
        return 1;
    case VC_ScaleMask:
        return 1;
    case VC_WindVector:
        return 1;
    case VC_WindVectorEx:
        return 1;
    case VC_AlphaParam:
        return 1;
    case VC_AdditionalParam:
        return 1;
    case VC_LandLODParamsVS:
        return 1;
    case VC_VertexAttribOffsets1:
        return 1;
    case VC_VertexAttribOffsets2:
        return 1;
    case VC_ClipVolume:
        return 2;
    case VC_Bones:
        return 0;
    case VC_PreviousBones:
        return 0;
    default:
        return 0;
    }
}

}  // namespace BSDFPrePassShaderVertexConstants

namespace BSDFPrePassShaderPixelConstants {

const char * GetString(unsigned int auiIndex) {
    switch (auiIndex) {
    case PC_AlphaTestRef:
        return "AlphaTestRef";
    case PC_SpecularParam:
        return "SpecularParam";
    case PC_EmissiveColor:
        return "EmissiveColor";
    case PC_AlphaScale:
        return "AlphaScale";
    case PC_TintColor:
        return "TintColor";
    case PC_WorldWetnessLevel:
        return "WorldWetnessLevel";
    case PC_WorldRainLevel:
        return "WorldRainLevel";
    case PC_SpecularParam2:
        return "SpecularParam2";
    case PC_WetnessControl_Spec:
        return "WetnessControl_Spec";
    case PC_WetnessControl_Reflect:
        return "WetnessControl_Reflect";
    case PC_WetnessControl_Spec1:
        return "WetnessControl_Spec1";
    case PC_WetnessControl_Spec2:
        return "WetnessControl_Spec2";
    case PC_WetnessControl_Spec3:
        return "WetnessControl_Spec3";
    case PC_DismemberTransform:
        return "DismemberTransform";
    case PC_MeatcuffBinormal:
        return "MeatcuffBinormal";
    case PC_MeatcuffTangent:
        return "MeatcuffTangent";
    case PC_AdditionalAlphaMaskRef:
        return "AdditionalAlphaMaskRef";
    case PC_PipboyParams:
        return "PipboyParams";
    case PC_LandLODParamsPS:
        return "LandLODParamsPS";
    case PC_BoneTintingTiming:
        return "BoneTintingTiming";
    case PC_CubeMapIdxR_EnvmapScaleG:
        return "CubeMapIdxR_EnvmapScaleG";
    default:
        return "Add-your-constant-to-BSDFPrePassShaderPixelConstants::GetString()";
    }
}

unsigned int GetSize(unsigned int auiIndex, unsigned int auiTechnique) {
    switch (auiIndex) {
    case PC_AlphaTestRef:
        return 1;
    case PC_SpecularParam:
        return 1;
    case PC_EmissiveColor:
        return 1;
    case PC_AlphaScale:
        return 1;
    case PC_TintColor:
        return 1;
    case PC_WorldWetnessLevel:
        return 1;
    case PC_WorldRainLevel:
        return 1;
    case PC_SpecularParam2:
        return 1;
    case PC_WetnessControl_Spec:
        return 1;
    case PC_WetnessControl_Reflect:
        return 1;
    case PC_WetnessControl_Spec1:
        return 1;
    case PC_WetnessControl_Spec2:
        return 1;
    case PC_WetnessControl_Spec3:
        return 1;
    case PC_MeatcuffBinormal:
        return 1;
    case PC_MeatcuffTangent:
        return 1;
    case PC_PipboyParams:
        return 1;
    case PC_AdditionalAlphaMaskRef:
        return 1;
    case PC_LandLODParamsPS:
        return 1;
    case PC_BoneTintingTiming:
        return 1;
    case PC_CubeMapIdxR_EnvmapScaleG:
        return 1;
    case PC_DismemberTransform:
        return 4;
    default:
        return 0;
    }
}

}  // namespace BSDFPrePassShaderPixelConstants

namespace BSDFPrePassShaderSamplers {

const char * GetString(unsigned int auiIndex) {
    switch (auiIndex) {
    case SAMPLER_Base:
        return "BaseSampler";
    case SAMPLER_Normal:
        return "NormalSampler";
    case SAMPLER_SmoothnessSpecMask:
        return "SmoothnessSpecMaskSampler";
    case SAMPLER_Emissive:
        return "EmissiveSampler";
    case SAMPLER_Displacement:
        return "DisplacementSampler";
    case SAMPLER_Wrinkle:
        return "WrinkleSampler";
    case SAMPLER_DismemberDiffuse:
        return "DismemberDiffuseSampler";
    case SAMPLER_DismemberNormal:
        return "DismemberNormalSampler";
    case SAMPLER_DismemberSpecular:
        return "DismemberSpecularSampler";
    case SAMPLER_AdditionalAlphaMask:
        return "AdditionalAlphaMaskSampler";
    case SAMPLER_LandscapeNoise:
        return "LandscapeNoiseSampler";
    case SAMPLER_Dissolve:
        return "DissolveSampler";
    default:
        return "Add-your-constant-to-BSDFPrePassShaderSamplers::GetString()";
    }
}

}  // namespace BSDFPrePassShaderSamplers

namespace BSDFPrePassShaderMacros {

unsigned int GetHullShaderID(unsigned int auiID) {
    unsigned int uiValue = (auiID & 0x10000) != 0 && (auiID & 0x800) != 0 ? auiID & ~0x10800 : auiID;
    if ((uiValue & 0x80000) == 0 && (uiValue & 0x100000) == 0)
        return 0;
    return uiValue;
}

unsigned int GetDomainShaderID(unsigned int auiID) {
    unsigned int uiValue = (auiID & 0x10000) != 0 && (auiID & 0x800) != 0 ? auiID & ~0x10800 : auiID;
    if ((uiValue & 0x80000) == 0 && (uiValue & 0x100000) == 0)
        return 0;
    return uiValue;
}

unsigned int GetPixelShaderID(unsigned int auiID) {
    return auiID & ~0x1018;
}

unsigned int GetShaderVersion() {
    return 0;
}

}  // namespace BSDFPrePassShaderMacros

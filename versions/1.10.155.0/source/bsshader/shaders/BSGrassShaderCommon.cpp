#include "bsgraphics/bsgraphicstypes.h"
#include "bsshader/shaders/bsgrassshadercommon.h"

namespace BSGrassShaderTechniques {
enum {
    TECHNIQUE_VertexL,
    TECHNIQUE_FlatL,
    TECHNIQUE_FlatL_Slope,
    TECHNIQUE_VertexL_Slope,
    TECHNIQUE_VertexL_Billboard,
    TECHNIQUE_FlatL_Billboard,
    TECHNIQUE_FlatL_Slope_Billboard,
    TECHNIQUE_VertexL_Slope_Billboard,
    TECHNIQUE_RenderDepth,
};
}
namespace BSGrassShaderVertexConstants {
enum {
    VC_WorldViewProj,
    VC_DirLightDirection,
    VC_DirLightColor,
    VC_AmbientColor,
    VC_ScaleMask,
    VC_WindVector,
    VC_WindVectorEx,
    VC_AlphaParam,
    VC_AdditionalParam,
    VC_FogParam,
    VC_FogNearColor,
    VC_FogFarColor,
    VC_EyeVector,
    VC_InstanceData,
};
}
namespace BSGrassShaderPixelConstants {
enum {
    PC_AlphaTestRef,
    PC_VPOSOffset,
};
}
namespace BSGrassShaderSamplers {
enum {
    SAMPLER_Base,
    SAMPLER_ShadowMask,
};
}

namespace BSGrassShaderTechniques {

const char * GetString(unsigned int auiIndex) {
    switch (auiIndex) {
    case TECHNIQUE_VertexL:
        return "VertexL";
    case TECHNIQUE_FlatL:
        return "FlatL";
    case TECHNIQUE_FlatL_Slope:
        return "FlatL_Slope";
    case TECHNIQUE_VertexL_Slope:
        return "VertexL_Slope";
    case TECHNIQUE_VertexL_Billboard:
        return "VertexL_Billboard";
    case TECHNIQUE_FlatL_Billboard:
        return "FlatL_Billboard";
    case TECHNIQUE_FlatL_Slope_Billboard:
        return "FlatL_Slope_Billboard";
    case TECHNIQUE_VertexL_Slope_Billboard:
        return "VertexL_Slope_Billboard";
    case TECHNIQUE_RenderDepth:
        return "RenderDepth";
    default:
        return "Add-your-constant-to-BSGrassShaderTechniques::GetString()";
    }
}

}  // namespace BSGrassShaderTechniques

namespace BSGrassShaderVertexConstants {

const char * GetString(unsigned int auiIndex) {
    switch (auiIndex) {
    case VC_DirLightDirection:
        return "DirLightDirection";
    case VC_DirLightColor:
        return "DirLightColor";
    case VC_AmbientColor:
        return "AmbientColor";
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
    case VC_WorldViewProj:
        return "WorldViewProj";
    case VC_FogParam:
        return "FogParam";
    case VC_FogNearColor:
        return "FogNearColor";
    case VC_FogFarColor:
        return "FogFarColor";
    case VC_EyeVector:
        return "EyeVector";
    case VC_InstanceData:
        return "InstanceData";
    default:
        return "Add-your-constant-to-BSGrassShaderVertexConstants::GetString()";
    }
}

unsigned int GetSize(unsigned int auiIndex) {
    switch (auiIndex) {
    case VC_DirLightDirection:
        return 1;
    case VC_DirLightColor:
        return 1;
    case VC_AmbientColor:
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
    case VC_FogParam:
        return 1;
    case VC_FogNearColor:
        return 1;
    case VC_FogFarColor:
        return 1;
    case VC_EyeVector:
        return 1;
    case VC_WorldViewProj:
        return 4;
    case VC_InstanceData:
        return 0xe4;
    default:
        return 0;
    }
}

}  // namespace BSGrassShaderVertexConstants

namespace BSGrassShaderPixelConstants {

const char * GetString(unsigned int auiIndex) {
    switch (auiIndex) {
    case PC_AlphaTestRef:
        return "AlphaTestRef";
    case PC_VPOSOffset:
        return "VPOSOffset";
    default:
        return "Add-your-constant-to-BSGrassShaderPixelConstants::GetString()";
    }
}

unsigned int GetSize(unsigned int auiValue, unsigned int auiValue2) {
    switch (auiValue) {
    case 0:
        return 1;
    case 1:
        return 1;
    }
    return 0;
}

}  // namespace BSGrassShaderPixelConstants

namespace BSGrassShaderSamplers {

const char * GetString(unsigned int auiIndex) {
    switch (auiIndex) {
    case SAMPLER_Base:
        return "BaseSampler";
    case SAMPLER_ShadowMask:
        return "ShadowMaskSampler";
    default:
        return "Add-your-constant-to-BSGrassShaderSamplers::GetString()";
    }
}

}  // namespace BSGrassShaderSamplers

GrassParam::GrassParam() {
    fWavePeriod = 1.0f;
    bVertexLighting = false;
    bUniformScaing = false;
    bFitToSlope = false;
    bWind = false;
    iGrassID = 0;
    fPositionRange = 0.0f;
    fHeightRange = 0.0f;
    fColorRange = 0.0f;
    pcGeomFilename = 0;
    fWaveOffsetRange = 0.0f;
}

namespace BSGrassShaderMacros {

BSGraphics::ShaderMacro *Get(unsigned int auiTechniqueID, BSGraphics::ShaderMacro *apMacros) {
    unsigned int uicurrentMacro = 0;
    switch (auiTechniqueID) {
    case 0:
        apMacros[uicurrentMacro].Name = "VERTLIT";
        apMacros[uicurrentMacro++].Definition = "";
        break;
    case 2:
        apMacros[uicurrentMacro].Name = "SLOPE";
        apMacros[uicurrentMacro++].Definition = "";
        break;
    case 3:
        apMacros[uicurrentMacro].Name = "VERTLIT";
        apMacros[uicurrentMacro++].Definition = "";
        apMacros[uicurrentMacro].Name = "SLOPE";
        apMacros[uicurrentMacro++].Definition = "";
        break;
    case 4:
        apMacros[uicurrentMacro].Name = "VERTLIT";
        apMacros[uicurrentMacro++].Definition = "";
        apMacros[uicurrentMacro].Name = "SLOPE";
        apMacros[uicurrentMacro++].Definition = "";
        apMacros[uicurrentMacro].Name = "BILLBOARD";
        apMacros[uicurrentMacro++].Definition = "";
        break;
    case 5:
        apMacros[uicurrentMacro].Name = "BILLBOARD";
        apMacros[uicurrentMacro++].Definition = "";
        break;
    case 6:
        apMacros[uicurrentMacro].Name = "SLOPE";
        apMacros[uicurrentMacro++].Definition = "";
        apMacros[uicurrentMacro].Name = "BILLBOARD";
        apMacros[uicurrentMacro++].Definition = "";
        break;
    case 7:
        apMacros[uicurrentMacro].Name = "VERTLIT";
        apMacros[uicurrentMacro++].Definition = "";
        apMacros[uicurrentMacro].Name = "SLOPE";
        apMacros[uicurrentMacro++].Definition = "";
        apMacros[uicurrentMacro].Name = "BILLBOARD";
        apMacros[uicurrentMacro++].Definition = "";
    case 8:
        apMacros[uicurrentMacro].Name = "RENDER_DEPTH";
        apMacros[uicurrentMacro++].Definition = "";
        break;
    }
    apMacros[uicurrentMacro].Set(0, 0);
    return apMacros;
}

unsigned int GetVertexShaderID(unsigned int auiID) {
    return auiID;
}

unsigned int GetPixelShaderID(unsigned int auiID) {
    return auiID;
}

unsigned int GetShaderVersion() {
    return 9;
}

}  // namespace BSGrassShaderMacros

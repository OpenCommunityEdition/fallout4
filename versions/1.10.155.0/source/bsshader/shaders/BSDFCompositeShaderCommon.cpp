#include "bsgraphics/bsgraphicstypes.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/shaders/bsdfcompositeshadercommon.h"

namespace DrawWorld { bool QTiledLighting(); }
namespace BSDFCompositeShaderVertexConstants {
enum {
    VC_World,
    VC_BufferStartIdx,
    VC_QuadTransform,
    VC_Bones,
};
}
namespace BSDFCompositeShaderPixelConstants {
enum {
    PC_VPOSOffset,
    PC_EnvmapScaleR_CubeMapIdxG,
    PC_SunDirection,
    PC_SunColor,
    PC_AlphaTestRef,
    PC_DynamicResolutionParams,
    PC_ParallaxOcclusion_ScaleR_MaxStepsG,
    PC_SSSSSParams,
    PC_WetnessControl_Reflect,
    PC_SSLRParams0,
    PC_SSLRParams1,
    PC_WorldWetnessLevel,
    PC_WorldRainLevel,
};
}

namespace BSDFCompositeShaderVertexConstants {

const char * GetString(unsigned int auiIndex) {
    switch (auiIndex) {
    case VC_QuadTransform:
        return "QuadTransform";
    case VC_World:
        return "World";
    case VC_BufferStartIdx:
        return "BufferStartIdx";
    case VC_Bones:
        return "Bones";
    default:
        return "Add-your-constant-to-BSDFCompositeShaderVertexConstants::GetString()";
    }
}

unsigned int GetSize(unsigned int auiIndex) {
    switch (auiIndex) {
    case 1:
        return 1;
    case 2:
        return 1;
    case 0:
        return 4;
    }
    return 0;
}

}  // namespace BSDFCompositeShaderVertexConstants

namespace BSDFCompositeShaderPixelConstants {

const char * GetString(unsigned int auiIndex) {
    switch (auiIndex) {
    case PC_VPOSOffset:
        return "VPOSOffset";
    case PC_SunColor:
        return "SunColor";
    case PC_SunDirection:
        return "SunDirection";
    case PC_AlphaTestRef:
        return "AlphaTestRef";
    case PC_EnvmapScaleR_CubeMapIdxG:
        return "EnvmapScaleR_CubeMapIdxG";
    case PC_DynamicResolutionParams:
        return "DynamicResolutionParams";
    case PC_ParallaxOcclusion_ScaleR_MaxStepsG:
        return "ParallaxOcclusion_ScaleR_MaxStepsG";
    case PC_SSSSSParams:
        return "SSSSSParams";
    case PC_WetnessControl_Reflect:
        return "WetnessControl_Reflect";
    case PC_SSLRParams0:
        return "SSLRParams0";
    case PC_SSLRParams1:
        return "SSLRParams1";
    case PC_WorldWetnessLevel:
        return "WorldWetnessLevel";
    case PC_WorldRainLevel:
        return "WorldRainLevel";
    default:
        return "Add-your-constant-to-BSDFLightShaderPixelConstants::GetString()";
    }
}

unsigned int GetSize(unsigned int auiIndex, unsigned int auiTechnique) {
    switch (auiIndex) {
    case 0:
        return 1;
    case 1:
        return 1;
    case 2:
        return 1;
    case 3:
        return 1;
    case 4:
        return 1;
    case 5:
        return 1;
    case 6:
        return 1;
    case 7:
        return 1;
    case 8:
        return 1;
    case 9:
        return 1;
    case 10:
        return 1;
    case 11:
        return 1;
    case 12:
        return 1;
    default:
        return 0;
    }
}

}  // namespace BSDFCompositeShaderPixelConstants

namespace BSDFCompositeShaderSamplers {

const char *GetString(unsigned int auiIndex) {
    switch (auiIndex) {
    case 0:
        return "DiffuseAlbedoSpecPowSampler";
    case 1:
        return "NormalSampler";
    case 2:
        return "SSREnvSampler";
    case 3:
        return "AmbientMatIDSampler";
    case 4:
        return "EmitSampler";
    case 5:
        return "LightSampler";
    case 6:
        return "SpecSampler";
    case 7:
        return "DepthSampler";
    case 8:
        return "EnvmapSampler";
    case 9:
        return "BaseSampler";
    case 10:
        return "MainCopySampler";
    case 11:
        return "DecalNormalSampler";
    case 12:
        return "DecalSpecSampler";
    case 13:
        return "SSRSampler";
    case 14:
        return "SSRBlendSampler";
    default:
        return "Add-your-constant-to-BSDFLightShaderSamplers::GetString()";
    }
}

}  // namespace BSDFCompositeShaderSamplers

namespace BSDFCompositeShaderMacros {

BSGraphics::ShaderMacro *Get(unsigned int auiTechniqueID, BSGraphics::ShaderMacro *apMacros) {
    unsigned int uicurrentMacro = 0;
    if (auiTechniqueID & 1) {
        uicurrentMacro = 1;
        apMacros->Set("TEXTURE", "");
    }
    if (auiTechniqueID & 8) {
        apMacros[uicurrentMacro].Set("BASE", "");
        ++uicurrentMacro;
    }
    if (auiTechniqueID & 0x10) {
        apMacros[uicurrentMacro].Set("GEOMETRY", "");
        ++uicurrentMacro;
    }
    if (auiTechniqueID & 0x20) {
        apMacros[uicurrentMacro].Set("ENVMAP", "");
        ++uicurrentMacro;
    }
    if (auiTechniqueID & 0x40) {
        apMacros[uicurrentMacro].Set("FOG", "");
        ++uicurrentMacro;
    }
    if (auiTechniqueID & 0x800) {
        apMacros[uicurrentMacro].Set("SSLR", "");
        ++uicurrentMacro;
    }
    if (auiTechniqueID & 0x80) {
        apMacros[uicurrentMacro].Set("SSSSS_FIRST_PASS", "");
        ++uicurrentMacro;
    }
    if (auiTechniqueID & 0x100) {
        apMacros[uicurrentMacro].Set("SSSSS_SECOND_PASS", "");
        ++uicurrentMacro;
    }
    if (auiTechniqueID & 0x10000) {
        apMacros[uicurrentMacro].Set("TILED_LIGHTS", "");
        ++uicurrentMacro;
    }
    if (auiTechniqueID & 0x1000) {
        apMacros[uicurrentMacro].Set("DECAL", "");
        ++uicurrentMacro;
    }
    if (auiTechniqueID & 0x2000) {
        apMacros[uicurrentMacro].Set("DECALPROJ_NORMAL", "");
        ++uicurrentMacro;
    }
    if (auiTechniqueID & 0x4000) {
        apMacros[uicurrentMacro].Set("DEBUG_SIMPLELIGHTING", "");
        ++uicurrentMacro;
    }
    if (auiTechniqueID & 0x20000) {
        apMacros[uicurrentMacro].Set("WETNESS", "");
        ++uicurrentMacro;
    }
    if (auiTechniqueID & 0x40000) {
        apMacros[uicurrentMacro].Set("PARALLAX_OCCLUSION_MAPPING", "");
        ++uicurrentMacro;
    }
    if (auiTechniqueID & 0x80000) {
        apMacros[uicurrentMacro].Set("PARALLAX_OCCLUSION_MAPPING_SHADOWS", "");
        ++uicurrentMacro;
    }
    if (auiTechniqueID & 0x100000) {
        apMacros[uicurrentMacro].Set("WRITE_ALPHA_MASK", "");
        ++uicurrentMacro;
    }
    if (auiTechniqueID & 0x8000) {
        apMacros[uicurrentMacro].Set("UNDERWATER", "");
        ++uicurrentMacro;
    }
    if (auiTechniqueID & 0x200) {
        apMacros[uicurrentMacro].Set("APPLY_AO", "");
        ++uicurrentMacro;
    }
    if (BSShaderManager::QState().bDeferredRGBEmit) {
        apMacros[uicurrentMacro].Set("RGBEMIT", "");
        ++uicurrentMacro;
    }
    if (BSShaderManager::QState().bDeferredRGBSpec) {
        apMacros[uicurrentMacro].Set("RGBSPEC", "");
        ++uicurrentMacro;
    }
    apMacros[uicurrentMacro].Set(0, 0);
    return apMacros;
}

unsigned int GetVertexShaderID(unsigned int auiID) {
    return auiID & ~0x1F8FEE;
}

unsigned int GetPixelShaderID(unsigned int auiID) {
    unsigned int uiValue = auiID & 0xFFFFFBE9;
    if (DrawWorld::QTiledLighting())
        uiValue |= 0x10000;
    else
        uiValue &= ~0x10000;
    return uiValue;
}

unsigned int GetShaderVersion() {
    return 0;
}

}  // namespace BSDFCompositeShaderMacros

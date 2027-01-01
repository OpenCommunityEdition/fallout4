#include "bsgraphics/bsgraphicstypes.h"

namespace BSSkyShaderTechniques {
enum {
    TECHNIQUE_SunOcclude,
    TECHNIQUE_BasicSky,
    TECHNIQUE_MoonAndStarsMask,
    TECHNIQUE_Stars,
    TECHNIQUE_Texture,
    TECHNIQUE_Clouds,
    TECHNIQUE_CloudsLerp,
    TECHNIQUE_CloudsFade,
    TECHNIQUE_SunGlare,
};
}
namespace BSSkyShaderVertexConstants {
enum {
    VC_WorldViewProj,
    VC_World,
    VC_BlendColor,
    VC_EyePosition,
    VC_TexCoordOff,
    VC_PreviousWorld,
};
}
namespace BSSkyShaderPixelConstants {
enum {
    PC_PParams,
};
}
namespace BSSkyShaderSamplers {
enum {
    SAMPLER_Base,
    SAMPLER_Blend,
    SAMPLER_NoiseGrad,
};
}

namespace BSSkyShaderTechniques {

const char * GetString(unsigned int auiIndex) {
    switch (auiIndex) {
    case TECHNIQUE_SunOcclude:
        return "SunOcclude";
    case TECHNIQUE_SunGlare:
        return "SunGlare";
    case TECHNIQUE_MoonAndStarsMask:
        return "MoonAndStarsMask";
    case TECHNIQUE_Stars:
        return "Stars";
    case TECHNIQUE_Clouds:
        return "Clouds";
    case TECHNIQUE_CloudsLerp:
        return "CloudsLerp";
    case TECHNIQUE_CloudsFade:
        return "CloudsFade";
    case TECHNIQUE_Texture:
        return "Texture";
    case TECHNIQUE_BasicSky:
        return "BasicSky";
    default:
        return "Add-your-constant-to-BSSkyShaderTechniques::GetString()";
    }
}

}  // namespace BSSkyShaderTechniques

namespace BSSkyShaderVertexConstants {

const char * GetString(unsigned int auiIndex) {
    switch (auiIndex) {
    case VC_WorldViewProj:
        return "WorldViewProj";
    case VC_World:
        return "World";
    case VC_BlendColor:
        return "BlendColor";
    case VC_EyePosition:
        return "EyePosition";
    case VC_TexCoordOff:
        return "TexCoordOff";
    case VC_PreviousWorld:
        return "PreviousWorld";
    default:
        return "Add-your-constant-to-BSSkyShaderVertexConstants::GetString()";
    }
}

unsigned int GetSize(unsigned int auiIndex) {
    switch (auiIndex) {
    case VC_WorldViewProj:
        return 4;
    case VC_World:
    case VC_BlendColor:
    case VC_PreviousWorld:
        return 3;
    case VC_EyePosition:
    case VC_TexCoordOff:
        return 1;
    default:
        return 0;
    }
}

}  // namespace BSSkyShaderVertexConstants

namespace BSSkyShaderPixelConstants {

const char * GetString(unsigned int auiIndex) {
    switch (auiIndex) {
    case PC_PParams:
        return "PParams";
    default:
        return "Add-your-constant-to-BSSkyShaderPixelConstants::GetString()";
    }
}

unsigned int GetSize(unsigned int auiValue, unsigned int auiValue2) {
    return auiValue == 0;
}

}  // namespace BSSkyShaderPixelConstants

namespace BSSkyShaderSamplers {

const char * GetString(unsigned int auiIndex) {
    switch (auiIndex) {
    case SAMPLER_Base:
        return "BaseSampler";
    case SAMPLER_Blend:
        return "BlendSampler";
    case SAMPLER_NoiseGrad:
        return "NoiseGradSampler";
    default:
        return "Add-your-constant-to-BSSkyShaderSamplers::GetString()";
    }
}

}  // namespace BSSkyShaderSamplers

namespace BSSkyShaderMacros {

BSGraphics::ShaderMacro *Get(unsigned int auiTechnique, BSGraphics::ShaderMacro *apMacros) {
    unsigned int uicount = 0;
    switch (auiTechnique) {
    case BSSkyShaderTechniques::TECHNIQUE_SunOcclude:
        apMacros[uicount++].Set("OCCLUSION", "");
        break;
    case BSSkyShaderTechniques::TECHNIQUE_SunGlare:
        apMacros[uicount++].Set("TEX", "");
        apMacros[uicount++].Set("DITHER", "");
        break;
    case BSSkyShaderTechniques::TECHNIQUE_MoonAndStarsMask:
        apMacros[uicount++].Set("TEX", "");
        apMacros[uicount++].Set("MOONMASK", "");
        break;
    case BSSkyShaderTechniques::TECHNIQUE_Stars:
        apMacros[uicount++].Set("HORIZFADE", "");
        break;
    case BSSkyShaderTechniques::TECHNIQUE_Clouds:
        apMacros[uicount++].Set("TEX", "");
        apMacros[uicount++].Set("CLOUDS", "");
        break;
    case BSSkyShaderTechniques::TECHNIQUE_CloudsLerp:
        apMacros[uicount++].Set("TEX", "");
        apMacros[uicount++].Set("CLOUDS", "");
        apMacros[uicount++].Set("TEXLERP", "");
        break;
    case BSSkyShaderTechniques::TECHNIQUE_CloudsFade:
        apMacros[uicount++].Set("TEX", "");
        apMacros[uicount++].Set("CLOUDS", "");
        apMacros[uicount++].Set("TEXFADE", "");
        break;
    case BSSkyShaderTechniques::TECHNIQUE_Texture:
        apMacros[uicount++].Set("TEX", "");
        break;
    case BSSkyShaderTechniques::TECHNIQUE_BasicSky:
        apMacros[uicount++].Set("DITHER", "");
        break;
    }
    apMacros[uicount].Set(nullptr, nullptr);
    return apMacros;
}

unsigned int GetVertexShaderID(unsigned int auiID) {
    return auiID;
}

unsigned int GetPixelShaderID(unsigned int auiID) {
    return auiID;
}

unsigned int GetShaderVersion() {
    return 15;
}

}  // namespace BSSkyShaderMacros

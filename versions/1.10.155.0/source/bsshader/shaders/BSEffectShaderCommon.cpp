#include "bsgraphics/bsgraphicstypes.h"

namespace BSEffectShaderVertexConstants {

const char *GetString(unsigned int auiIndex) {
    switch (auiIndex) {
    case 0:
        return "WorldViewProj";
    case 1:
        return "World";
    case 2:
        return "Bones";
    case 3:
        return "PreviousBones";
    case 4:
        return "EyePosition";
    case 5:
        return "FalloffData";
    case 6:
        return "SoftMaterialVSParams";
    case 7:
        return "TexcoordOffset";
    case 8:
        return "TexcoordOffsetMembrane";
    case 9:
        return "SubTexOffset";
    case 10:
        return "PosAdjust";
    case 11:
        return "MatProj";
    case 12:
        return "ScaleAdjust";
    case 13:
        return "EnvcubeParticleOffset_RotationOffset";
    case 14:
        return "EnvcubeCameraOffset_Alpha";
    case 15:
        return "EnvcubeSize";
    case 16:
        return "EnvcubeVelocity";
    case 17:
        return "EyeCenterLeft";
    case 18:
        return "EyeCenterRight";
    case 19:
        return "VertexAttribOffsets1";
    case 20:
        return "VertexAttribOffsets2";
    case 21:
        return "OcclusionWorldViewProj";
    default:
        return "Add-your-constant-to-BSXShaderVertexConstants::GetString()";
    }
}

unsigned int GetPerGeometryRegisterCount(unsigned int auiIndex) {
    switch (auiIndex) {
    case 0:
        return 4;
    case 21:
        return 4;
    case 4:
        return 1;
    case 10:
        return 1;
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
        return 1;
    case 1:
        return 3;
    case 11:
        return 3;
    default:
        return 0;
    }
}

}  // namespace BSEffectShaderVertexConstants

namespace BSEffectShaderPixelConstants {

const char *GetString(unsigned int auiIndex) {
    switch (auiIndex) {
    case 18:
        return "BaseColor";
    case 19:
        return "BaseColorScale";
    case 0:
        return "PropertyColor";
    case 1:
        return "AlphaTestRef";
    case 2:
        return "MembraneRimColor";
    case 3:
        return "MembraneVars";
    case 4:
        return "PLightPositionX";
    case 5:
        return "PLightPositionY";
    case 6:
        return "PLightPositionZ";
    case 7:
        return "PSpotDirX";
    case 8:
        return "PSpotDirY";
    case 9:
        return "PSpotDirZ";
    case 10:
        return "PSpotPower";
    case 11:
        return "PSpotAngle";
    case 12:
        return "PLightingRadiusInverseSquared";
    case 13:
        return "PLightColorR";
    case 14:
        return "PLightColorG";
    case 15:
        return "PLightColorB";
    case 16:
        return "DLightColor";
    case 17:
        return "CameraData";
    case 20:
        return "LightingInfluence";
    case 21:
        return "EnvmapScale";
    case 22:
        return "PipboyParams";
    case 23:
        return "UIMaskRectParams";
    case 24:
        return "UIMaskRects";
    case 25:
        return "UIMaskRectColors";
    case 26:
        return "OcclusionMapSize";
    default:
        return "Add-your-constant-to-BSXShaderPixelConstants::GetString()";
    }
}

unsigned int GetSize(unsigned int auiIndex, unsigned int) {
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
    case 13:
        return 1;
    case 14:
        return 1;
    case 15:
        return 1;
    case 16:
        return 1;
    case 22:
        return 1;
    case 23:
        return 1;
    case 24:
        return 16;
    case 25:
        return 16;
    case 26:
        return 0;
    default:
        return 0;
    }
}

}  // namespace BSEffectShaderPixelConstants

namespace BSEffectShaderSamplers {

const char *GetString(unsigned int auiIndex) {
    switch (auiIndex) {
    case 0:
        return "BaseSampler";
    case 1:
        return "NormalSampler";
    case 2:
        return "NoiseSampler";
    case 3:
        return "DepthSampler";
    case 4:
        return "GrayscaleSampler";
    case 5:
        return "EnvmapSampler";
    case 6:
        return "PipboyScreenSampler";
    case 7:
        return "EnvmapMaskSampler";
    case 8:
        return "OcclusionSampler";
    default:
        return "Add-your-constant-to-BSXShaderSamplers::GetString()";
    }
}

}  // namespace BSEffectShaderSamplers

namespace BSEffectShaderMacros {

BSGraphics::ShaderMacro *Get(unsigned int auiTechniqueID, BSGraphics::ShaderMacro *apMacros) {
    unsigned int uicurrentMacro = 0;
    if (auiTechniqueID & 1)
        apMacros[uicurrentMacro++].Set("VC", "");
    if (auiTechniqueID & 2)
        apMacros[uicurrentMacro++].Set("SKINNED", "");
    if (auiTechniqueID & 4)
        apMacros[uicurrentMacro++].Set("TEXTURE", "");
    if (auiTechniqueID & 8)
        apMacros[uicurrentMacro++].Set("INDEXED_TEXTURE", "");
    if (auiTechniqueID & 0x10)
        apMacros[uicurrentMacro++].Set("FALLOFF", "");
    if (auiTechniqueID & 0x200000)
        apMacros[uicurrentMacro++].Set("RGB_FALLOFF", "");
    if (auiTechniqueID & 0x20)
        apMacros[uicurrentMacro++].Set("ADDBLEND", "");
    if (auiTechniqueID & 0x40)
        apMacros[uicurrentMacro++].Set("MULTBLEND", "");
    if (auiTechniqueID & 0x80)
        apMacros[uicurrentMacro++].Set("PARTICLES", "");
    if (auiTechniqueID & 0x100)
        apMacros[uicurrentMacro++].Set("STRIP_PARTICLES", "");
    if (auiTechniqueID & 0x200)
        apMacros[uicurrentMacro++].Set("MEMBRANE", "");
    if (auiTechniqueID & 0x400)
        apMacros[uicurrentMacro++].Set("LIGHTING", "");
    if (auiTechniqueID & 0x800)
        apMacros[uicurrentMacro++].Set("PROJECTED_UV", "");
    if (auiTechniqueID & 0x1000)
        apMacros[uicurrentMacro++].Set("SOFT", "");
    if (auiTechniqueID & 0x2000)
        apMacros[uicurrentMacro++].Set("GRAYSCALE_TO_COLOR", "");
    if (auiTechniqueID & 0x4000)
        apMacros[uicurrentMacro++].Set("GRAYSCALE_TO_ALPHA", "");
    if (auiTechniqueID & 0x8000)
        apMacros[uicurrentMacro++].Set("IGNORE_TEX_ALPHA", "");
    if (auiTechniqueID & 0x10000)
        apMacros[uicurrentMacro++].Set("MULTBLEND_DECAL", "");
    if (auiTechniqueID & 0x20000)
        apMacros[uicurrentMacro++].Set("ALPHA_TEST", "");
    if (auiTechniqueID & 0x40000)
        apMacros[uicurrentMacro++].Set("SKY_OBJECT", "");
    if (auiTechniqueID & 0x80000)
        apMacros[uicurrentMacro++].Set("ENVMAP", "");
    if (auiTechniqueID & 0x100000)
        apMacros[uicurrentMacro++].Set("PIPBOY_SCREEN", "");
    if (auiTechniqueID & 0x400000)
        apMacros[uicurrentMacro++].Set("PARTICLE_DISTORTION", "");
    if (auiTechniqueID & 0x800000)
        apMacros[uicurrentMacro++].Set("NORMALS", "");
    if (auiTechniqueID & 0x1000000)
        apMacros[uicurrentMacro++].Set("ENVCUBE_RAIN", "");
    if (auiTechniqueID & 0x2000000)
        apMacros[uicurrentMacro++].Set("ENVCUBE_SNOW", "");
    if (auiTechniqueID & 0x4000000)
        apMacros[uicurrentMacro++].Set("EYE", "");
    if (auiTechniqueID & 0x8000000)
        apMacros[uicurrentMacro++].Set("UI_MASK_RECTS", "");
    if (auiTechniqueID & 0x10000000)
        apMacros[uicurrentMacro++].Set("DECAL", "");
    if (auiTechniqueID & 0x20000000)
        apMacros[uicurrentMacro++].Set("MERGE_INSTANCED", "");
    if (auiTechniqueID & 0x40000000)
        apMacros[uicurrentMacro++].Set("PREMULTIPLY_ALPHA", "");
    apMacros[uicurrentMacro].Set(0, 0);
    return apMacros;
}

unsigned int GetVertexShaderID(unsigned int auiID) {
    return auiID & ~0x4800E000;
}

unsigned int GetShaderVersion() {
    return 27;
}

}  // namespace BSEffectShaderMacros

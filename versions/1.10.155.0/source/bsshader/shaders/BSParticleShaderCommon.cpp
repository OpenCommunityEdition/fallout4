
namespace BSParticleShaderTechniques {

const char *GetString(unsigned int auiIndex) {
    switch (auiIndex) {
    case 0:
        return "Particles";
    case 1:
        return "ParticlesGryColor";
    case 2:
        return "ParticlesGryAlpha";
    case 3:
        return "ParticlesGryColorAlpha";
    case 4:
        return "EnvCubeSnow";
    case 5:
        return "EnvCubeRain";
    default:
        return "Add-your-constant-to-BSLightingShaderTechniques::GetString()";
    }
}

}  // namespace BSParticleShaderTechniques

namespace BSParticleShaderVertexConstants {

const char *GetString(unsigned int auiIndex) {
    switch (auiIndex) {
    case 0:
        return "WorldViewProj";
    case 1:
        return "fVars0";
    case 2:
        return "fVars1";
    case 3:
        return "fVars2";
    case 4:
        return "fVars3";
    case 5:
        return "fVars4";
    case 6:
        return "Color1";
    case 7:
        return "Color2";
    case 8:
        return "Color3";
    case 9:
        return "Velocity";
    case 10:
        return "Acceleration";
    case 11:
        return "ScaleAdjust";
    case 12:
        return "Wind";
    default:
        return "Add-your-constant-to-BSLightingShaderVertexConstants::GetString()";
    }
}

unsigned int GetSize(unsigned int auiIndex) {
    switch (auiIndex) {
    case 0:
        return 4;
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

}  // namespace BSParticleShaderVertexConstants

namespace BSParticleShaderPixelConstants {

const char *GetString(unsigned int auiIndex) {
    if (auiIndex != 0)
        return "Add-your-constant-to-BSLightingShaderPixelConstants::GetString()";
    return "ColorScale";
}

unsigned int GetSize(unsigned int auiValue, unsigned int auiValue2) {
    return auiValue == 0 ? 1 : 0;
}

}  // namespace BSParticleShaderPixelConstants

namespace BSParticleShaderSamplers {

const char *GetString(unsigned int auiIndex) {
    switch (auiIndex) {
    case 1:
        return "GrayscaleTexture";
    case 0:
        return "SourceTexture";
    }
    return "Add-your-constant-to-BSLightingShaderSamplers::GetString()";
}

}  // namespace BSParticleShaderSamplers

namespace BSParticleShaderMacros {

unsigned int GetPixelShaderID(unsigned int auiID) {
    return auiID;
}

unsigned int GetShaderVersion() {
    return 7;
}

}  // namespace BSParticleShaderMacros

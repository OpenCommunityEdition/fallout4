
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

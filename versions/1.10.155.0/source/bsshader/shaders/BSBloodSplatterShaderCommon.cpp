
namespace BSBloodSplatterShaderTechniques {

const char *GetString(unsigned int auiIndex) {
    switch (auiIndex) {
    case 1:
        return "Flare";
    case 0:
        return "Splatter";
    }
    return "Add-your-constant-to-BSLightingShaderTechniques::GetString()";
}

}  // namespace BSBloodSplatterShaderTechniques

namespace BSBloodSplatterShaderVertexConstants {

const char *GetString(unsigned int auiIndex) {
    switch (auiIndex) {
    case 2:
        return "Ctrl";
    case 1:
        return "LightLoc";
    case 0:
        return "WorldViewProj";
    }
    return "Add-your-constant-to-BSLightingShaderVertexConstants::GetString()";
}

}  // namespace BSBloodSplatterShaderVertexConstants

namespace BSBloodSplatterShaderPixelConstants {

const char *GetString(unsigned int auiIndex) {
    if (auiIndex != 0)
        return "Add-your-constant-to-BSLightingShaderPixelConstants::GetString()";
    return "Alpha";
}

unsigned int GetSize(unsigned int auiValue, unsigned int auiValue2) {
    return auiValue == 0 ? 1 : 0;
}

}  // namespace BSBloodSplatterShaderPixelConstants

namespace BSBloodSplatterShaderSamplers {

const char *GetString(unsigned int auiIndex) {
    switch (auiIndex) {
    case 3:
        return "FlareHDR";
    case 2:
        return "FlareColor";
    case 1:
        return "BloodAlpha";
    case 0:
        return "BloodColor";
    }
    return "Add-your-constant-to-BSLightingShaderSamplers::GetString()";
}

}  // namespace BSBloodSplatterShaderSamplers

namespace BSBloodSplatterShaderMacros {

unsigned int GetVertexShaderID(unsigned int auiID) {
    return auiID;
}

unsigned int GetPixelShaderID(unsigned int auiID) {
    return auiID;
}

unsigned int GetShaderVersion() {
    return 1;
}

}  // namespace BSBloodSplatterShaderMacros

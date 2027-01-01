
namespace BSDFLightShaderCommonFeatures {

unsigned int ConvertFilterSettingToFeature(unsigned int auiSetting) {
    if (auiSetting == 0)
        return 0;
    return 1 << auiSetting + 18;
}

}  // namespace BSDFLightShaderCommonFeatures

namespace BSDFLightShaderVertexConstants {

unsigned int GetSize(unsigned int auiIndex) {
    return auiIndex != 0 ? 0 : 4;
}

}  // namespace BSDFLightShaderVertexConstants

namespace BSDFLightShaderMacros {

unsigned int GetVertexShaderID(unsigned int auiID) {
    return 0;
}

unsigned int GetPixelShaderID(unsigned int auiID) {
    unsigned int uiValue = (auiID & 0x140) != 0 ? auiID & ~0x7FEDA80 : auiID;
    if ((uiValue & 0x4003A) == 0)
        return uiValue & ~0x3F80080;
    return uiValue;
}

unsigned int GetShaderVersion() {
    return 0;
}

}  // namespace BSDFLightShaderMacros


namespace BSSkyShaderPixelConstants {

unsigned int GetSize(unsigned int auiValue, unsigned int auiValue2) {
    return auiValue == 0;
}

}  // namespace BSSkyShaderPixelConstants

namespace BSSkyShaderMacros {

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

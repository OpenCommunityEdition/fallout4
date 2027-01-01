
namespace BSUtilityShaderMacros {

unsigned int GetVertexShaderID(unsigned int auiID) {
    return auiID & ~0x85A0020;
}

unsigned int GetShaderVersion() {
    return 37;
}

}  // namespace BSUtilityShaderMacros

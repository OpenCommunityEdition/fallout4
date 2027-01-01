
namespace BSEffectShaderMacros {

unsigned int GetVertexShaderID(unsigned int auiID) {
    return auiID & ~0x4800E000;
}

unsigned int GetShaderVersion() {
    return 27;
}

}  // namespace BSEffectShaderMacros

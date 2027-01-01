
namespace BSDFCompositeShaderVertexConstants {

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

namespace BSDFCompositeShaderMacros {

unsigned int GetVertexShaderID(unsigned int auiID) {
    return auiID & ~0x1F8FEE;
}

unsigned int GetShaderVersion() {
    return 0;
}

}  // namespace BSDFCompositeShaderMacros


namespace BSWaterShaderVertexConstants {

unsigned int GetPerGeometryRegisterCount(unsigned int auiIndex) {
    switch (auiIndex) {
    case 0:
        return 4;
    case 1:
        return 3;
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
    default:
        return 0;
    }
}

}  // namespace BSWaterShaderVertexConstants

namespace BSWaterShaderPixelConstants {

unsigned int GetSize(unsigned int auiIndex, unsigned int) {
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
    case 13:
        return 1;
    case 14:
        return 1;
    case 15:
        return 1;
    case 16:
        return 8;
    case 17:
        return 8;
    case 18:
        return 1;
    case 19:
        return 1;
    case 20:
        return 1;
    case 21:
        return 1;
    case 22:
        return 1;
    case 23:
        return 1;
    case 24:
        return 1;
    case 25:
        return 1;
    default:
        return 0;
    }
}

}  // namespace BSWaterShaderPixelConstants

namespace BSWaterShaderMacros {

unsigned int GetVertexShaderID(unsigned int auiID) {
    return auiID;
}

unsigned int GetShaderVersion() {
    return 26;
}

}  // namespace BSWaterShaderMacros

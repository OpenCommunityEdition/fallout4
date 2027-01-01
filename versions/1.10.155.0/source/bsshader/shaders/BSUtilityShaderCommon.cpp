#include "bscore/bsassert.h"

#undef BS_FILE
#define BS_FILE "Shaders\\BSUtilityShaderCommon.cpp"

namespace BSUtilityShaderVertexConstants {

unsigned int GetSize(unsigned int auiIndex) {
    switch (auiIndex) {
    case 0:
        return 4;
    case 1:
        return 0;
    case 2:
        return 1;
    case 3:
        return 0;
    case 4:
        return 0;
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
        return 0;
    case 11:
        return 1;
    case 12:
        return 1;
    case 13:
        return 2;
    }
    return 0;
}

}  // namespace BSUtilityShaderVertexConstants

namespace BSUtilityShaderPixelConstants {

unsigned int GetSize(unsigned int auiIndex, unsigned int auiTechnique) {
    switch (auiIndex) {
    case 0:
        return 1;
    case 2:
        return 1;
    case 3:
        return 4;
    case 4:
        return 1;
    case 5:
        return 1;
    case 6:
        return 1;
    case 7:
        return 1;
    case 8:
        return 0;
    default:
        return 0;
    }
}

}  // namespace BSUtilityShaderPixelConstants

namespace BSUtilityShaderMacros {

unsigned int GetVertexShaderID(unsigned int auiID) {
    unsigned int uiValue = auiID & ~0x85A0020;
    BSASSERT(270, (uiValue & 0x200000) == 0 || (static_cast<unsigned char>(uiValue) & 0x40) != 0 || (uiValue & 0x800000) != 0,
        "Invalid utility combination, combinedgeom shader without combined id");
    BSASSERT(275, (uiValue & 0x1000000) == 0 || (uiValue & 0x20000000) != 0 || (static_cast<unsigned char>(uiValue) & 8) != 0,
        "Invalid utility combination, vats_mask shader without normal or debug color");
    return uiValue;
}

unsigned int GetPixelShaderID(unsigned int auiID) {
    auiID &= ~0x4;
    if (auiID & 0x20000000)
        auiID &= ~0x8;
    auiID &= ~0x470;
    if (!(auiID & 0x800000 && auiID & 0x200000)) {
        auiID &= ~0x800000;
        return auiID;
    } else {
        auiID &= ~0xA00000;
        return auiID;
    }
}

unsigned int GetShaderVersion() {
    return 37;
}

}  // namespace BSUtilityShaderMacros

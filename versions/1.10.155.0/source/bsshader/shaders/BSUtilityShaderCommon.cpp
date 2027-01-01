#include "bscore/bsassert.h"

#undef BS_FILE
#define BS_FILE "Shaders\\BSUtilityShaderCommon.cpp"

namespace BSUtilityShaderMacros {

unsigned int GetVertexShaderID(unsigned int auiID) {
    unsigned int uiValue = auiID & ~0x85A0020;
    BSASSERT(270, (uiValue & 0x200000) == 0 || (static_cast<unsigned char>(uiValue) & 0x40) != 0 || (uiValue & 0x800000) != 0,
        "Invalid utility combination, combinedgeom shader without combined id");
    BSASSERT(275, (uiValue & 0x1000000) == 0 || (uiValue & 0x20000000) != 0 || (static_cast<unsigned char>(uiValue) & 8) != 0,
        "Invalid utility combination, vats_mask shader without normal or debug color");
    return uiValue;
}

unsigned int GetShaderVersion() {
    return 37;
}

}  // namespace BSUtilityShaderMacros

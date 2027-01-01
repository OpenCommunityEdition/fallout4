#include "bsgraphics/bsgraphicstypes.h"

namespace BSDistantTreeShaderVertexConstants {

unsigned int GetSize(unsigned int auiIndex) {
    switch (auiIndex) {
    case 1:
        return 4;
    case 2:
        return 1;
    case 3:
        return 1;
    case 4:
        return 1;
    case 5:
        return 1;
    case 0:
        return 150;
    }
    return 0;
}

}  // namespace BSDistantTreeShaderVertexConstants

namespace BSDistantTreeShaderMacros {

BSGraphics::ShaderMacro *Get(unsigned int auiTechniqueID, BSGraphics::ShaderMacro *apMacros) {
    unsigned int uicurrentMacro = 0;
    if (auiTechniqueID == 1) {
        uicurrentMacro = auiTechniqueID;
        apMacros->Set("RENDER_DEPTH", "");
    }
    apMacros[uicurrentMacro].Set(0, 0);
    return apMacros;
}

unsigned int GetVertexShaderID(unsigned int auiID) {
    return auiID;
}

unsigned int GetPixelShaderID(unsigned int auiID) {
    return auiID;
}

unsigned int GetShaderVersion() {
    return 7;
}

}  // namespace BSDistantTreeShaderMacros

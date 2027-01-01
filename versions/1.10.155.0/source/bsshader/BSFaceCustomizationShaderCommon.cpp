#include "bsgraphics/bsgraphicstypes.h"

namespace BSFaceCustomizationShaderVertexConstants {

unsigned int GetSize(unsigned int auiIndex) {
    switch (auiIndex) {
    case 1:
        return 1;
    case 0:
        return 4;
    }
    return 0;
}

}  // namespace BSFaceCustomizationShaderVertexConstants

namespace BSFaceCustomizationShaderPixelConstants {

const char *GetString(unsigned int auiIndex) {
    switch (auiIndex) {
    case 4:
        return "MapIndex";
    case 3:
        return "BlendMult";
    case 2:
        return "TintColors";
    case 1:
        return "TextureFlags";
    case 0:
        return "Params";
    }
    return "Add-your-constant-to-BSDFLightShaderPixelConstants::GetString()";
}

unsigned int GetSize(unsigned int auiIndex, unsigned int auiTechnique) {
    switch (auiIndex) {
    case 0:
        return 1;
    case 1:
        return 0;
    case 2:
        return 0;
    case 3:
        return 0;
    case 4:
        return 0;
    default:
        return 0;
    }
}

}  // namespace BSFaceCustomizationShaderPixelConstants

namespace BSFaceCustomizationShaderMacros {

BSGraphics::ShaderMacro *Get(unsigned int auiTechniqueID, BSGraphics::ShaderMacro *apMacros) {
    apMacros->Name = 0;
    apMacros->Definition = 0;
    return apMacros;
}

unsigned int GetVertexShaderID(unsigned int auiID) {
    return auiID;
}

unsigned int GetPixelShaderID(unsigned int auiID) {
    return auiID;
}

unsigned int GetShaderVersion() {
    return 0;
}

}  // namespace BSFaceCustomizationShaderMacros

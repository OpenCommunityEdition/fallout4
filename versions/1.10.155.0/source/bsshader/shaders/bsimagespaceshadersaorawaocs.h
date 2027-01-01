#pragma once
#include "bsshader/bsimagespacecomputeshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderSAORawAOCS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderSAORawAOCS();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "MOTION_VECTORS";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

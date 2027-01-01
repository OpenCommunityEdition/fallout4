#pragma once
#include "bsshader/bsimagespacecomputeshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderSAOBlurHCS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderSAOBlurHCS();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "AXIS_H";
        apMacros->Definition = "";
        apMacros[1].Name = "GRID_SIZE";
        apMacros[1].Definition = "972";
        apMacros[2].Name = 0;
        apMacros[2].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderSAOBlurVCS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderSAOBlurVCS();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "AXIS_V";
        apMacros->Definition = "";
        apMacros[1].Name = "GRID_SIZE";
        apMacros[1].Definition = "552";
        apMacros[2].Name = 0;
        apMacros[2].Definition = 0;
        return apMacros;
    }
};

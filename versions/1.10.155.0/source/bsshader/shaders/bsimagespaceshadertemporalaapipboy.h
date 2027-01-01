#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderTemporalAAPipboy : public BSImagespaceShader {
public:
    BSImagespaceShaderTemporalAAPipboy();
};

class BSImagespaceShaderTemporalAAPowerArmorPipboy : public BSImagespaceShader {
public:
    BSImagespaceShaderTemporalAAPowerArmorPipboy();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "POWERARMOR_PIPBOY";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

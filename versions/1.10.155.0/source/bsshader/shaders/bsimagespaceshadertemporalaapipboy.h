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
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

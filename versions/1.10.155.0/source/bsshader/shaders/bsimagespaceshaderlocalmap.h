#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderLocalMap : public BSImagespaceShader {
public:
    BSImagespaceShaderLocalMap();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderLocalMapCompanion : public BSImagespaceShader {
public:
    BSImagespaceShaderLocalMapCompanion();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

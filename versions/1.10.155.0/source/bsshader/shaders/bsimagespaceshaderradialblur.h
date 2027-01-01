#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderRadialBlur : public BSImagespaceShader {
public:
    BSImagespaceShaderRadialBlur();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderRadialBlurMedium : public BSImagespaceShader {
public:
    BSImagespaceShaderRadialBlurMedium();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderRadialBlurHigh : public BSImagespaceShader {
public:
    BSImagespaceShaderRadialBlurHigh();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

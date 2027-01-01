#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderNoiseScrollAndBlend : public BSImagespaceShader {
public:
    BSImagespaceShaderNoiseScrollAndBlend();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
    virtual void PreRender();
    virtual void PostRender();
};

class BSImagespaceShaderNoiseNormalmap : public BSImagespaceShader {
public:
    BSImagespaceShaderNoiseNormalmap();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
    virtual void PreRender();
    virtual void PostRender();
};

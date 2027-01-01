#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderAlphaBlend : public BSImagespaceShader {
public:
    BSImagespaceShaderAlphaBlend();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
    virtual void PreRender();
    virtual void PostRender();
};

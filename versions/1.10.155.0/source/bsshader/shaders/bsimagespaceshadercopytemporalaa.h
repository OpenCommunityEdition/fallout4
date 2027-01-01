#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderCopyTemporalAA : public BSImagespaceShader {
public:
    BSImagespaceShaderCopyTemporalAA();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro *);
};

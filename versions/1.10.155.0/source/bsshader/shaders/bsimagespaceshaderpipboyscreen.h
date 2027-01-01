#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderPipboyScreen : public BSImagespaceShader {
public:
    BSImagespaceShaderPipboyScreen();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

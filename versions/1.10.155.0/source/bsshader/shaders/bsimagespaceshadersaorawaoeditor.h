#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderSAORawAOEditor : public BSImagespaceShader {
public:
    BSImagespaceShaderSAORawAOEditor();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

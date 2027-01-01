#pragma once
#include "bsshader/bsimagespacecomputeshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderSAOCameraAndMipsZCS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderSAOCameraAndMipsZCS();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

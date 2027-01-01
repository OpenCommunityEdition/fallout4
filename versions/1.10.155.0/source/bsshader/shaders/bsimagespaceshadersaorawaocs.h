#pragma once
#include "bsshader/bsimagespacecomputeshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderSAORawAOCS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderSAORawAOCS();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

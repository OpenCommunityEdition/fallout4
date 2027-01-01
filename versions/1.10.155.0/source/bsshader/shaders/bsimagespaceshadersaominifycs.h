#pragma once
#include "bsshader/bsimagespacecomputeshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderSAOMinifyCS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderSAOMinifyCS() : BSImagespaceComputeShader("ISSAOMinifyCS") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderSAOMinifyCS";
        pFXFilename = "ISSAOMinifyCS";

        RESERVE_NAMES(PixelConstantNamesA, 1);

        TextureNamesA.Add("source");

        uiVersion = 1;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = 0;
        apMacros->Definition = 0;
        return apMacros;
    }
};

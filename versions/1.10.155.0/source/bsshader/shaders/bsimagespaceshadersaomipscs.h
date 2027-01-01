#pragma once
#include "bsshader/bsimagespacecomputeshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderSAOMipsZCS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderSAOMipsZCS() : BSImagespaceComputeShader("ISSAOMipsCS") {
        pTextures.SetSize(3);
        pTechniqueName = "BSImagespaceShaderSAOMipsCS";
        pFXFilename = "ISSAOMipsCS";

        RESERVE_NAMES(PixelConstantNamesA, 2);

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

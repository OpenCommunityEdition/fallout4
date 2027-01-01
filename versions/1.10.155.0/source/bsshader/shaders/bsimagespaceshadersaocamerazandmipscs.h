#pragma once
#include "bsshader/bsimagespacecomputeshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderSAOCameraAndMipsZCS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderSAOCameraAndMipsZCS() : BSImagespaceComputeShader("ISSAOCameraZAndMipsCS") {
        pTextures.SetSize(4);
        pTechniqueName = "BSImagespaceShaderSAOCameraZAndMipsCS";
        pFXFilename = "ISSAOCameraZAndMipsCS";

        RESERVE_NAMES(PixelConstantNamesA, 1);
        PixelConstantNamesA.Add("g_ClipInfos");

        TextureNamesA.Add("Depth");

        uiVersion = 1;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = 0;
        apMacros->Definition = 0;
        return apMacros;
    }
};

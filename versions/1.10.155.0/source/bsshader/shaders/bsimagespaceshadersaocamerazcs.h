#pragma once
#include "bsshader/bsimagespacecomputeshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderSAOCameraZCS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderSAOCameraZCS() : BSImagespaceComputeShader("ISSAOCameraZCS") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderSAOCameraZCS";
        pFXFilename = "ISSAOCameraZCS";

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

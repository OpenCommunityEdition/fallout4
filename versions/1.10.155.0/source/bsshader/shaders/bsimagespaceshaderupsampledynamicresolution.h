#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderUpsampleDynamicResolution : public BSImagespaceShader {
public:
    BSImagespaceShaderUpsampleDynamicResolution() : BSImagespaceShader("ISUpsampleDynamicResolution") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderUpsampleDynamicResolution";
        pFXFilename = "ISUpsampleDynamicResolution";

        RESERVE_NAMES(PixelConstantNamesA, 2);

        RESERVE_NAMES(VertexConstantNamesA, 1);

        PixelConstantNamesA.Add("g_UpsampleParameters");

        TextureNamesA.Add("source");

        ucMinTempRegisters = 4;
        uiVersion = 1;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = 0;
        apMacros->Definition = 0;
        return apMacros;
    }
};

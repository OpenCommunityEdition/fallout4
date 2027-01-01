#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderSAOMinify : public BSImagespaceShader {
public:
    BSImagespaceShaderSAOMinify() : BSImagespaceShader("ISSAOMinify") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderSAOMinify";
        pFXFilename = "ISSAOMinify";

        RESERVE_NAMES(PixelConstantNamesA, 1);
        PixelConstantNamesA.Add("g_RenderTargetResolution");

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

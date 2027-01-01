#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderFullScreenColor : public BSImagespaceShader {
public:
    BSImagespaceShaderFullScreenColor() : BSImagespaceShader("ISFullScreenColor") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderFullScreenColor";
        pFXFilename = "ISFullScreenColor";

        RESERVE_NAMES(PixelConstantNamesA, 1);
        PixelConstantNamesA.Add("FullScreenColor");

        TextureNamesA.Add("Image");

        uiVersion = 2;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = 0;
        apMacros->Definition = 0;
        return apMacros;
    }
};

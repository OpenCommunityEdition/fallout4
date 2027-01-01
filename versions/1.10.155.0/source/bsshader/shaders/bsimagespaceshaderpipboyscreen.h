#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderPipboyScreen : public BSImagespaceShader {
public:
    BSImagespaceShaderPipboyScreen() : BSImagespaceShader("ISPipboyScreen") {
        pTextures.SetSize(4);
        pTechniqueName = "BSImagespaceShaderPipboyScreen";
        pFXFilename = "ISPipboyScreen";

        RESERVE_NAMES(PixelConstantNamesA, 4);
        PixelConstantNamesA.Add("TexelSize");
        PixelConstantNamesA.Add("Params0");
        PixelConstantNamesA.Add("Params1");
        PixelConstantNamesA.Add("Color");

        TextureNamesA.Add("Image");
        TextureNamesA.Add("Scanlines");
        TextureNamesA.Add("VScan");

        ucMinTempRegisters = 13;
        uiVersion = 2;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = 0;
        apMacros->Definition = 0;
        return apMacros;
    }
};

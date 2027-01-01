#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderRadialBlur : public BSImagespaceShader {
public:
    BSImagespaceShaderRadialBlur() : BSImagespaceShader("ISRadialBlur") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderRadialBlur";
        pFXFilename = "ISRadialBlur";

        RESERVE_NAMES(PixelConstantNamesA, 2);
        PixelConstantNamesA.Add("Params");
        PixelConstantNamesA.Add("Center");

        TextureNamesA.Add("Image");

        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "NUM_STEPS";
        apMacros->Definition = "2";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderRadialBlurMedium : public BSImagespaceShader {
public:
    BSImagespaceShaderRadialBlurMedium() : BSImagespaceShader("ISRadialBlurMedium") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderRadialBlurMedium";
        pFXFilename = "ISRadialBlur";

        RESERVE_NAMES(PixelConstantNamesA, 2);
        PixelConstantNamesA.Add("Params");
        PixelConstantNamesA.Add("Center");

        TextureNamesA.Add("Image");

        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "NUM_STEPS";
        apMacros->Definition = "6";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderRadialBlurHigh : public BSImagespaceShader {
public:
    BSImagespaceShaderRadialBlurHigh() : BSImagespaceShader("ISRadialBlurHigh") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderRadialBlurHigh";
        pFXFilename = "ISRadialBlur";

        RESERVE_NAMES(PixelConstantNamesA, 2);
        PixelConstantNamesA.Add("Params");
        PixelConstantNamesA.Add("Center");

        TextureNamesA.Add("Image");

        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "NUM_STEPS";
        apMacros->Definition = "10";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderModMenuEffect : public BSImagespaceShader {
public:
    BSImagespaceShaderModMenuEffect() : BSImagespaceShader("ISModMenu") {
        pTextures.SetSize(5);
        pTechniqueName = "BSImagespaceShaderModMenuEffect";
        pFXFilename = "ISModMenu";

        RESERVE_NAMES(PixelConstantNamesA, 1);
        PixelConstantNamesA.Add("Color");
        PixelConstantNamesA.Add("HighlightColor");
        PixelConstantNamesA.Add("Params0");
        PixelConstantNamesA.Add("TexelSize");

        TextureNamesA.Add("Albedo");
        TextureNamesA.Add("Mask");
        TextureNamesA.Add("Normals");
        TextureNamesA.Add("Image");

        ucMinTempRegisters = 5;
        uiVersion = 5;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = 0;
        apMacros->Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderModMenuGlowComposite : public BSImagespaceShader {
public:
    BSImagespaceShaderModMenuGlowComposite() : BSImagespaceShader("ISModMenuGlow") {
        pTextures.SetSize(6);
        pTechniqueName = "BSImagespaceShaderModMenuGlowComposite";
        pFXFilename = "ISModMenuGlow";

        RESERVE_NAMES(PixelConstantNamesA, 1);
        PixelConstantNamesA.Add("Color");
        PixelConstantNamesA.Add("HighlightColor");
        PixelConstantNamesA.Add("Params0");
        PixelConstantNamesA.Add("TexelSize");

        TextureNamesA.Add("Albedo");
        TextureNamesA.Add("Mask");
        TextureNamesA.Add("Normals");
        TextureNamesA.Add("Image");
        TextureNamesA.Add("FX");

        ucMinTempRegisters = 5;
        uiVersion = 5;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = 0;
        apMacros->Definition = 0;
        return apMacros;
    }
};

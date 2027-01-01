#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderAlphaBlend : public BSImagespaceShader {
public:
    BSImagespaceShaderAlphaBlend() : BSImagespaceShader("ISAlphaBlend") {
        pTextures.SetSize(17);
        pTechniqueName = "BSImagespaceShaderAlphaBlend";
        pFXFilename = "ISAlphaBlend";

        RESERVE_NAMES(PixelConstantNamesA, 16);
        PixelConstantNamesA.Add("Color");
        PixelConstantNamesA.Add("Color[1]");
        PixelConstantNamesA.Add("Color[2]");
        PixelConstantNamesA.Add("Color[3]");
        PixelConstantNamesA.Add("Color[4]");
        PixelConstantNamesA.Add("Color[5]");
        PixelConstantNamesA.Add("Color[6]");
        PixelConstantNamesA.Add("Color[7]");
        PixelConstantNamesA.Add("Color[8]");
        PixelConstantNamesA.Add("Color[9]");
        PixelConstantNamesA.Add("Color[10]");
        PixelConstantNamesA.Add("Color[11]");
        PixelConstantNamesA.Add("Color[12]");
        PixelConstantNamesA.Add("Color[13]");
        PixelConstantNamesA.Add("Color[14]");
        PixelConstantNamesA.Add("Color[15]");

        TextureNamesA.Add("TintMask0");
        TextureNamesA.Add("TintMask1");
        TextureNamesA.Add("TintMask2");
        TextureNamesA.Add("TintMask3");
        TextureNamesA.Add("TintMask4");
        TextureNamesA.Add("TintMask5");
        TextureNamesA.Add("TintMask6");
        TextureNamesA.Add("TintMask7");
        TextureNamesA.Add("TintMask8");
        TextureNamesA.Add("TintMask9");
        TextureNamesA.Add("TintMask10");
        TextureNamesA.Add("TintMask11");
        TextureNamesA.Add("TintMask12");
        TextureNamesA.Add("TintMask13");
        TextureNamesA.Add("TintMask14");
        TextureNamesA.Add("TintMask15");

        uiVersion = 1;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = 0;
        apMacros->Definition = 0;
        return apMacros;
    }
    virtual void PreRender() {}
    virtual void PostRender() {}
};

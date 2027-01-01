#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderNoiseScrollAndBlend : public BSImagespaceShader {
public:
    BSImagespaceShaderNoiseScrollAndBlend() : BSImagespaceShader("ISNoiseScrollAndBlend") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderNoiseScrollAndBlend";
        pFXFilename = "ISNoise";

        RESERVE_NAMES(PixelConstantNamesA, 6);
        PixelConstantNamesA.Add("fTexScroll0");
        PixelConstantNamesA.Add("fTexScroll1");
        PixelConstantNamesA.Add("fTexScroll2");
        PixelConstantNamesA.Add("fNoiseScale");
        PixelConstantNamesA.Add("fTexScale");
        PixelConstantNamesA.Add("fAmplitude");

        TextureNamesA.Add("NoiseMap");

        ucMinTempRegisters = 17;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "SCROLL_AND_BLEND";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
    virtual void PreRender();
    virtual void PostRender();
};

class BSImagespaceShaderNoiseNormalmap : public BSImagespaceShader {
public:
    BSImagespaceShaderNoiseNormalmap() : BSImagespaceShader("ISNoiseNormalmap") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderNoiseNormalmap";
        pFXFilename = "ISNoise";

        RESERVE_NAMES(PixelConstantNamesA, 6);
        PixelConstantNamesA.Add("fTexScroll0");
        PixelConstantNamesA.Add("fTexScroll1");
        PixelConstantNamesA.Add("fTexScroll2");
        PixelConstantNamesA.Add("fNoiseScale");
        PixelConstantNamesA.Add("fTexScale");
        PixelConstantNamesA.Add("fAmplitude");

        TextureNamesA.Add("NoiseMap");

        ucMinTempRegisters = 13;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "NORMALMAP";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
    virtual void PreRender();
    virtual void PostRender();
};

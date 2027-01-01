#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderTemporalAAPipboy : public BSImagespaceShader {
public:
    BSImagespaceShaderTemporalAAPipboy() : BSImagespaceShader("ISTemporalAAPipboy") {
        pTextures.SetSize(7);
        pTechniqueName = "BSImagespaceShaderTemporalAAPipboy";
        pFXFilename = "ISTemporalAA";

        RESERVE_NAMES(PixelConstantNamesA, 7);
        PixelConstantNamesA.Add("InverseSize_MaxUV");
        PixelConstantNamesA.Add("UVOffset_SampleWeight8_Zero");
        PixelConstantNamesA.Add("SampleWeights0123");
        PixelConstantNamesA.Add("SampleWeights4567");
        PixelConstantNamesA.Add("LowFrequency_HighFrequency_Sharpen_Overlay");
        PixelConstantNamesA.Add("PreviousInverseSize_PreviousMaxUV");

        TextureNamesA.Add("source");
        TextureNamesA.Add("accumulationBuffer");
        TextureNamesA.Add("motionBuffer");
        TextureNamesA.Add("depthBuffer");
        TextureNamesA.Add("effectMask");

        ucMinTempRegisters = 4;
        uiVersion = 1;
        Initialize();
    }
};

class BSImagespaceShaderTemporalAAPowerArmorPipboy : public BSImagespaceShader {
public:
    BSImagespaceShaderTemporalAAPowerArmorPipboy() : BSImagespaceShader("ISTemporalAAPowerArmorPipboy") {
        pTextures.SetSize(7);
        pTechniqueName = "BSImagespaceShaderTemporalAAPowerArmorPipboy";
        pFXFilename = "ISTemporalAA";

        RESERVE_NAMES(PixelConstantNamesA, 7);
        PixelConstantNamesA.Add("InverseSize_MaxUV");
        PixelConstantNamesA.Add("UVOffset_SampleWeight8_Zero");
        PixelConstantNamesA.Add("SampleWeights0123");
        PixelConstantNamesA.Add("SampleWeights4567");
        PixelConstantNamesA.Add("LowFrequency_HighFrequency_Sharpen_Overlay");
        PixelConstantNamesA.Add("PreviousInverseSize_PreviousMaxUV");

        TextureNamesA.Add("source");
        TextureNamesA.Add("accumulationBuffer");
        TextureNamesA.Add("motionBuffer");
        TextureNamesA.Add("depthBuffer");
        TextureNamesA.Add("effectMask");

        ucMinTempRegisters = 4;
        uiVersion = 1;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "POWERARMOR_PIPBOY";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

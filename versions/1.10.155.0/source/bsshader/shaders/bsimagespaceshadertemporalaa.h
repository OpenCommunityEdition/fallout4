#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

class BSImagespaceShaderTemporalAA : public BSImagespaceShader {
public:
    BSImagespaceShaderTemporalAA() : BSImagespaceShader("ISTemporalAA") {
        pTextures.SetSize(7);
        pTechniqueName = "BSImagespaceShaderTemporalAA";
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

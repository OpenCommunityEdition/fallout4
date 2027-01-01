#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderAmbientOcclusionBlur : public BSImagespaceShader {
public:
    BSImagespaceShaderAmbientOcclusionBlur() : BSImagespaceShader("ISAOGauss") {
        pTextures.SetSize(4);
        pTechniqueName = "BSImagespaceShaderAmbientOcclusionBlur";
        pFXFilename = "ISAOGauss";

        RESERVE_NAMES(PixelConstantNamesA, 8);
        PixelConstantNamesA.Add("TexelSize");
        PixelConstantNamesA.Add("CameraParams");
        PixelConstantNamesA.Add("Direction");
        PixelConstantNamesA.Add("Samples");
        PixelConstantNamesA.Add("SampleWeights");
        PixelConstantNamesA.Add("SampleWeights0");
        PixelConstantNamesA.Add("SampleWeights1");
        PixelConstantNamesA.Add("SampleWeights2");

        TextureNamesA.Add("AO");
        TextureNamesA.Add("Depth");
        TextureNamesA.Add("Normals");

        uiVersion = 1;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = 0;
        apMacros->Definition = 0;
        return apMacros;
    }
};

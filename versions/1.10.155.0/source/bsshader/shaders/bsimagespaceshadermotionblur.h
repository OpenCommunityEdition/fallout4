#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderMotionBlur : public BSImagespaceShader {
public:
    BSImagespaceShaderMotionBlur() : BSImagespaceShader("ISMotionBlur") {
        pTextures.SetSize(3);
        pTechniqueName = "BSImagespaceShaderMotionBlur";
        pFXFilename = "ISMotionBlur";

        RESERVE_NAMES(PixelConstantNamesA, 2);
        PixelConstantNamesA.Add("g_MotionBlurParam");
        PixelConstantNamesA.Add("g_DynamicResolutionParam");

        TextureNamesA.Add("source");
        TextureNamesA.Add("MotionVectors");

        ucMinTempRegisters = 4;
        uiVersion = 1;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = 0;
        apMacros->Definition = 0;
        return apMacros;
    }
};

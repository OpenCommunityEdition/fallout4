#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderSAOBlurH : public BSImagespaceShader {
public:
    BSImagespaceShaderSAOBlurH() : BSImagespaceShader("ISSAOBlurH") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderSAOBlurH";
        pFXFilename = "ISSAOBlur";

        RESERVE_NAMES(PixelConstantNamesA, 1);
        PixelConstantNamesA.Add("g_ScreenInfos");

        TextureNamesA.Add("source");

        ucMinTempRegisters = 4;
        uiVersion = 1;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "AXIS_H";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderSAOBlurV : public BSImagespaceShader {
public:
    BSImagespaceShaderSAOBlurV() : BSImagespaceShader("ISSAOBlurV") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderSAOBlurV";
        pFXFilename = "ISSAOBlur";

        RESERVE_NAMES(PixelConstantNamesA, 1);
        PixelConstantNamesA.Add("g_ScreenInfos");

        TextureNamesA.Add("source");

        ucMinTempRegisters = 4;
        uiVersion = 1;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "AXIS_V";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderRefraction : public BSImagespaceShader {
public:
    BSImagespaceShaderRefraction() : BSImagespaceShader("ISRefraction") {
        pTextures.SetSize(3);
        pTechniqueName = "BSImagespaceShaderRefraction";
        pFXFilename = "ISRefraction";

        RESERVE_NAMES(PixelConstantNamesA, 1);
        PixelConstantNamesA.Add("Tint");

        TextureNamesA.Add("Src0");
        TextureNamesA.Add("Src1");

        ucMinTempRegisters = 6;
        uiVersion = 3;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = 0;
        apMacros->Definition = 0;
        return apMacros;
    }
};

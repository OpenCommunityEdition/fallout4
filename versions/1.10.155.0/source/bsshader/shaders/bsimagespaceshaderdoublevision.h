#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderDoubleVision : public BSImagespaceShader {
public:
    BSImagespaceShaderDoubleVision() : BSImagespaceShader("ISDoubleVision") {
        pTextures.SetSize(3);
        pTechniqueName = "BSImagespaceShaderDoubleVision";
        pFXFilename = "ISDoubleVision";

        RESERVE_NAMES(PixelConstantNamesA, 2);
        PixelConstantNamesA.Add("blurParams");
        PixelConstantNamesA.Add("doubleVisParams");

        TextureNamesA.Add("Src0");
        TextureNamesA.Add("Src1");

        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = 0;
        apMacros->Definition = 0;
        return apMacros;
    }
};

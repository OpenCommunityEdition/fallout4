#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderMap : public BSImagespaceShader {
public:
    BSImagespaceShaderMap() : BSImagespaceShader("ISMap") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderMap";
        pFXFilename = "ISMap";

        RESERVE_NAMES(PixelConstantNamesA, 1);
        PixelConstantNamesA.Add("CameraPos");

        TextureNamesA.Add("Src0");

        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = 0;
        apMacros->Definition = 0;
        return apMacros;
    }
    virtual void PreRender();
    virtual void PostRender();
};

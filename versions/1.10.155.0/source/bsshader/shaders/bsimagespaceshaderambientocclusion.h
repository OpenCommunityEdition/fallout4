#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderAmbientOcclusion : public BSImagespaceShader {
public:
    BSImagespaceShaderAmbientOcclusion() : BSImagespaceShader("ISAO") {
        pTextures.SetSize(4);
        pTechniqueName = "BSImagespaceShaderAmbientOcclusion";
        pFXFilename = "ISAO";

        RESERVE_NAMES(PixelConstantNamesA, 3);
        PixelConstantNamesA.Add("TexelSize");
        PixelConstantNamesA.Add("CameraParams");
        PixelConstantNamesA.Add("AOParams");

        TextureNamesA.Add("Image");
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

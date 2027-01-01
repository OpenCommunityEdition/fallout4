#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderSunbeams : public BSImagespaceShader {
public:
    BSImagespaceShaderSunbeams() : BSImagespaceShader("ISSunbeams") {
        pTextures.SetSize(3);
        pTechniqueName = "BSImagespaceShaderSunbeams";
        pFXFilename = "ISSunbeams";

        RESERVE_NAMES(PixelConstantNamesA, 1);
        PixelConstantNamesA.Add("TexelSize");
        PixelConstantNamesA.Add("CameraParams");
        PixelConstantNamesA.Add("SunParams");
        PixelConstantNamesA.Add("GlareColor");

        TextureNamesA.Add("Image");
        TextureNamesA.Add("Normal");

        ucMinTempRegisters = 5;
        uiVersion = 0;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = 0;
        apMacros->Definition = 0;
        return apMacros;
    }
};

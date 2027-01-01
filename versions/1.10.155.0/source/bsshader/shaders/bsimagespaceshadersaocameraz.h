#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderSAOCameraZ : public BSImagespaceShader {
public:
    BSImagespaceShaderSAOCameraZ() : BSImagespaceShader("ISSAOCameraZ") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderSAOCameraZ";
        pFXFilename = "ISSAOCameraZ";

        RESERVE_NAMES(PixelConstantNamesA, 2);
        PixelConstantNamesA.Add("g_ClipInfos");
        PixelConstantNamesA.Add("g_ScreenInfos");

        TextureNamesA.Add("Depth");

        uiVersion = 1;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = 0;
        apMacros->Definition = 0;
        return apMacros;
    }
};

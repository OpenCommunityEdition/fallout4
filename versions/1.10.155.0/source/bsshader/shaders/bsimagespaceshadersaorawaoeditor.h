#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderSAORawAOEditor : public BSImagespaceShader {
public:
    BSImagespaceShaderSAORawAOEditor() : BSImagespaceShader("ISSAORawAOEditor") {
        pTextures.SetSize(3);
        pTechniqueName = "BSImagespaceShaderSAORawAOEditor";
        pFXFilename = "ISSAORawAO";

        RESERVE_NAMES(PixelConstantNamesA, 4);
        PixelConstantNamesA.Add("g_ProjInfos");
        PixelConstantNamesA.Add("g_SSAOInfos");
        PixelConstantNamesA.Add("g_ScreenInfos");
        PixelConstantNamesA.Add("g_movement_base_toggle");

        TextureNamesA.Add("CS_Z_Buffer");
        TextureNamesA.Add("Normals");

        uiVersion = 1;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "MOTION_VECTORS";
        apMacros->Definition = "";
        apMacros[1].Name = "EDITOR";
        apMacros[1].Definition = "";
        apMacros[2].Name = 0;
        apMacros[2].Definition = 0;
        return apMacros;
    }
};

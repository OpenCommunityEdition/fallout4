#pragma once
#include "bsshader/bsimagespacecomputeshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderSAORawAOCS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderSAORawAOCS() : BSImagespaceComputeShader("ISSAORawAOCS") {
        pTextures.SetSize(5);
        pTechniqueName = "BSImagespaceShaderSAORawAOCS";
        pFXFilename = "ISSAORawAOCS";

        RESERVE_NAMES(PixelConstantNamesA, 3);
        PixelConstantNamesA.Add("g_ProjInfos");
        PixelConstantNamesA.Add("g_SSAOInfos");
        PixelConstantNamesA.Add("g_ScreenInfos");

        TextureNamesA.Add("CS_Z_Buffer");
        TextureNamesA.Add("Normals");
        TextureNamesA.Add("AccumAO");
        TextureNamesA.Add("MotionVectors");

        uiVersion = 1;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "MOTION_VECTORS";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

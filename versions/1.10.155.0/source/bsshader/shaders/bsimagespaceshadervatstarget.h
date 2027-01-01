#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderVatsTargetDebug : public BSImagespaceShader {
public:
    BSImagespaceShaderVatsTargetDebug() : BSImagespaceShader("ISVatsTargetDebug") {
        pTextures.SetSize(6);
        pTechniqueName = "BSImagespaceShaderVatsTarget";
        pFXFilename = "ISVatsTarget";

        RESERVE_NAMES(PixelConstantNamesA, 1);
        PixelConstantNamesA.Add("TexelSize");
        PixelConstantNamesA.Add("Params");
        PixelConstantNamesA.Add("Color");

        TextureNamesA.Add("Image");
        TextureNamesA.Add("Mask");
        TextureNamesA.Add("Normals");
        TextureNamesA.Add("Effects");
        TextureNamesA.Add("VScan");

        ucMinTempRegisters = 5;
        uiVersion = 5;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "VATS_DEBUG_COLOR";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderVatsTarget : public BSImagespaceShader {
public:
    BSImagespaceShaderVatsTarget() : BSImagespaceShader("ISVatsTarget") {
        pTextures.SetSize(5);
        pTechniqueName = "BSImagespaceShaderVatsTarget";
        pFXFilename = "ISVatsTarget";

        RESERVE_NAMES(PixelConstantNamesA, 1);
        PixelConstantNamesA.Add("TexelSize");
        PixelConstantNamesA.Add("Params");
        PixelConstantNamesA.Add("Color");

        TextureNamesA.Add("Image");
        TextureNamesA.Add("Mask");
        TextureNamesA.Add("Effects");
        TextureNamesA.Add("VScan");

        ucMinTempRegisters = 5;
        uiVersion = 5;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = 0;
        apMacros->Definition = 0;
        return apMacros;
    }
};

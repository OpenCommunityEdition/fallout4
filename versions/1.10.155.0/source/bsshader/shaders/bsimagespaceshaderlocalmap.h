#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderLocalMap : public BSImagespaceShader {
public:
    BSImagespaceShaderLocalMap() : BSImagespaceShader("ISLocalMap") {
        pTextures.SetSize(4);
        pTechniqueName = "BSImagespaceShaderLocalMap";
        pFXFilename = "ISLocalMap";

        RESERVE_NAMES(PixelConstantNamesA, 1);
        PixelConstantNamesA.Add("TexelSize");

        TextureNamesA.Add("Image");
        TextureNamesA.Add("Depth");
        TextureNamesA.Add("Normals");

        uiVersion = 3;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = 0;
        apMacros->Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderLocalMapCompanion : public BSImagespaceShader {
public:
    BSImagespaceShaderLocalMapCompanion() : BSImagespaceShader("ISLocalMapCompanion") {
        pTextures.SetSize(4);
        pTechniqueName = "BSImagespaceShaderLocalMapCompanion";
        pFXFilename = "ISLocalMap";

        RESERVE_NAMES(PixelConstantNamesA, 1);
        PixelConstantNamesA.Add("TexelSize");

        TextureNamesA.Add("Image");
        TextureNamesA.Add("Depth");
        TextureNamesA.Add("Normals");

        uiVersion = 3;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "SINGLE_CHANNEL";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

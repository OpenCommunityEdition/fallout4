#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderRainSplash : public BSImagespaceShader {
public:
    BSImagespaceShaderRainSplash() : BSImagespaceShader("RainSplash") {
        pTextures.SetSize(4);
        pTechniqueName = "BSImagespaceShaderRainSplash";
        pFXFilename = "RainSplash";

        RESERVE_NAMES(PixelConstantNamesA, 6);
        PixelConstantNamesA.Add("RainDir");
        PixelConstantNamesA.Add("DepthMod");
        PixelConstantNamesA.Add("OccluTransform1");
        PixelConstantNamesA.Add("OccluTransform2");
        PixelConstantNamesA.Add("OccluTransform3");
        PixelConstantNamesA.Add("OccluTransform4");

        TextureNamesA.Add("Normal");
        TextureNamesA.Add("Depth");
        TextureNamesA.Add("OcclusionMap");

        uiVersion = 1;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = 0;
        apMacros->Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderRainSplashUpdate : public BSImagespaceShader {
public:
    BSImagespaceShaderRainSplashUpdate() : BSImagespaceShader("RainSplashUpdate") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderRainSplashUpdate";
        pFXFilename = "RainSplashUpdate";

        RESERVE_NAMES(PixelConstantNamesA, 1);
        PixelConstantNamesA.Add("GameSpeed");

        TextureNamesA.Add("Source");

        uiVersion = 1;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = 0;
        apMacros->Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderRainSplashDraw : public BSImagespaceShader {
public:
    BSImagespaceShaderRainSplashDraw() : BSImagespaceShader("RainSplashDraw") {
        pTextures.SetSize(2);
        pVSTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderRainSplashDraw";
        pFXFilename = "RainSplashDraw";

        RESERVE_NAMES(PixelConstantNamesA, 0);

        RESERVE_NAMES(VertexConstantNamesA, 2);
        VertexConstantNamesA.Add("SideVecView");
        VertexConstantNamesA.Add("SplashSize");

        VSTextureNamesA.Add("Splash");
        VSTextureNamesA.Add("Illuminance");

        TextureNamesA.Add("Image");

        uiVersion = 1;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = 0;
        apMacros->Definition = 0;
        return apMacros;
    }
};

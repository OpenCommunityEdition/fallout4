#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderDepthOfField : public BSImagespaceShader {
public:
    BSImagespaceShaderDepthOfField() : BSImagespaceShader("ISDepthOfField") {
        pTextures.SetSize(4);
        pTechniqueName = "BSImagespaceShaderDepthOfField";
        pFXFilename = "ISDepthOfField";

        RESERVE_NAMES(PixelConstantNamesA, 4);
        PixelConstantNamesA.Add("params");
        PixelConstantNamesA.Add("params2");
        PixelConstantNamesA.Add("params3");
        PixelConstantNamesA.Add("dynamicResolutionParams");

        TextureNamesA.Add("Image");
        TextureNamesA.Add("Blurred");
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

class BSImagespaceShaderDepthOfFieldFogged : public BSImagespaceShader {
public:
    BSImagespaceShaderDepthOfFieldFogged() : BSImagespaceShader("ISDepthOfFieldFogged") {
        pTextures.SetSize(4);
        pTechniqueName = "BSImagespaceShaderDepthOfFieldFogged";
        pFXFilename = "ISDepthOfField";

        RESERVE_NAMES(PixelConstantNamesA, 6);
        PixelConstantNamesA.Add("params");
        PixelConstantNamesA.Add("params2");
        PixelConstantNamesA.Add("params3");
        PixelConstantNamesA.Add("dynamicResolutionParams");
        PixelConstantNamesA.Add("params4");
        PixelConstantNamesA.Add("params5");

        TextureNamesA.Add("Image");
        TextureNamesA.Add("Blurred");
        TextureNamesA.Add("Depth");

        uiVersion = 1;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "FOGGED";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderDepthOfFieldSplitScreen : public BSImagespaceShader {
public:
    BSImagespaceShaderDepthOfFieldSplitScreen() : BSImagespaceShader("ISDepthOfFieldSplitScreen") {
        pTextures.SetSize(4);
        pTechniqueName = "BSImagespaceShaderDepthOfFieldSplitScreen";
        pFXFilename = "ISDepthOfField";

        RESERVE_NAMES(PixelConstantNamesA, 6);
        PixelConstantNamesA.Add("params");
        PixelConstantNamesA.Add("params2");
        PixelConstantNamesA.Add("params3");
        PixelConstantNamesA.Add("dynamicResolutionParams");
        PixelConstantNamesA.Add("params4");
        PixelConstantNamesA.Add("params5");

        TextureNamesA.Add("Image");
        TextureNamesA.Add("Blurred");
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

class BSImagespaceShaderDistantBlur : public BSImagespaceShader {
public:
    BSImagespaceShaderDistantBlur() : BSImagespaceShader("ISDistantBlur") {
        pTextures.SetSize(4);
        pTechniqueName = "BSImagespaceShaderDistantBlur";
        pFXFilename = "ISDepthOfField";

        RESERVE_NAMES(PixelConstantNamesA, 4);
        PixelConstantNamesA.Add("params");
        PixelConstantNamesA.Add("params2");
        PixelConstantNamesA.Add("params3");
        PixelConstantNamesA.Add("dynamicResolutionParams");

        TextureNamesA.Add("Image");
        TextureNamesA.Add("Blurred");
        TextureNamesA.Add("Depth");

        uiVersion = 2;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "DISTANT";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderDistantBlurFogged : public BSImagespaceShader {
public:
    BSImagespaceShaderDistantBlurFogged() : BSImagespaceShader("ISDistantBlurFogged") {
        pTextures.SetSize(4);
        pTechniqueName = "BSImagespaceShaderDistantBlurFogged";
        pFXFilename = "ISDepthOfField";

        RESERVE_NAMES(PixelConstantNamesA, 6);
        PixelConstantNamesA.Add("params");
        PixelConstantNamesA.Add("params2");
        PixelConstantNamesA.Add("params3");
        PixelConstantNamesA.Add("dynamicResolutionParams");
        PixelConstantNamesA.Add("params4");
        PixelConstantNamesA.Add("params5");

        TextureNamesA.Add("Image");
        TextureNamesA.Add("Blurred");
        TextureNamesA.Add("Depth");

        uiVersion = 2;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "DISTANT";
        apMacros->Definition = "";
        apMacros[1].Name = "FOGGED";
        apMacros[1].Definition = "";
        apMacros[2].Name = 0;
        apMacros[2].Definition = 0;
        return apMacros;
    }
};

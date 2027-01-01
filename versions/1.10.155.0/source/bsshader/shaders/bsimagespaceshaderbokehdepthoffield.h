#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderBokehDepthOfFieldPass1 : public BSImagespaceShader {
public:
    BSImagespaceShaderBokehDepthOfFieldPass1() : BSImagespaceShader("ISBokehBlur") {
        pTextures.SetSize(4);
        pTechniqueName = "BSImagespaceShaderBokehDepthOfFieldPass1";
        pFXFilename = "ISBokehBlur";

        RESERVE_NAMES(PixelConstantNamesA, 4);
        PixelConstantNamesA.Add("params");
        PixelConstantNamesA.Add("params2");
        PixelConstantNamesA.Add("params3");
        PixelConstantNamesA.Add("params4");

        RESERVE_NAMES(VertexConstantNamesA, 1);
        VertexConstantNamesA.Add("ScreenResolution");

        TextureNamesA.Add("colorMap");
        TextureNamesA.Add("colorMap2");
        TextureNamesA.Add("depthMap");

        uiVersion = 1;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "COC_GENERATION";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderBokehDepthOfFieldPass2 : public BSImagespaceShader {
public:
    BSImagespaceShaderBokehDepthOfFieldPass2() : BSImagespaceShader("ISBokehBlurHoriz") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderBokehDepthOfFieldPass2";
        pFXFilename = "ISBokehBlur";

        RESERVE_NAMES(PixelConstantNamesA, 4);
        PixelConstantNamesA.Add("params");
        PixelConstantNamesA.Add("params2");
        PixelConstantNamesA.Add("params3");
        PixelConstantNamesA.Add("params4");

        TextureNamesA.Add("colorMap");

        uiVersion = 1;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "HORIZONTAL_BLUR";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderBokehDepthOfFieldPass3 : public BSImagespaceShader {
public:
    BSImagespaceShaderBokehDepthOfFieldPass3() : BSImagespaceShader("ISBokehBlurVert") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderBokehDepthOfFieldPass3";
        pFXFilename = "ISBokehBlur";

        RESERVE_NAMES(PixelConstantNamesA, 4);
        PixelConstantNamesA.Add("params");
        PixelConstantNamesA.Add("params2");
        PixelConstantNamesA.Add("params3");
        PixelConstantNamesA.Add("params4");

        TextureNamesA.Add("colorMap");

        uiVersion = 1;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "VERTICAL_BLUR";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderBokehDepthOfFieldPass4 : public BSImagespaceShader {
public:
    BSImagespaceShaderBokehDepthOfFieldPass4() : BSImagespaceShader("ISBokehBlurComposite") {
        pTextures.SetSize(4);
        pTechniqueName = "BSImagespaceShaderBokehDepthOfFieldPass4";
        pFXFilename = "ISBokehBlur";

        RESERVE_NAMES(PixelConstantNamesA, 4);
        PixelConstantNamesA.Add("params");
        PixelConstantNamesA.Add("params2");
        PixelConstantNamesA.Add("params3");
        PixelConstantNamesA.Add("params4");

        RESERVE_NAMES(VertexConstantNamesA, 1);
        VertexConstantNamesA.Add("ScreenResolution");

        TextureNamesA.Add("colorMap");
        TextureNamesA.Add("colorMap2");
        TextureNamesA.Add("depthMap");

        uiVersion = 1;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "COMPOSITE";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderBokehDepthOfFieldPass4Fogged : public BSImagespaceShader {
public:
    BSImagespaceShaderBokehDepthOfFieldPass4Fogged() : BSImagespaceShader("ISBokehBlurCompositeFogged") {
        pTextures.SetSize(4);
        pTechniqueName = "BSImagespaceShaderBokehDepthOfFieldPass4";
        pFXFilename = "ISBokehBlur";

        RESERVE_NAMES(PixelConstantNamesA, 6);
        PixelConstantNamesA.Add("params");
        PixelConstantNamesA.Add("params2");
        PixelConstantNamesA.Add("params3");
        PixelConstantNamesA.Add("params4");
        PixelConstantNamesA.Add("params5");
        PixelConstantNamesA.Add("params6");

        RESERVE_NAMES(VertexConstantNamesA, 1);
        VertexConstantNamesA.Add("ScreenResolution");

        TextureNamesA.Add("colorMap");
        TextureNamesA.Add("colorMap2");
        TextureNamesA.Add("depthMap");

        uiVersion = 1;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "COMPOSITE";
        apMacros->Definition = "";
        apMacros[1].Name = "FOGGED";
        apMacros[1].Definition = "";
        apMacros[2].Name = 0;
        apMacros[2].Definition = 0;
        return apMacros;
    }
};

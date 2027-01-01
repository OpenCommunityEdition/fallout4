#pragma once
#include "bsshader/bsimagespacecomputeshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderHDRDownSample4CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderHDRDownSample4CS() : BSImagespaceComputeShader("ISHDRDownSample4CS") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderHDRDownSample4CS";
        pFXFilename = "ISHDR";

        RESERVE_NAMES(PixelConstantNamesA, 3);
        PixelConstantNamesA.Add("ScreenInfos");
        PixelConstantNamesA.Add("DynamicResolutionParam");
        PixelConstantNamesA.Add("BlurScale");

        TextureNamesA.Add("Image");

        uiVersion = 2;
        ucMinTempRegisters = 47;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "DOWNSAMPLE";
        apMacros->Definition = "4";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderHDRDownSample4LumCS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderHDRDownSample4LumCS() : BSImagespaceComputeShader("ISHDRDownSample4LumCS") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderHDRDownSample4LumCS";
        pFXFilename = "ISHDRCS";

        RESERVE_NAMES(PixelConstantNamesA, 3);
        PixelConstantNamesA.Add("ScreenInfos");
        PixelConstantNamesA.Add("DynamicResolutionParam");
        PixelConstantNamesA.Add("BlurScale");

        TextureNamesA.Add("Image");

        uiVersion = 2;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "DOWNSAMPLE";
        apMacros->Definition = "4";
        apMacros[1].Name = "LUM";
        apMacros[1].Definition = "";
        apMacros[2].Name = 0;
        apMacros[2].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderHDRDownSample16LumCS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderHDRDownSample16LumCS() : BSImagespaceComputeShader("ISHDRDownSample16LumCS") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderHDRDownSample16LumCS";
        pFXFilename = "ISHDRCS";

        RESERVE_NAMES(PixelConstantNamesA, 3);
        PixelConstantNamesA.Add("ScreenInfos");
        PixelConstantNamesA.Add("DynamicResolutionParam");
        PixelConstantNamesA.Add("BlurScale");

        TextureNamesA.Add("Image");

        uiVersion = 2;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "DOWNSAMPLE";
        apMacros->Definition = "16";
        apMacros[1].Name = "LUM";
        apMacros[1].Definition = "";
        apMacros[2].Name = 0;
        apMacros[2].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderHDRDownSample64RGB2LumCS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderHDRDownSample64RGB2LumCS() : BSImagespaceComputeShader("ISHDRDownSample64RGB2LumCS") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderHDRDownSample64RGB2LumCS";
        pFXFilename = "ISHDRCS";

        RESERVE_NAMES(PixelConstantNamesA, 3);
        PixelConstantNamesA.Add("ScreenInfos");
        PixelConstantNamesA.Add("DynamicResolutionParam");
        PixelConstantNamesA.Add("BlurScale");

        TextureNamesA.Add("Image");

        uiVersion = 2;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderHDRDownSample2LightAdaptCS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderHDRDownSample2LightAdaptCS() : BSImagespaceComputeShader("ISHDRDownSample2LightAdaptCS") {
        pTextures.SetSize(3);
        pTechniqueName = "BSImagespaceShaderHDRDownSample2LightAdaptCS";
        pFXFilename = "ISHDRCS";

        RESERVE_NAMES(PixelConstantNamesA, 4);
        PixelConstantNamesA.Add("TimingData");
        PixelConstantNamesA.Add("Param");
        PixelConstantNamesA.Add("ScreenInfos");
        PixelConstantNamesA.Add("BlurScale");

        TextureNamesA.Add("Image");
        TextureNamesA.Add("Adapt");

        uiVersion = 3;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderHDRTonemapBlendCinematicCS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderHDRTonemapBlendCinematicCS();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro *);
};

class BSImagespaceShaderHDRTonemapBlendCinematicFadeCS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderHDRTonemapBlendCinematicFadeCS();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro *);
};

#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderHDRDownSample4 : public BSImagespaceShader {
public:
    BSImagespaceShaderHDRDownSample4() : BSImagespaceShader("ISHDRDownSample4") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderHDRDownSample4";
        pFXFilename = "ISHDR";

        RESERVE_NAMES(PixelConstantNamesA, 6);
        PixelConstantNamesA.Add("DynamicResolutionParam");
        PixelConstantNamesA.Add("BlurScale");
        PixelConstantNamesA.Add("BlurOffsets");
        PixelConstantNamesA.Add("BlurOffsets[1]");
        PixelConstantNamesA.Add("BlurOffsets[2]");
        PixelConstantNamesA.Add("BlurOffsets[3]");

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

class BSImagespaceShaderHDRDownSample16Lum : public BSImagespaceShader {
public:
    BSImagespaceShaderHDRDownSample16Lum() : BSImagespaceShader("ISHDRDownSample16Lum") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderHDRDownSample16Lum";
        pFXFilename = "ISHDR";

        RESERVE_NAMES(PixelConstantNamesA, 18);
        PixelConstantNamesA.Add("DynamicResolutionParam");
        PixelConstantNamesA.Add("BlurScale");
        PixelConstantNamesA.Add("BlurOffsets");
        PixelConstantNamesA.Add("BlurOffsets[1]");
        PixelConstantNamesA.Add("BlurOffsets[2]");
        PixelConstantNamesA.Add("BlurOffsets[3]");
        PixelConstantNamesA.Add("BlurOffsets[4]");
        PixelConstantNamesA.Add("BlurOffsets[5]");
        PixelConstantNamesA.Add("BlurOffsets[6]");
        PixelConstantNamesA.Add("BlurOffsets[7]");
        PixelConstantNamesA.Add("BlurOffsets[8]");
        PixelConstantNamesA.Add("BlurOffsets[9]");
        PixelConstantNamesA.Add("BlurOffsets[10]");
        PixelConstantNamesA.Add("BlurOffsets[11]");
        PixelConstantNamesA.Add("BlurOffsets[12]");
        PixelConstantNamesA.Add("BlurOffsets[13]");
        PixelConstantNamesA.Add("BlurOffsets[14]");
        PixelConstantNamesA.Add("BlurOffsets[15]");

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

class BSImagespaceShaderHDRDownSample4RGB2Lum : public BSImagespaceShader {
public:
    BSImagespaceShaderHDRDownSample4RGB2Lum() : BSImagespaceShader("ISHDRDownSample4RGB2Lum") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderHDRDownSample4RGB2Lum";
        pFXFilename = "ISHDR";

        RESERVE_NAMES(PixelConstantNamesA, 6);
        PixelConstantNamesA.Add("DynamicResolutionParam");
        PixelConstantNamesA.Add("BlurScale");
        PixelConstantNamesA.Add("BlurOffsets");
        PixelConstantNamesA.Add("BlurOffsets[1]");
        PixelConstantNamesA.Add("BlurOffsets[2]");
        PixelConstantNamesA.Add("BlurOffsets[3]");

        TextureNamesA.Add("Image");

        uiVersion = 2;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderHDRDownSample16 : public BSImagespaceShader {
public:
    BSImagespaceShaderHDRDownSample16() : BSImagespaceShader("ISHDRDownSample16") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderHDRDownSample16";
        pFXFilename = "ISHDR";

        RESERVE_NAMES(PixelConstantNamesA, 18);
        PixelConstantNamesA.Add("DynamicResolutionParam");
        PixelConstantNamesA.Add("BlurScale");
        PixelConstantNamesA.Add("BlurOffsets");
        PixelConstantNamesA.Add("BlurOffsets[1]");
        PixelConstantNamesA.Add("BlurOffsets[2]");
        PixelConstantNamesA.Add("BlurOffsets[3]");
        PixelConstantNamesA.Add("BlurOffsets[4]");
        PixelConstantNamesA.Add("BlurOffsets[5]");
        PixelConstantNamesA.Add("BlurOffsets[6]");
        PixelConstantNamesA.Add("BlurOffsets[7]");
        PixelConstantNamesA.Add("BlurOffsets[8]");
        PixelConstantNamesA.Add("BlurOffsets[9]");
        PixelConstantNamesA.Add("BlurOffsets[10]");
        PixelConstantNamesA.Add("BlurOffsets[11]");
        PixelConstantNamesA.Add("BlurOffsets[12]");
        PixelConstantNamesA.Add("BlurOffsets[13]");
        PixelConstantNamesA.Add("BlurOffsets[14]");
        PixelConstantNamesA.Add("BlurOffsets[15]");

        TextureNamesA.Add("Image");

        uiVersion = 2;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "DOWNSAMPLE";
        apMacros->Definition = "16";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderHDRDownSample4LumClamp : public BSImagespaceShader {
public:
    BSImagespaceShaderHDRDownSample4LumClamp() : BSImagespaceShader("ISHDRDownSample4LumClamp") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderHDRDownSample4LumClamp";
        pFXFilename = "ISHDR";

        RESERVE_NAMES(PixelConstantNamesA, 6);
        PixelConstantNamesA.Add("Param");
        PixelConstantNamesA.Add("BlurScale");
        PixelConstantNamesA.Add("BlurOffsets");
        PixelConstantNamesA.Add("BlurOffsets[1]");
        PixelConstantNamesA.Add("BlurOffsets[2]");
        PixelConstantNamesA.Add("BlurOffsets[3]");

        TextureNamesA.Add("Image");

        uiVersion = 2;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "DOWNSAMPLE";
        apMacros->Definition = "4";
        apMacros[1].Name = "LUMCLAMP";
        apMacros[1].Definition = "";
        apMacros[2].Name = 0;
        apMacros[2].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderHDRDownSample16LumClamp : public BSImagespaceShader {
public:
    BSImagespaceShaderHDRDownSample16LumClamp() : BSImagespaceShader("ISHDRDownSample16LumClamp") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderHDRDownSample16LumClamp";
        pFXFilename = "ISHDR";

        RESERVE_NAMES(PixelConstantNamesA, 18);
        PixelConstantNamesA.Add("Param");
        PixelConstantNamesA.Add("BlurScale");
        PixelConstantNamesA.Add("BlurOffsets");
        PixelConstantNamesA.Add("BlurOffsets[1]");
        PixelConstantNamesA.Add("BlurOffsets[2]");
        PixelConstantNamesA.Add("BlurOffsets[3]");
        PixelConstantNamesA.Add("BlurOffsets[4]");
        PixelConstantNamesA.Add("BlurOffsets[5]");
        PixelConstantNamesA.Add("BlurOffsets[6]");
        PixelConstantNamesA.Add("BlurOffsets[7]");
        PixelConstantNamesA.Add("BlurOffsets[8]");
        PixelConstantNamesA.Add("BlurOffsets[9]");
        PixelConstantNamesA.Add("BlurOffsets[10]");
        PixelConstantNamesA.Add("BlurOffsets[11]");
        PixelConstantNamesA.Add("BlurOffsets[12]");
        PixelConstantNamesA.Add("BlurOffsets[13]");
        PixelConstantNamesA.Add("BlurOffsets[14]");
        PixelConstantNamesA.Add("BlurOffsets[15]");

        TextureNamesA.Add("Image");

        uiVersion = 2;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderHDRDownSample4LightAdapt : public BSImagespaceShader {
public:
    BSImagespaceShaderHDRDownSample4LightAdapt() : BSImagespaceShader("ISHDRDownSample4LightAdapt") {
        pTextures.SetSize(3);
        pTechniqueName = "BSImagespaceShaderHDRDownSample4LightAdapt";
        pFXFilename = "ISHDR";

        RESERVE_NAMES(PixelConstantNamesA, 7);
        PixelConstantNamesA.Add("TimingData");
        PixelConstantNamesA.Add("Param");
        PixelConstantNamesA.Add("BlurScale");
        PixelConstantNamesA.Add("BlurOffsets");
        PixelConstantNamesA.Add("BlurOffsets[1]");
        PixelConstantNamesA.Add("BlurOffsets[2]");
        PixelConstantNamesA.Add("BlurOffsets[3]");

        TextureNamesA.Add("Image");
        TextureNamesA.Add("Adapt");

        uiVersion = 2;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "DOWNSAMPLE";
        apMacros->Definition = "4";
        apMacros[1].Name = "DOWNADAPT";
        apMacros[1].Definition = "";
        apMacros[2].Name = 0;
        apMacros[2].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderHDRDownSample16LightAdapt : public BSImagespaceShader {
public:
    BSImagespaceShaderHDRDownSample16LightAdapt() : BSImagespaceShader("ISHDRDownSample16LightAdapt") {
        pTextures.SetSize(3);
        pTechniqueName = "BSImagespaceShaderHDRDownSample16LightAdapt";
        pFXFilename = "ISHDR";

        RESERVE_NAMES(PixelConstantNamesA, 19);
        PixelConstantNamesA.Add("TimingData");
        PixelConstantNamesA.Add("Param");
        PixelConstantNamesA.Add("BlurScale");
        PixelConstantNamesA.Add("BlurOffsets");
        PixelConstantNamesA.Add("BlurOffsets[1]");
        PixelConstantNamesA.Add("BlurOffsets[2]");
        PixelConstantNamesA.Add("BlurOffsets[3]");
        PixelConstantNamesA.Add("BlurOffsets[4]");
        PixelConstantNamesA.Add("BlurOffsets[5]");
        PixelConstantNamesA.Add("BlurOffsets[6]");
        PixelConstantNamesA.Add("BlurOffsets[7]");
        PixelConstantNamesA.Add("BlurOffsets[8]");
        PixelConstantNamesA.Add("BlurOffsets[9]");
        PixelConstantNamesA.Add("BlurOffsets[10]");
        PixelConstantNamesA.Add("BlurOffsets[11]");
        PixelConstantNamesA.Add("BlurOffsets[12]");
        PixelConstantNamesA.Add("BlurOffsets[13]");
        PixelConstantNamesA.Add("BlurOffsets[14]");
        PixelConstantNamesA.Add("BlurOffsets[15]");

        TextureNamesA.Add("Image");
        TextureNamesA.Add("Adapt");

        uiVersion = 3;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderHDRTonemapBlendCinematic : public BSImagespaceShader {
public:
    BSImagespaceShaderHDRTonemapBlendCinematic() : BSImagespaceShader("ISHDRTonemapBlendCinematic") {
        pTextures.SetSize(4);
        pTechniqueName = "BSImagespaceShaderHDRTonemapBlendCinematic";
        pFXFilename = "ISHDR";

        RESERVE_NAMES(PixelConstantNamesA, 4);
        PixelConstantNamesA.Add("Param");
        PixelConstantNamesA.Add("Cinematic");
        PixelConstantNamesA.Add("Tint");
        PixelConstantNamesA.Add("DynamicResolutionParam");

        TextureNamesA.Add("Image");
        TextureNamesA.Add("Blend");
        TextureNamesA.Add("Avg");

        uiVersion = 3;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "BLEND";
        apMacros->Definition = "4";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderHDRTonemapBlendCinematicFade : public BSImagespaceShader {
public:
    BSImagespaceShaderHDRTonemapBlendCinematicFade() : BSImagespaceShader("ISHDRTonemapBlendCinematicFade") {
        pTextures.SetSize(4);
        pTechniqueName = "BSImagespaceShaderHDRTonemapBlendCinematicFade";
        pFXFilename = "ISHDR";

        RESERVE_NAMES(PixelConstantNamesA, 5);
        PixelConstantNamesA.Add("Param");
        PixelConstantNamesA.Add("Cinematic");
        PixelConstantNamesA.Add("Tint");
        PixelConstantNamesA.Add("DynamicResolutionParam");
        PixelConstantNamesA.Add("Fade");

        TextureNamesA.Add("Image");
        TextureNamesA.Add("Blend");
        TextureNamesA.Add("Avg");

        uiVersion = 0;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "BLEND";
        apMacros->Definition = "4";
        apMacros[1].Name = "FADE";
        apMacros[1].Definition = "";
        apMacros[2].Name = 0;
        apMacros[2].Definition = 0;
        return apMacros;
    }
};

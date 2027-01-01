#pragma once
#include "bsshader/bsimagespacecomputeshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderHDRBlurX15_320CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderHDRBlurX15_320CS() : BSImagespaceComputeShader("ISBlur15_320CS") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderBlur15_320CS";
        pFXFilename = "ISBlurCS";

        RESERVE_NAMES(PixelConstantNamesA, 2);
        PixelConstantNamesA.Add("ScreenInfos");
        PixelConstantNamesA.Add("BlurScale");

        TextureNamesA.Add("Image");

        uiVersion = 5;
        ucMinTempRegisters = 9;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXTAP";
        apMacros->Definition = "15";
        apMacros[1].Name = "GRIDSIZE_X";
        apMacros[1].Definition = "320";
        apMacros[2].Name = "HDR";
        apMacros[2].Definition = "";
        apMacros[3].Name = 0;
        apMacros[3].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderHDRBlurX15_480CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderHDRBlurX15_480CS() : BSImagespaceComputeShader("ISBlur15_480CS") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderBlur15_480CS";
        pFXFilename = "ISBlurCS";

        RESERVE_NAMES(PixelConstantNamesA, 2);
        PixelConstantNamesA.Add("ScreenInfos");
        PixelConstantNamesA.Add("BlurScale");

        TextureNamesA.Add("Image");

        uiVersion = 5;
        ucMinTempRegisters = 9;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXTAP";
        apMacros->Definition = "15";
        apMacros[1].Name = "GRIDSIZE_X";
        apMacros[1].Definition = "480";
        apMacros[2].Name = "HDR";
        apMacros[2].Definition = "";
        apMacros[3].Name = 0;
        apMacros[3].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderHDRBlurX15_1024CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderHDRBlurX15_1024CS() : BSImagespaceComputeShader("ISBlur15_1024CS") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderBlur15_1024CS";
        pFXFilename = "ISBlurCS";

        RESERVE_NAMES(PixelConstantNamesA, 2);
        PixelConstantNamesA.Add("ScreenInfos");
        PixelConstantNamesA.Add("BlurScale");

        TextureNamesA.Add("Image");

        uiVersion = 5;
        ucMinTempRegisters = 9;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXTAP";
        apMacros->Definition = "15";
        apMacros[1].Name = "GRIDSIZE_X";
        apMacros[1].Definition = "1010";
        apMacros[2].Name = "HDR";
        apMacros[2].Definition = "";
        apMacros[3].Name = 0;
        apMacros[3].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderBlurX15_480CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBlurX15_480CS() : BSImagespaceComputeShader("ISBlur15_X_480_CS") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderBlur15_X_480_CS";
        pFXFilename = "ISBlurCS";

        RESERVE_NAMES(PixelConstantNamesA, 17);
        PixelConstantNamesA.Add("ScreenInfos");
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

        TextureNamesA.Add("Image");

        uiVersion = 5;
        ucMinTempRegisters = 9;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXTAP";
        apMacros->Definition = "15";
        apMacros[1].Name = "GRIDSIZE_X";
        apMacros[1].Definition = "480";
        apMacros[2].Name = 0;
        apMacros[2].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderBlurX13_480CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBlurX13_480CS() : BSImagespaceComputeShader("ISBlur13_X_480_CS") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderBlur13_X_480_CS";
        pFXFilename = "ISBlurCS";

        RESERVE_NAMES(PixelConstantNamesA, 15);
        PixelConstantNamesA.Add("ScreenInfos");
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

        TextureNamesA.Add("Image");

        uiVersion = 5;
        ucMinTempRegisters = 9;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXTAP";
        apMacros->Definition = "13";
        apMacros[1].Name = "GRIDSIZE_X";
        apMacros[1].Definition = "480";
        apMacros[2].Name = 0;
        apMacros[2].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderBlurX11_480CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBlurX11_480CS() : BSImagespaceComputeShader("ISBlur11_X_480_CS") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderBlur11_X_480_CS";
        pFXFilename = "ISBlurCS";

        RESERVE_NAMES(PixelConstantNamesA, 13);
        PixelConstantNamesA.Add("ScreenInfos");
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

        TextureNamesA.Add("Image");

        uiVersion = 5;
        ucMinTempRegisters = 9;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXTAP";
        apMacros->Definition = "11";
        apMacros[1].Name = "GRIDSIZE_X";
        apMacros[1].Definition = "480";
        apMacros[2].Name = 0;
        apMacros[2].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderBlurX9_480CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBlurX9_480CS() : BSImagespaceComputeShader("ISBlur9_X_480_CS") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderBlur9_X_480_CS";
        pFXFilename = "ISBlurCS";

        RESERVE_NAMES(PixelConstantNamesA, 11);
        PixelConstantNamesA.Add("ScreenInfos");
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

        TextureNamesA.Add("Image");

        uiVersion = 5;
        ucMinTempRegisters = 9;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXTAP";
        apMacros->Definition = "9";
        apMacros[1].Name = "GRIDSIZE_X";
        apMacros[1].Definition = "480";
        apMacros[2].Name = 0;
        apMacros[2].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderBlurX7_480CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBlurX7_480CS() : BSImagespaceComputeShader("ISBlur7_X_480_CS") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderBlur7_X_480_CS";
        pFXFilename = "ISBlurCS";

        RESERVE_NAMES(PixelConstantNamesA, 9);
        PixelConstantNamesA.Add("ScreenInfos");
        PixelConstantNamesA.Add("BlurScale");
        PixelConstantNamesA.Add("BlurOffsets");
        PixelConstantNamesA.Add("BlurOffsets[1]");
        PixelConstantNamesA.Add("BlurOffsets[2]");
        PixelConstantNamesA.Add("BlurOffsets[3]");
        PixelConstantNamesA.Add("BlurOffsets[4]");
        PixelConstantNamesA.Add("BlurOffsets[5]");
        PixelConstantNamesA.Add("BlurOffsets[6]");

        TextureNamesA.Add("Image");

        uiVersion = 5;
        ucMinTempRegisters = 9;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXTAP";
        apMacros->Definition = "7";
        apMacros[1].Name = "GRIDSIZE_X";
        apMacros[1].Definition = "480";
        apMacros[2].Name = 0;
        apMacros[2].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderBlurX5_480CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBlurX5_480CS() : BSImagespaceComputeShader("ISBlur5_X_480_CS") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderBlur5_X_480_CS";
        pFXFilename = "ISBlurCS";

        RESERVE_NAMES(PixelConstantNamesA, 7);
        PixelConstantNamesA.Add("ScreenInfos");
        PixelConstantNamesA.Add("BlurScale");
        PixelConstantNamesA.Add("BlurOffsets");
        PixelConstantNamesA.Add("BlurOffsets[1]");
        PixelConstantNamesA.Add("BlurOffsets[2]");
        PixelConstantNamesA.Add("BlurOffsets[3]");
        PixelConstantNamesA.Add("BlurOffsets[4]");

        TextureNamesA.Add("Image");

        uiVersion = 5;
        ucMinTempRegisters = 9;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXTAP";
        apMacros->Definition = "5";
        apMacros[1].Name = "GRIDSIZE_X";
        apMacros[1].Definition = "480";
        apMacros[2].Name = 0;
        apMacros[2].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderBlurX3_480CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBlurX3_480CS() : BSImagespaceComputeShader("ISBlur3_X_480_CS") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderBlur3_X_480_CS";
        pFXFilename = "ISBlurCS";

        RESERVE_NAMES(PixelConstantNamesA, 5);
        PixelConstantNamesA.Add("ScreenInfos");
        PixelConstantNamesA.Add("BlurScale");
        PixelConstantNamesA.Add("BlurOffsets");
        PixelConstantNamesA.Add("BlurOffsets[1]");
        PixelConstantNamesA.Add("BlurOffsets[2]");

        TextureNamesA.Add("Image");

        uiVersion = 5;
        ucMinTempRegisters = 9;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXTAP";
        apMacros->Definition = "3";
        apMacros[1].Name = "GRIDSIZE_X";
        apMacros[1].Definition = "480";
        apMacros[2].Name = 0;
        apMacros[2].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderBlurY15_270CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBlurY15_270CS() : BSImagespaceComputeShader("ISBlur15_Y_270_CS") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderBlur15_Y_270_CS";
        pFXFilename = "ISBlurCS";

        RESERVE_NAMES(PixelConstantNamesA, 17);
        PixelConstantNamesA.Add("ScreenInfos");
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

        TextureNamesA.Add("Image");

        uiVersion = 5;
        ucMinTempRegisters = 9;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXTAP";
        apMacros->Definition = "13";
        apMacros[1].Name = "GRIDSIZE_Y";
        apMacros[1].Definition = "270";
        apMacros[2].Name = 0;
        apMacros[2].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderBlurY13_270CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBlurY13_270CS() : BSImagespaceComputeShader("ISBlur13_Y_270_CS") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderBlur13_Y_270_CS";
        pFXFilename = "ISBlurCS";

        RESERVE_NAMES(PixelConstantNamesA, 15);
        PixelConstantNamesA.Add("ScreenInfos");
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

        TextureNamesA.Add("Image");

        uiVersion = 5;
        ucMinTempRegisters = 9;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXTAP";
        apMacros->Definition = "13";
        apMacros[1].Name = "GRIDSIZE_Y";
        apMacros[1].Definition = "270";
        apMacros[2].Name = 0;
        apMacros[2].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderBlurY11_270CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBlurY11_270CS() : BSImagespaceComputeShader("ISBlur11_Y_270_CS") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderBlur11_Y_270_CS";
        pFXFilename = "ISBlurCS";

        RESERVE_NAMES(PixelConstantNamesA, 13);
        PixelConstantNamesA.Add("ScreenInfos");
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

        TextureNamesA.Add("Image");

        uiVersion = 5;
        ucMinTempRegisters = 9;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXTAP";
        apMacros->Definition = "11";
        apMacros[1].Name = "GRIDSIZE_Y";
        apMacros[1].Definition = "270";
        apMacros[2].Name = 0;
        apMacros[2].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderBlurY9_270CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBlurY9_270CS() : BSImagespaceComputeShader("ISBlur9_Y_270_CS") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderBlur9_Y_270_CS";
        pFXFilename = "ISBlurCS";

        RESERVE_NAMES(PixelConstantNamesA, 11);
        PixelConstantNamesA.Add("ScreenInfos");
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

        TextureNamesA.Add("Image");

        uiVersion = 5;
        ucMinTempRegisters = 9;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXTAP";
        apMacros->Definition = "9";
        apMacros[1].Name = "GRIDSIZE_Y";
        apMacros[1].Definition = "270";
        apMacros[2].Name = 0;
        apMacros[2].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderBlurY7_270CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBlurY7_270CS() : BSImagespaceComputeShader("ISBlur7_Y_270_CS") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderBlur7_Y_270_CS";
        pFXFilename = "ISBlurCS";

        RESERVE_NAMES(PixelConstantNamesA, 9);
        PixelConstantNamesA.Add("ScreenInfos");
        PixelConstantNamesA.Add("BlurScale");
        PixelConstantNamesA.Add("BlurOffsets");
        PixelConstantNamesA.Add("BlurOffsets[1]");
        PixelConstantNamesA.Add("BlurOffsets[2]");
        PixelConstantNamesA.Add("BlurOffsets[3]");
        PixelConstantNamesA.Add("BlurOffsets[4]");
        PixelConstantNamesA.Add("BlurOffsets[5]");
        PixelConstantNamesA.Add("BlurOffsets[6]");

        TextureNamesA.Add("Image");

        uiVersion = 5;
        ucMinTempRegisters = 9;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXTAP";
        apMacros->Definition = "7";
        apMacros[1].Name = "GRIDSIZE_Y";
        apMacros[1].Definition = "270";
        apMacros[2].Name = 0;
        apMacros[2].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderBlurY5_270CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBlurY5_270CS() : BSImagespaceComputeShader("ISBlur5_Y_270_CS") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderBlur5_Y_270CS";
        pFXFilename = "ISBlurCS";

        RESERVE_NAMES(PixelConstantNamesA, 7);
        PixelConstantNamesA.Add("ScreenInfos");
        PixelConstantNamesA.Add("BlurScale");
        PixelConstantNamesA.Add("BlurOffsets");
        PixelConstantNamesA.Add("BlurOffsets[1]");
        PixelConstantNamesA.Add("BlurOffsets[2]");
        PixelConstantNamesA.Add("BlurOffsets[3]");
        PixelConstantNamesA.Add("BlurOffsets[4]");

        TextureNamesA.Add("Image");

        uiVersion = 5;
        ucMinTempRegisters = 9;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXTAP";
        apMacros->Definition = "5";
        apMacros[1].Name = "GRIDSIZE_Y";
        apMacros[1].Definition = "270";
        apMacros[2].Name = 0;
        apMacros[2].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderBlurY3_270CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBlurY3_270CS() : BSImagespaceComputeShader("ISBlur3_Y_270_CS") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderBlur3_Y_270_CS";
        pFXFilename = "ISBlurCS";

        RESERVE_NAMES(PixelConstantNamesA, 5);
        PixelConstantNamesA.Add("ScreenInfos");
        PixelConstantNamesA.Add("BlurScale");
        PixelConstantNamesA.Add("BlurOffsets");
        PixelConstantNamesA.Add("BlurOffsets[1]");
        PixelConstantNamesA.Add("BlurOffsets[2]");

        TextureNamesA.Add("Image");

        uiVersion = 5;
        ucMinTempRegisters = 9;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXTAP";
        apMacros->Definition = "3";
        apMacros[1].Name = "GRIDSIZE_Y";
        apMacros[1].Definition = "270";
        apMacros[2].Name = 0;
        apMacros[2].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderBrightPassHDRBlurY15_180CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBrightPassHDRBlurY15_180CS() : BSImagespaceComputeShader("ISBrightPassBlurY15_180CS") {
        pTextures.SetSize(3);
        pTechniqueName = "BSImagespaceShaderBrightPassBlurY15_180CS";
        pFXFilename = "ISBlurCS";

        RESERVE_NAMES(PixelConstantNamesA, 3);
        PixelConstantNamesA.Add("ScreenInfos");
        PixelConstantNamesA.Add("BlurBrightPass");
        PixelConstantNamesA.Add("BlurScale");

        TextureNamesA.Add("Image");
        TextureNamesA.Add("AvgLum");

        uiVersion = 5;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderBrightPassHDRBlurY15_270CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBrightPassHDRBlurY15_270CS() : BSImagespaceComputeShader("ISBrightPassBlurY15_270CS") {
        pTextures.SetSize(3);
        pTechniqueName = "BSImagespaceShaderBrightPassBlurY15_270CS";
        pFXFilename = "ISBlurCS";

        RESERVE_NAMES(PixelConstantNamesA, 3);
        PixelConstantNamesA.Add("ScreenInfos");
        PixelConstantNamesA.Add("BlurBrightPass");
        PixelConstantNamesA.Add("BlurScale");

        TextureNamesA.Add("Image");
        TextureNamesA.Add("AvgLum");

        uiVersion = 5;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderBrightPassHDRBlurY15_1024CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBrightPassHDRBlurY15_1024CS() : BSImagespaceComputeShader("ISBrightPassBlurY15_1024CS") {
        pTextures.SetSize(3);
        pTechniqueName = "BSImagespaceShaderBrightPassBlurY15_1024CS";
        pFXFilename = "ISBlurCS";

        RESERVE_NAMES(PixelConstantNamesA, 3);
        PixelConstantNamesA.Add("ScreenInfos");
        PixelConstantNamesA.Add("BlurBrightPass");
        PixelConstantNamesA.Add("BlurScale");

        TextureNamesA.Add("Image");
        TextureNamesA.Add("AvgLum");

        uiVersion = 5;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderBrightPassBlurY15_270CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBrightPassBlurY15_270CS() : BSImagespaceComputeShader("ISBrightPassBlur13_Y_270_CS") {
        pTextures.SetSize(3);
        pTechniqueName = "BSImagespaceShaderBrightPassBlur15_Y_270_CS";
        pFXFilename = "ISBlurCS";

        RESERVE_NAMES(PixelConstantNamesA, 18);
        PixelConstantNamesA.Add("ScreenInfos");
        PixelConstantNamesA.Add("BlurBrightPass");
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

        TextureNamesA.Add("Image");
        TextureNamesA.Add("AvgLum");

        uiVersion = 5;
        ucMinTempRegisters = 9;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXTAP";
        apMacros->Definition = "15";
        apMacros[1].Name = "GRIDSIZE_Y";
        apMacros[1].Definition = "270";
        apMacros[2].Name = "BRIGHTPASS";
        apMacros[2].Definition = "";
        apMacros[3].Name = 0;
        apMacros[3].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderBrightPassBlurY13_270CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBrightPassBlurY13_270CS() : BSImagespaceComputeShader("ISBrightPassBlur13_Y_270_CS") {
        pTextures.SetSize(3);
        pTechniqueName = "BSImagespaceShaderBrightPassBlur13_Y_270_CS";
        pFXFilename = "ISBlurCS";

        RESERVE_NAMES(PixelConstantNamesA, 16);
        PixelConstantNamesA.Add("ScreenInfos");
        PixelConstantNamesA.Add("BlurBrightPass");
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

        TextureNamesA.Add("Image");
        TextureNamesA.Add("AvgLum");

        uiVersion = 5;
        ucMinTempRegisters = 9;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXTAP";
        apMacros->Definition = "13";
        apMacros[1].Name = "GRIDSIZE_Y";
        apMacros[1].Definition = "270";
        apMacros[2].Name = "BRIGHTPASS";
        apMacros[2].Definition = "";
        apMacros[3].Name = 0;
        apMacros[3].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderBrightPassBlurY11_270CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBrightPassBlurY11_270CS() : BSImagespaceComputeShader("ISBrightPassBlur11_Y_270_CS") {
        pTextures.SetSize(3);
        pTechniqueName = "BSImagespaceShaderBrightPassBlur11_Y_270_CS";
        pFXFilename = "ISBlurCS";

        RESERVE_NAMES(PixelConstantNamesA, 14);
        PixelConstantNamesA.Add("ScreenInfos");
        PixelConstantNamesA.Add("BlurBrightPass");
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

        TextureNamesA.Add("Image");
        TextureNamesA.Add("AvgLum");

        uiVersion = 5;
        ucMinTempRegisters = 9;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXTAP";
        apMacros->Definition = "11";
        apMacros[1].Name = "GRIDSIZE_Y";
        apMacros[1].Definition = "270";
        apMacros[2].Name = "BRIGHTPASS";
        apMacros[2].Definition = "";
        apMacros[3].Name = 0;
        apMacros[3].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderBrightPassBlurY9_270CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBrightPassBlurY9_270CS() : BSImagespaceComputeShader("ISBrightPassBlur9_Y_270_CS") {
        pTextures.SetSize(3);
        pTechniqueName = "BSImagespaceShaderBrightPassBlur9_Y_270_CS";
        pFXFilename = "ISBlurCS";

        RESERVE_NAMES(PixelConstantNamesA, 12);
        PixelConstantNamesA.Add("ScreenInfos");
        PixelConstantNamesA.Add("BlurBrightPass");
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

        TextureNamesA.Add("Image");
        TextureNamesA.Add("AvgLum");

        uiVersion = 5;
        ucMinTempRegisters = 9;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXTAP";
        apMacros->Definition = "9";
        apMacros[1].Name = "GRIDSIZE_Y";
        apMacros[1].Definition = "270";
        apMacros[2].Name = 0;
        apMacros[2].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderBrightPassBlurY7_270CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBrightPassBlurY7_270CS() : BSImagespaceComputeShader("ISBrightPassBlur7_Y_270_CS") {
        pTextures.SetSize(3);
        pTechniqueName = "BSImagespaceShaderBrightPassBlur7_Y_270_CS";
        pFXFilename = "ISBlurCS";

        RESERVE_NAMES(PixelConstantNamesA, 10);
        PixelConstantNamesA.Add("ScreenInfos");
        PixelConstantNamesA.Add("BlurBrightPass");
        PixelConstantNamesA.Add("BlurScale");
        PixelConstantNamesA.Add("BlurOffsets");
        PixelConstantNamesA.Add("BlurOffsets[1]");
        PixelConstantNamesA.Add("BlurOffsets[2]");
        PixelConstantNamesA.Add("BlurOffsets[3]");
        PixelConstantNamesA.Add("BlurOffsets[4]");
        PixelConstantNamesA.Add("BlurOffsets[5]");
        PixelConstantNamesA.Add("BlurOffsets[6]");

        TextureNamesA.Add("Image");
        TextureNamesA.Add("AvgLum");

        uiVersion = 5;
        ucMinTempRegisters = 9;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXTAP";
        apMacros->Definition = "7";
        apMacros[1].Name = "GRIDSIZE_Y";
        apMacros[1].Definition = "270";
        apMacros[2].Name = "BRIGHTPASS";
        apMacros[2].Definition = "";
        apMacros[3].Name = 0;
        apMacros[3].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderBrightPassBlurY5_270CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBrightPassBlurY5_270CS() : BSImagespaceComputeShader("ISBrightPassBlur5_Y_270_CS") {
        pTextures.SetSize(3);
        pTechniqueName = "BSImagespaceShaderBrightPassBlur5_Y_270CS";
        pFXFilename = "ISBlurCS";

        RESERVE_NAMES(PixelConstantNamesA, 8);
        PixelConstantNamesA.Add("ScreenInfos");
        PixelConstantNamesA.Add("BlurBrightPass");
        PixelConstantNamesA.Add("BlurScale");
        PixelConstantNamesA.Add("BlurOffsets");
        PixelConstantNamesA.Add("BlurOffsets[1]");
        PixelConstantNamesA.Add("BlurOffsets[2]");
        PixelConstantNamesA.Add("BlurOffsets[3]");
        PixelConstantNamesA.Add("BlurOffsets[4]");

        TextureNamesA.Add("Image");
        TextureNamesA.Add("AvgLum");

        uiVersion = 5;
        ucMinTempRegisters = 9;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXTAP";
        apMacros->Definition = "5";
        apMacros[1].Name = "GRIDSIZE_Y";
        apMacros[1].Definition = "270";
        apMacros[2].Name = "BRIGHTPASS";
        apMacros[2].Definition = "";
        apMacros[3].Name = 0;
        apMacros[3].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderBrightPassBlurY3_270CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBrightPassBlurY3_270CS() : BSImagespaceComputeShader("ISBrightPassBlur3_Y_270_CS") {
        pTextures.SetSize(3);
        pTechniqueName = "BSImagespaceShaderBrightPassBlur3_Y_270_CS";
        pFXFilename = "ISBlurCS";

        RESERVE_NAMES(PixelConstantNamesA, 6);
        PixelConstantNamesA.Add("ScreenInfos");
        PixelConstantNamesA.Add("BlurBrightPass");
        PixelConstantNamesA.Add("BlurScale");
        PixelConstantNamesA.Add("BlurOffsets");
        PixelConstantNamesA.Add("BlurOffsets[1]");
        PixelConstantNamesA.Add("BlurOffsets[2]");

        TextureNamesA.Add("Image");
        TextureNamesA.Add("AvgLum");

        uiVersion = 5;
        ucMinTempRegisters = 9;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXTAP";
        apMacros->Definition = "3";
        apMacros[1].Name = "GRIDSIZE_Y";
        apMacros[1].Definition = "270";
        apMacros[2].Name = "BRIGHTPASS";
        apMacros[2].Definition = "";
        apMacros[3].Name = 0;
        apMacros[3].Definition = 0;
        return apMacros;
    }
};

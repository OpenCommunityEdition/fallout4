#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderBlur3 : public BSImagespaceShader {
public:
    BSImagespaceShaderBlur3() : BSImagespaceShader("ISBlur3") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderBlur3";
        pFXFilename = "ISBlur";

        RESERVE_NAMES(PixelConstantNamesA, 4);
        PixelConstantNamesA.Add("BlurScale");
        PixelConstantNamesA.Add("BlurOffsets");
        PixelConstantNamesA.Add("BlurOffsets[1]");
        PixelConstantNamesA.Add("BlurOffsets[2]");

        TextureNamesA.Add("Image");

        uiVersion = 5;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXTAP";
        apMacros->Definition = "3";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderBlur5 : public BSImagespaceShader {
public:
    BSImagespaceShaderBlur5() : BSImagespaceShader("ISBlur5") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderBlur5";
        pFXFilename = "ISBlur";

        RESERVE_NAMES(PixelConstantNamesA, 6);
        PixelConstantNamesA.Add("BlurScale");
        PixelConstantNamesA.Add("BlurOffsets");
        PixelConstantNamesA.Add("BlurOffsets[1]");
        PixelConstantNamesA.Add("BlurOffsets[2]");
        PixelConstantNamesA.Add("BlurOffsets[3]");
        PixelConstantNamesA.Add("BlurOffsets[4]");

        TextureNamesA.Add("Image");

        uiVersion = 5;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXTAP";
        apMacros->Definition = "5";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderBlur7 : public BSImagespaceShader {
public:
    BSImagespaceShaderBlur7() : BSImagespaceShader("ISBlur7") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderBlur7";
        pFXFilename = "ISBlur";

        RESERVE_NAMES(PixelConstantNamesA, 8);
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
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXTAP";
        apMacros->Definition = "7";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderBlur9 : public BSImagespaceShader {
public:
    BSImagespaceShaderBlur9() : BSImagespaceShader("ISBlur9") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderBlur9";
        pFXFilename = "ISBlur";

        RESERVE_NAMES(PixelConstantNamesA, 10);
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
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXTAP";
        apMacros->Definition = "9";
        apMacros[1].Name = "COLORRANGE";
        apMacros[1].Definition = "";
        apMacros[2].Name = 0;
        apMacros[2].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderBlur11 : public BSImagespaceShader {
public:
    BSImagespaceShaderBlur11() : BSImagespaceShader("ISBlur11") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderBlur11";
        pFXFilename = "ISBlur";

        RESERVE_NAMES(PixelConstantNamesA, 12);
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
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXTAP";
        apMacros->Definition = "11";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderBlur13 : public BSImagespaceShader {
public:
    BSImagespaceShaderBlur13() : BSImagespaceShader("ISBlur13") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderBlur13";
        pFXFilename = "ISBlur";

        RESERVE_NAMES(PixelConstantNamesA, 14);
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
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXTAP";
        apMacros->Definition = "13";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderBlur15 : public BSImagespaceShader {
public:
    BSImagespaceShaderBlur15() : BSImagespaceShader("ISBlur15") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderBlur15";
        pFXFilename = "ISBlur";

        RESERVE_NAMES(PixelConstantNamesA, 16);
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
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderNonHDRBlur3 : public BSImagespaceShader {
public:
    BSImagespaceShaderNonHDRBlur3() : BSImagespaceShader("ISNonHDRBlur3") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImageSpaceShaderNonHDRBlur3";
        pFXFilename = "ISBlur";

        RESERVE_NAMES(PixelConstantNamesA, 4);
        PixelConstantNamesA.Add("BlurScale");
        PixelConstantNamesA.Add("BlurOffsets");
        PixelConstantNamesA.Add("BlurOffsets[1]");
        PixelConstantNamesA.Add("BlurOffsets[2]");

        TextureNamesA.Add("Image");

        uiVersion = 5;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXTAP";
        apMacros->Definition = "3";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderNonHDRBlur5 : public BSImagespaceShader {
public:
    BSImagespaceShaderNonHDRBlur5() : BSImagespaceShader("ISNonHDRBlur5") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImageSpaceShaderNonHDRBlur5";
        pFXFilename = "ISBlur";

        RESERVE_NAMES(PixelConstantNamesA, 6);
        PixelConstantNamesA.Add("BlurScale");
        PixelConstantNamesA.Add("BlurOffsets");
        PixelConstantNamesA.Add("BlurOffsets[1]");
        PixelConstantNamesA.Add("BlurOffsets[2]");
        PixelConstantNamesA.Add("BlurOffsets[3]");
        PixelConstantNamesA.Add("BlurOffsets[4]");

        TextureNamesA.Add("Image");

        uiVersion = 5;
        ucMinTempRegisters = 7;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXTAP";
        apMacros->Definition = "5";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderNonHDRBlur7 : public BSImagespaceShader {
public:
    BSImagespaceShaderNonHDRBlur7() : BSImagespaceShader("ISNonHDRBlur7") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImageSpaceShaderNonHDRBlur7";
        pFXFilename = "ISBlur";

        RESERVE_NAMES(PixelConstantNamesA, 8);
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
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXTAP";
        apMacros->Definition = "7";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderNonHDRBlur9 : public BSImagespaceShader {
public:
    BSImagespaceShaderNonHDRBlur9() : BSImagespaceShader("ISNonHDRBlur9") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImageSpaceShaderNonHDRBlur9";
        pFXFilename = "ISBlur";

        RESERVE_NAMES(PixelConstantNamesA, 10);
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
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXTAP";
        apMacros->Definition = "9";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderNonHDRBlur11 : public BSImagespaceShader {
public:
    BSImagespaceShaderNonHDRBlur11() : BSImagespaceShader("ISNonHDRBlur11") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImageSpaceShaderNonHDRBlur11";
        pFXFilename = "ISBlur";

        RESERVE_NAMES(PixelConstantNamesA, 12);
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
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXTAP";
        apMacros->Definition = "11";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderNonHDRBlur13 : public BSImagespaceShader {
public:
    BSImagespaceShaderNonHDRBlur13() : BSImagespaceShader("ISNonHDRBlur13") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImageSpaceShaderNonHDRBlur13";
        pFXFilename = "ISBlur";

        RESERVE_NAMES(PixelConstantNamesA, 14);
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
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXTAP";
        apMacros->Definition = "13";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderNonHDRBlur15 : public BSImagespaceShader {
public:
    BSImagespaceShaderNonHDRBlur15() : BSImagespaceShader("ISNonHDRBlur15") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImageSpaceShaderNonHDRBlur15";
        pFXFilename = "ISBlur";

        RESERVE_NAMES(PixelConstantNamesA, 16);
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
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXTAP";
        apMacros->Definition = "15";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderBrightPassBlur3 : public BSImagespaceShader {
public:
    BSImagespaceShaderBrightPassBlur3() : BSImagespaceShader("ISBrightPassBlur3") {
        pTextures.SetSize(3);
        pTechniqueName = "BSImagespaceShaderBrightPassBlur3";
        pFXFilename = "ISBlur";

        RESERVE_NAMES(PixelConstantNamesA, 5);
        PixelConstantNamesA.Add("BlurBrightPass");
        PixelConstantNamesA.Add("BlurScale");
        PixelConstantNamesA.Add("BlurOffsets");
        PixelConstantNamesA.Add("BlurOffsets[1]");
        PixelConstantNamesA.Add("BlurOffsets[2]");

        TextureNamesA.Add("Image");
        TextureNamesA.Add("AvgLum");

        uiVersion = 5;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXTAP";
        apMacros->Definition = "3";
        apMacros[1].Name = "BRIGHTPASS";
        apMacros[1].Definition = "";
        apMacros[2].Name = 0;
        apMacros[2].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderBrightPassBlur5 : public BSImagespaceShader {
public:
    BSImagespaceShaderBrightPassBlur5() : BSImagespaceShader("ISBrightPassBlur5") {
        pTextures.SetSize(3);
        pTechniqueName = "BSImagespaceShaderBrightPassBlur5";
        pFXFilename = "ISBlur";

        RESERVE_NAMES(PixelConstantNamesA, 7);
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
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXTAP";
        apMacros->Definition = "5";
        apMacros[1].Name = "BRIGHTPASS";
        apMacros[1].Definition = "";
        apMacros[2].Name = 0;
        apMacros[2].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderBrightPassBlur7 : public BSImagespaceShader {
public:
    BSImagespaceShaderBrightPassBlur7() : BSImagespaceShader("ISBrightPassBlur7") {
        pTextures.SetSize(3);
        pTechniqueName = "BSImagespaceShaderBrightPassBlur7";
        pFXFilename = "ISBlur";

        RESERVE_NAMES(PixelConstantNamesA, 9);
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
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXTAP";
        apMacros->Definition = "7";
        apMacros[1].Name = "BRIGHTPASS";
        apMacros[1].Definition = "";
        apMacros[2].Name = 0;
        apMacros[2].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderBrightPassBlur9 : public BSImagespaceShader {
public:
    BSImagespaceShaderBrightPassBlur9() : BSImagespaceShader("ISBrightPassBlur9") {
        pTextures.SetSize(3);
        pTechniqueName = "BSImagespaceShaderBrightPassBlur9";
        pFXFilename = "ISBlur";

        RESERVE_NAMES(PixelConstantNamesA, 11);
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
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXTAP";
        apMacros->Definition = "9";
        apMacros[1].Name = "BRIGHTPASS";
        apMacros[1].Definition = "";
        apMacros[2].Name = 0;
        apMacros[2].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderBrightPassBlur11 : public BSImagespaceShader {
public:
    BSImagespaceShaderBrightPassBlur11() : BSImagespaceShader("ISBrightPassBlur11") {
        pTextures.SetSize(3);
        pTechniqueName = "BSImagespaceShaderBrightPassBlur11";
        pFXFilename = "ISBlur";

        RESERVE_NAMES(PixelConstantNamesA, 13);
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
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXTAP";
        apMacros->Definition = "11";
        apMacros[1].Name = "BRIGHTPASS";
        apMacros[1].Definition = "";
        apMacros[2].Name = 0;
        apMacros[2].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderBrightPassBlur13 : public BSImagespaceShader {
public:
    BSImagespaceShaderBrightPassBlur13() : BSImagespaceShader("ISBrightPassBlur13") {
        pTextures.SetSize(3);
        pTechniqueName = "BSImagespaceShaderBrightPassBlur13";
        pFXFilename = "ISBlur";

        RESERVE_NAMES(PixelConstantNamesA, 15);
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
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXTAP";
        apMacros->Definition = "13";
        apMacros[1].Name = "BRIGHTPASS";
        apMacros[1].Definition = "";
        apMacros[2].Name = 0;
        apMacros[2].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderBrightPassBlur15 : public BSImagespaceShader {
public:
    BSImagespaceShaderBrightPassBlur15() : BSImagespaceShader("ISBrightPassBlur15") {
        pTextures.SetSize(3);
        pTechniqueName = "BSImagespaceShaderBrightPassBlur15";
        pFXFilename = "ISBlur";

        RESERVE_NAMES(PixelConstantNamesA, 17);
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
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXTAP";
        apMacros->Definition = "15";
        apMacros[1].Name = "BRIGHTPASS";
        apMacros[1].Definition = "";
        apMacros[2].Name = 0;
        apMacros[2].Definition = 0;
        return apMacros;
    }
};

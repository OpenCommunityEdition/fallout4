#pragma once
#include "bsshader/bsimagespacecomputeshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderHDRBlurX15_320CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderHDRBlurX15_320CS();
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
    BSImagespaceShaderHDRBlurX15_480CS();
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
    BSImagespaceShaderHDRBlurX15_1024CS();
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
    BSImagespaceShaderBlurX15_480CS();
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
    BSImagespaceShaderBlurX13_480CS();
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
    BSImagespaceShaderBlurX11_480CS();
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
    BSImagespaceShaderBlurX9_480CS();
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
    BSImagespaceShaderBlurX7_480CS();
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
    BSImagespaceShaderBlurX5_480CS();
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
    BSImagespaceShaderBlurX3_480CS();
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
    BSImagespaceShaderBlurY15_270CS();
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
    BSImagespaceShaderBlurY13_270CS();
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
    BSImagespaceShaderBlurY11_270CS();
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
    BSImagespaceShaderBlurY9_270CS();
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
    BSImagespaceShaderBlurY7_270CS();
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
    BSImagespaceShaderBlurY5_270CS();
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
    BSImagespaceShaderBlurY3_270CS();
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
    BSImagespaceShaderBrightPassHDRBlurY15_180CS();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderBrightPassHDRBlurY15_270CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBrightPassHDRBlurY15_270CS();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderBrightPassHDRBlurY15_1024CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBrightPassHDRBlurY15_1024CS();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderBrightPassBlurY15_270CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBrightPassBlurY15_270CS();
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
    BSImagespaceShaderBrightPassBlurY13_270CS();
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
    BSImagespaceShaderBrightPassBlurY11_270CS();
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
    BSImagespaceShaderBrightPassBlurY9_270CS();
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
    BSImagespaceShaderBrightPassBlurY7_270CS();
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
    BSImagespaceShaderBrightPassBlurY5_270CS();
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
    BSImagespaceShaderBrightPassBlurY3_270CS();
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

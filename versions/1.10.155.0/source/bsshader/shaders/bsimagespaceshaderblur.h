#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderBlur3 : public BSImagespaceShader {
public:
    BSImagespaceShaderBlur3();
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
    BSImagespaceShaderBlur5();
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
    BSImagespaceShaderBlur7();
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
    BSImagespaceShaderBlur9();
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
    BSImagespaceShaderBlur11();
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
    BSImagespaceShaderBlur13();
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
    BSImagespaceShaderBlur15();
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
    BSImagespaceShaderNonHDRBlur3();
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
    BSImagespaceShaderNonHDRBlur5();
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
    BSImagespaceShaderNonHDRBlur7();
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
    BSImagespaceShaderNonHDRBlur9();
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
    BSImagespaceShaderNonHDRBlur11();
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
    BSImagespaceShaderNonHDRBlur13();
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
    BSImagespaceShaderNonHDRBlur15();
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
    BSImagespaceShaderBrightPassBlur3();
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
    BSImagespaceShaderBrightPassBlur5();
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
    BSImagespaceShaderBrightPassBlur7();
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
    BSImagespaceShaderBrightPassBlur9();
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
    BSImagespaceShaderBrightPassBlur11();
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
    BSImagespaceShaderBrightPassBlur13();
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
    BSImagespaceShaderBrightPassBlur15();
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

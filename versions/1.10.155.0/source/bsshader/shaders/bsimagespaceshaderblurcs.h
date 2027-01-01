#pragma once
#include "bsshader/bsimagespacecomputeshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderHDRBlurX15_320CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderHDRBlurX15_320CS();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderHDRBlurX15_480CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderHDRBlurX15_480CS();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderHDRBlurX15_1024CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderHDRBlurX15_1024CS();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderBlurX15_480CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBlurX15_480CS();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderBlurX13_480CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBlurX13_480CS();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderBlurX11_480CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBlurX11_480CS();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderBlurX9_480CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBlurX9_480CS();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderBlurX7_480CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBlurX7_480CS();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderBlurX5_480CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBlurX5_480CS();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderBlurX3_480CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBlurX3_480CS();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderBlurY15_270CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBlurY15_270CS();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderBlurY13_270CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBlurY13_270CS();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderBlurY11_270CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBlurY11_270CS();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderBlurY9_270CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBlurY9_270CS();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderBlurY7_270CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBlurY7_270CS();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderBlurY5_270CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBlurY5_270CS();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderBlurY3_270CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBlurY3_270CS();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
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
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderBrightPassBlurY13_270CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBrightPassBlurY13_270CS();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderBrightPassBlurY11_270CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBrightPassBlurY11_270CS();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderBrightPassBlurY9_270CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBrightPassBlurY9_270CS();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderBrightPassBlurY7_270CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBrightPassBlurY7_270CS();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderBrightPassBlurY5_270CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBrightPassBlurY5_270CS();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderBrightPassBlurY3_270CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderBrightPassBlurY3_270CS();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

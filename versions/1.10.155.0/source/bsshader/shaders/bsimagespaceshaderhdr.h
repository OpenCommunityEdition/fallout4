#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderHDRDownSample4 : public BSImagespaceShader {
public:
    BSImagespaceShaderHDRDownSample4();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderHDRDownSample16Lum : public BSImagespaceShader {
public:
    BSImagespaceShaderHDRDownSample16Lum();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderHDRDownSample4RGB2Lum : public BSImagespaceShader {
public:
    BSImagespaceShaderHDRDownSample4RGB2Lum();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderHDRDownSample16 : public BSImagespaceShader {
public:
    BSImagespaceShaderHDRDownSample16();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderHDRDownSample4LumClamp : public BSImagespaceShader {
public:
    BSImagespaceShaderHDRDownSample4LumClamp();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderHDRDownSample16LumClamp : public BSImagespaceShader {
public:
    BSImagespaceShaderHDRDownSample16LumClamp();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderHDRDownSample4LightAdapt : public BSImagespaceShader {
public:
    BSImagespaceShaderHDRDownSample4LightAdapt();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderHDRDownSample16LightAdapt : public BSImagespaceShader {
public:
    BSImagespaceShaderHDRDownSample16LightAdapt();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderHDRTonemapBlendCinematic : public BSImagespaceShader {
public:
    BSImagespaceShaderHDRTonemapBlendCinematic();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderHDRTonemapBlendCinematicFade : public BSImagespaceShader {
public:
    BSImagespaceShaderHDRTonemapBlendCinematicFade();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

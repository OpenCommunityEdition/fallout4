#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderDepthOfField : public BSImagespaceShader {
public:
    BSImagespaceShaderDepthOfField();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderDepthOfFieldFogged : public BSImagespaceShader {
public:
    BSImagespaceShaderDepthOfFieldFogged();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderDepthOfFieldSplitScreen : public BSImagespaceShader {
public:
    BSImagespaceShaderDepthOfFieldSplitScreen();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderDistantBlur : public BSImagespaceShader {
public:
    BSImagespaceShaderDistantBlur();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderDistantBlurFogged : public BSImagespaceShader {
public:
    BSImagespaceShaderDistantBlurFogged();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

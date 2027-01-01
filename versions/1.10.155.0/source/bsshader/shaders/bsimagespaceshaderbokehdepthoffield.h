#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderBokehDepthOfFieldPass1 : public BSImagespaceShader {
public:
    BSImagespaceShaderBokehDepthOfFieldPass1();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderBokehDepthOfFieldPass2 : public BSImagespaceShader {
public:
    BSImagespaceShaderBokehDepthOfFieldPass2();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderBokehDepthOfFieldPass3 : public BSImagespaceShader {
public:
    BSImagespaceShaderBokehDepthOfFieldPass3();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderBokehDepthOfFieldPass4 : public BSImagespaceShader {
public:
    BSImagespaceShaderBokehDepthOfFieldPass4();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderBokehDepthOfFieldPass4Fogged : public BSImagespaceShader {
public:
    BSImagespaceShaderBokehDepthOfFieldPass4Fogged();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

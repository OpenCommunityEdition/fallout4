#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderRadialBlur : public BSImagespaceShader {
public:
    BSImagespaceShaderRadialBlur();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "NUM_STEPS";
        apMacros->Definition = "2";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderRadialBlurMedium : public BSImagespaceShader {
public:
    BSImagespaceShaderRadialBlurMedium();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "NUM_STEPS";
        apMacros->Definition = "6";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderRadialBlurHigh : public BSImagespaceShader {
public:
    BSImagespaceShaderRadialBlurHigh();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "NUM_STEPS";
        apMacros->Definition = "10";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

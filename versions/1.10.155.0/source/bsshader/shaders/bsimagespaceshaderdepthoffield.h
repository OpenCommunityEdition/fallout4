#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderDepthOfField : public BSImagespaceShader {
public:
    BSImagespaceShaderDepthOfField();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = 0;
        apMacros->Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderDepthOfFieldFogged : public BSImagespaceShader {
public:
    BSImagespaceShaderDepthOfFieldFogged();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "FOGGED";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderDepthOfFieldSplitScreen : public BSImagespaceShader {
public:
    BSImagespaceShaderDepthOfFieldSplitScreen();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = 0;
        apMacros->Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderDistantBlur : public BSImagespaceShader {
public:
    BSImagespaceShaderDistantBlur();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "DISTANT";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderDistantBlurFogged : public BSImagespaceShader {
public:
    BSImagespaceShaderDistantBlurFogged();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "DISTANT";
        apMacros->Definition = "";
        apMacros[1].Name = "FOGGED";
        apMacros[1].Definition = "";
        apMacros[2].Name = 0;
        apMacros[2].Definition = 0;
        return apMacros;
    }
};

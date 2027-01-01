#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderBokehDepthOfFieldPass1 : public BSImagespaceShader {
public:
    BSImagespaceShaderBokehDepthOfFieldPass1();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "COC_GENERATION";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderBokehDepthOfFieldPass2 : public BSImagespaceShader {
public:
    BSImagespaceShaderBokehDepthOfFieldPass2();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "HORIZONTAL_BLUR";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderBokehDepthOfFieldPass3 : public BSImagespaceShader {
public:
    BSImagespaceShaderBokehDepthOfFieldPass3();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "VERTICAL_BLUR";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderBokehDepthOfFieldPass4 : public BSImagespaceShader {
public:
    BSImagespaceShaderBokehDepthOfFieldPass4();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "COMPOSITE";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderBokehDepthOfFieldPass4Fogged : public BSImagespaceShader {
public:
    BSImagespaceShaderBokehDepthOfFieldPass4Fogged();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "COMPOSITE";
        apMacros->Definition = "";
        apMacros[1].Name = "FOGGED";
        apMacros[1].Definition = "";
        apMacros[2].Name = 0;
        apMacros[2].Definition = 0;
        return apMacros;
    }
};

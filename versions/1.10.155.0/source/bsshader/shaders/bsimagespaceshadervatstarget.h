#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderVatsTargetDebug : public BSImagespaceShader {
public:
    BSImagespaceShaderVatsTargetDebug();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "VATS_DEBUG_COLOR";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderVatsTarget : public BSImagespaceShader {
public:
    BSImagespaceShaderVatsTarget();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = 0;
        apMacros->Definition = 0;
        return apMacros;
    }
};

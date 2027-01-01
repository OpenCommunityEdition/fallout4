#pragma once
#include "bsshader/bsimagespacecomputeshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderHDRDownSample4CS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderHDRDownSample4CS();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "DOWNSAMPLE";
        apMacros->Definition = "4";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderHDRDownSample4LumCS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderHDRDownSample4LumCS();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "DOWNSAMPLE";
        apMacros->Definition = "4";
        apMacros[1].Name = "LUM";
        apMacros[1].Definition = "";
        apMacros[2].Name = 0;
        apMacros[2].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderHDRDownSample16LumCS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderHDRDownSample16LumCS();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "DOWNSAMPLE";
        apMacros->Definition = "16";
        apMacros[1].Name = "LUM";
        apMacros[1].Definition = "";
        apMacros[2].Name = 0;
        apMacros[2].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderHDRDownSample64RGB2LumCS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderHDRDownSample64RGB2LumCS();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderHDRDownSample2LightAdaptCS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderHDRDownSample2LightAdaptCS();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderHDRTonemapBlendCinematicCS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderHDRTonemapBlendCinematicCS();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro *);
};

class BSImagespaceShaderHDRTonemapBlendCinematicFadeCS : public BSImagespaceComputeShader {
public:
    BSImagespaceShaderHDRTonemapBlendCinematicFadeCS();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro *);
};

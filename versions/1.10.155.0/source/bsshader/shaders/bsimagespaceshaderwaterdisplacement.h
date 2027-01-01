#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderWaterDisplacementClearSimulation : public BSImagespaceShader {
public:
    BSImagespaceShaderWaterDisplacementClearSimulation() :
        BSImagespaceShader("ISWaterDisplacementClearSimulation") {
        pTextures.SetSize(1);
        pTechniqueName = "BSISWaterDisplacementClearSimulation";
        pFXFilename = "ISWaterDisplacement";
        BSImagespaceShader::Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "CLEAR_SIMULATION";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderWaterDisplacementTexOffset : public BSImagespaceShader {
public:
    BSImagespaceShaderWaterDisplacementTexOffset();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "TEXCOORD_OFFSET";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderWaterDisplacementWadingRipple : public BSImagespaceShader {
public:
    BSImagespaceShaderWaterDisplacementWadingRipple();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "RIPPLE_MAKER_WADING";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderWaterDisplacementRainRipple : public BSImagespaceShader {
public:
    BSImagespaceShaderWaterDisplacementRainRipple() :
        BSImagespaceShader("ISWaterDisplacementRainRipple") {
        pTextures.SetSize(1);
        pTechniqueName = "BSISWaterDisplacementRainRipple";
        pFXFilename = "ISWaterDisplacement";
        BSImagespaceShader::Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "RIPPLE_MAKER_RAIN";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderWaterWadingHeightmap : public BSImagespaceShader {
public:
    BSImagespaceShaderWaterWadingHeightmap();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "HEIGHTMAP_WADING";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderWaterRainHeightmap : public BSImagespaceShader {
public:
    BSImagespaceShaderWaterRainHeightmap();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "HEIGHTMAP_RAIN";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderWaterBlendHeightmaps : public BSImagespaceShader {
public:
    BSImagespaceShaderWaterBlendHeightmaps();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "BLEND_HEIGHTMAPS";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderWaterSmoothHeightmap : public BSImagespaceShader {
public:
    BSImagespaceShaderWaterSmoothHeightmap();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "HEIGHTMAP_SMOOTH";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderWaterDisplacementNormals : public BSImagespaceShader {
public:
    BSImagespaceShaderWaterDisplacementNormals();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "NORMALS";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

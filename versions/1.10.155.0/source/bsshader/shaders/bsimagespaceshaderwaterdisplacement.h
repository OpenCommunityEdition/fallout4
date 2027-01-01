#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderWaterDisplacementClearSimulation : public BSImagespaceShader {
public:
    BSImagespaceShaderWaterDisplacementClearSimulation();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderWaterDisplacementTexOffset : public BSImagespaceShader {
public:
    BSImagespaceShaderWaterDisplacementTexOffset();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderWaterDisplacementWadingRipple : public BSImagespaceShader {
public:
    BSImagespaceShaderWaterDisplacementWadingRipple();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderWaterDisplacementRainRipple : public BSImagespaceShader {
public:
    BSImagespaceShaderWaterDisplacementRainRipple();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderWaterWadingHeightmap : public BSImagespaceShader {
public:
    BSImagespaceShaderWaterWadingHeightmap();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderWaterRainHeightmap : public BSImagespaceShader {
public:
    BSImagespaceShaderWaterRainHeightmap();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderWaterBlendHeightmaps : public BSImagespaceShader {
public:
    BSImagespaceShaderWaterBlendHeightmaps();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderWaterSmoothHeightmap : public BSImagespaceShader {
public:
    BSImagespaceShaderWaterSmoothHeightmap();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderWaterDisplacementNormals : public BSImagespaceShader {
public:
    BSImagespaceShaderWaterDisplacementNormals();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

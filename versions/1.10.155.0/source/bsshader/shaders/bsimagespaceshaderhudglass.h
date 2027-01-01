#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"
#include "gamebryo/corelibs/nimain/nicolor.h"

class BSRenderPass;
class BSTriShape;
class ImageSpaceEffectParam;
namespace BSGraphics { class Texture; struct ShaderMacro; }

class BSImagespaceShaderHUDGlass : public BSImagespaceShader {
public:
    BSImagespaceShaderHUDGlass();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderHUDGlassDropShadow : public BSImagespaceShader {
public:
    BSImagespaceShaderHUDGlassDropShadow();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderHUDGlassBlurY : public BSImagespaceShader {
public:
    BSImagespaceShaderHUDGlassBlurY();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderHUDGlassBlurX : public BSImagespaceShader {
public:
    BSImagespaceShaderHUDGlassBlurX();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderHUDGlassMarkers : public BSImagespaceShader {
public:
    BSImagespaceShaderHUDGlassMarkers();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
    virtual void SetupGeometry(BSRenderPass *);
    BSGraphics::Texture * pTexture;  // 0x240
    float fXOffset;  // 0x248
    float fYOffset;  // 0x24c
    NiColorA kColor;  // 0x250
};

class BSImagespaceShaderHUDGlassClear : public BSImagespaceShader {
public:
    BSImagespaceShaderHUDGlassClear();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
    virtual void SetupGeometry(BSRenderPass *);
};

class BSImagespaceShaderHUDGlassCopy : public BSImagespaceShader {
public:
    BSImagespaceShaderHUDGlassCopy();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
    virtual void SetupGeometry(BSRenderPass *);
    virtual void RestoreGeometry(BSRenderPass * apCurrentPass);
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
    NiColorA kColor;  // 0x240
};

#pragma once
#include "bsshader/imagespaceeffectparam.h"
#include "bsshader/shaders/bsimagespaceshader.h"

class BSRenderPass;
class BSTriShape;
class ImageSpaceEffectParam;
namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderCopyParam : public ImageSpaceEffectParam {
public:
    BSImagespaceShaderCopyParam(bool aUseMainCopyRendertarget) : UseMainCopyRendertarget(aUseMainCopyRendertarget) {}
    virtual ~BSImagespaceShaderCopyParam() {}
    bool UseMainCopyRendertarget;  // 0x8
};

class BSImagespaceShaderCopy : public BSImagespaceShader {
public:
    BSImagespaceShaderCopy();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
    void CopyRenderTarget(int aDest, int aSrc);
};

class BSImagespaceShaderCopyScaleBias : public BSImagespaceShader {
public:
    BSImagespaceShaderCopyScaleBias();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
    virtual void PreRender();
};

class BSImagespaceShaderCopyVisAlpha : public BSImagespaceShader {
public:
    BSImagespaceShaderCopyVisAlpha();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
    virtual void PreRender();
};

class BSImagespaceShaderTextureMask : public BSImagespaceShader {
public:
    BSImagespaceShaderTextureMask();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderGreyScale : public BSImagespaceShader {
public:
    BSImagespaceShaderGreyScale();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderDownsampleDepth : public BSImagespaceShader {
public:
    BSImagespaceShaderDownsampleDepth();
    virtual bool SetupTechnique(unsigned int);
    virtual void RestoreTechnique(unsigned int);
    virtual void SetupGeometry(BSRenderPass *);
    virtual void RestoreGeometry(BSRenderPass *);
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderCopyStencil : public BSImagespaceShader {
public:
    BSImagespaceShaderCopyStencil();
    virtual bool SetupTechnique(unsigned int);
    virtual void RestoreTechnique(unsigned int);
    virtual void SetupGeometry(BSRenderPass *);
    virtual void RestoreGeometry(BSRenderPass *);
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderCopyWaterMask : public BSImagespaceShader {
public:
    BSImagespaceShaderCopyWaterMask();
    virtual bool SetupTechnique(unsigned int);
    virtual void RestoreTechnique(unsigned int);
    virtual void SetupGeometry(BSRenderPass *);
    virtual void RestoreGeometry(BSRenderPass *);
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderCopyShadowMapToArray : public BSImagespaceShader {
public:
    BSImagespaceShaderCopyShadowMapToArray();
    virtual bool SetupTechnique(unsigned int);
    virtual void RestoreTechnique(unsigned int);
    virtual void SetupGeometry(BSRenderPass *);
    virtual void RestoreGeometry(BSRenderPass *);
    virtual void Render(BSTriShape * apGeometry, ImageSpaceEffectParam * apParam);
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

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
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = 0;
        apMacros->Definition = 0;
        return apMacros;
    }
    void CopyRenderTarget(int aDest, int aSrc);
};

class BSImagespaceShaderCopyScaleBias : public BSImagespaceShader {
public:
    BSImagespaceShaderCopyScaleBias();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "SCALE_BIAS";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
    virtual void PreRender();
};

class BSImagespaceShaderCopyVisAlpha : public BSImagespaceShader {
public:
    BSImagespaceShaderCopyVisAlpha();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "VIS_ALPHA";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
    virtual void PreRender();
};

class BSImagespaceShaderTextureMask : public BSImagespaceShader {
public:
    BSImagespaceShaderTextureMask();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "MASK";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderGreyScale : public BSImagespaceShader {
public:
    BSImagespaceShaderGreyScale();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "GREYSCALE";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderDownsampleDepth : public BSImagespaceShader {
public:
    BSImagespaceShaderDownsampleDepth();
    virtual bool SetupTechnique(unsigned int);
    virtual void RestoreTechnique(unsigned int);
    virtual void SetupGeometry(BSRenderPass *apRenderPass) {}
    virtual void RestoreGeometry(BSRenderPass *apRenderPass) {}
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "DOWNSAMPLE_DEPTH";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderCopyStencil : public BSImagespaceShader {
public:
    BSImagespaceShaderCopyStencil();
    virtual bool SetupTechnique(unsigned int auiValue) { return BeginTechnique(0, 0, 0, 0); }
    virtual void RestoreTechnique(unsigned int);
    virtual void SetupGeometry(BSRenderPass *apRenderPass) {}
    virtual void RestoreGeometry(BSRenderPass *apRenderPass) {}
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "COPY_STENCIL";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderCopyWaterMask : public BSImagespaceShader {
public:
    BSImagespaceShaderCopyWaterMask();
    virtual bool SetupTechnique(unsigned int auiValue) { return BeginTechnique(0, 0, 0, 0); }
    virtual void RestoreTechnique(unsigned int);
    virtual void SetupGeometry(BSRenderPass *apRenderPass) {}
    virtual void RestoreGeometry(BSRenderPass *apRenderPass) {}
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "COPY_STENCIL_AND_WATER_MAT_ID";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderCopyShadowMapToArray : public BSImagespaceShader {
public:
    BSImagespaceShaderCopyShadowMapToArray();
    virtual bool SetupTechnique(unsigned int auiValue) { return BeginTechnique(0, 0, 0, 0); }
    virtual void RestoreTechnique(unsigned int);
    virtual void SetupGeometry(BSRenderPass *apRenderPass) {}
    virtual void RestoreGeometry(BSRenderPass *apRenderPass) {}
    virtual void Render(BSTriShape * apGeometry, ImageSpaceEffectParam * apParam);
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "COPY_DEPTH";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

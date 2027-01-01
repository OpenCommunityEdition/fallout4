#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

class BSRenderPass;
class BSTriShape;
class ImageSpaceEffectParam;
namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderSSLRBlurH : public BSImagespaceShader {
public:
    enum VertexShaderConstants {
        VS_GEOMETRY_OFFSET,
        VS_VIEWPORT_SIZE,
        NUM_VS_CONSTANTS,
    };
    BSImagespaceShaderSSLRBlurH();
    virtual bool SetupTechnique(unsigned int);
    virtual void RestoreTechnique(unsigned int);
    virtual void SetupGeometry(BSRenderPass *apRenderPass) {}
    virtual void RestoreGeometry(BSRenderPass *apRenderPass) {}
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "HORIZONTAL";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderSSLRBlurV : public BSImagespaceShader {
public:
    BSImagespaceShaderSSLRBlurV();
    virtual bool SetupTechnique(unsigned int);
    virtual void RestoreTechnique(unsigned int);
    virtual void SetupGeometry(BSRenderPass *apRenderPass) {}
    virtual void RestoreGeometry(BSRenderPass *apRenderPass) {}
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "VERTICAL";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

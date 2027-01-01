#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"
#include "gamebryo/corelibs/nimain/bsdynamictrishape.h"

class BSRenderPass;
class BSShadowFrustumLight;
class BSTriShape;
class ImageSpaceEffectParam;
class NiColorA;
class NiPoint2;
namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderVLSSliceCoord : public BSImagespaceShader {
public:
    BSImagespaceShaderVLSSliceCoord();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = 0;
        apMacros->Definition = 0;
        return apMacros;
    }
    virtual void SetupGeometry(BSRenderPass *);
    virtual void RestoreGeometry(BSRenderPass *apRenderPass) {}
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
    BSShadowFrustumLight * pLight;  // 0x240
};

class BSImagespaceShaderVLSSliceInterp : public BSImagespaceShader {
public:
    BSImagespaceShaderVLSSliceInterp();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "SLICE_INTERP";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
    virtual void SetupGeometry(BSRenderPass *);
    virtual void RestoreGeometry(BSRenderPass *apRenderPass) {}
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
    BSShadowFrustumLight * pLight;  // 0x240
};

class BSImagespaceShaderVLSSliceStencil : public BSImagespaceShader {
public:
    BSImagespaceShaderVLSSliceStencil();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "SLICE_STENCIL";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
    virtual void SetupGeometry(BSRenderPass *);
    virtual void RestoreGeometry(BSRenderPass *apRenderPass) {}
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
    BSShadowFrustumLight * pLight;  // 0x240
};

class BSImagespaceShaderVLSSliceScatterRay : public BSImagespaceShader {
public:
    BSImagespaceShaderVLSSliceScatterRay();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "VLS_SLICE_SCATTER_RAY";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
    virtual void SetupGeometry(BSRenderPass *);
    virtual void RestoreGeometry(BSRenderPass *apRenderPass) {}
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
    BSShadowFrustumLight * pLight;  // 0x240
};

class BSImagespaceShaderVLSSliceScatterInterp : public BSImagespaceShader {
public:
    BSImagespaceShaderVLSSliceScatterInterp();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "VLS_SLICE_SCATTER_INTERP";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
    virtual void SetupGeometry(BSRenderPass *);
    virtual void RestoreGeometry(BSRenderPass *apRenderPass) {}
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
};

class VLSDynamicTriShape : public BSDynamicTriShape {
public:
    void UpdateDynamicTexCoords(NiPoint2 *, NiColorA *);
};

class BSImagespaceShaderVLSScatterAccum : public BSImagespaceShader {
public:
    BSImagespaceShaderVLSScatterAccum();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "VLS_SCATTER_ACCUM";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
    virtual void SetupGeometry(BSRenderPass *);
    virtual void RestoreGeometry(BSRenderPass *apRenderPass) {}
    virtual void Render(BSTriShape *apTriShape, ImageSpaceEffectParam *apImageSpaceEffectParam) {}
    BSShadowFrustumLight * pLight;  // 0x240
};

class BSImagespaceShaderVLSSpotLight : public BSImagespaceShader {
public:
    BSImagespaceShaderVLSSpotLight();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "VLS_LIGHT";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderVLSApplication : public BSImagespaceShader {
public:
    BSImagespaceShaderVLSApplication();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "APPLICATION";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderVLSComposite : public BSImagespaceShader {
public:
    BSImagespaceShaderVLSComposite();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "COMPOSITE";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

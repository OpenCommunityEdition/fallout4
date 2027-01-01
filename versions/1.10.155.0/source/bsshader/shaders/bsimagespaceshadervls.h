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
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
    virtual void SetupGeometry(BSRenderPass *);
    virtual void RestoreGeometry(BSRenderPass *);
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
    BSShadowFrustumLight * pLight;  // 0x240
};

class BSImagespaceShaderVLSSliceInterp : public BSImagespaceShader {
public:
    BSImagespaceShaderVLSSliceInterp();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
    virtual void SetupGeometry(BSRenderPass *);
    virtual void RestoreGeometry(BSRenderPass *);
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
    BSShadowFrustumLight * pLight;  // 0x240
};

class BSImagespaceShaderVLSSliceStencil : public BSImagespaceShader {
public:
    BSImagespaceShaderVLSSliceStencil();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
    virtual void SetupGeometry(BSRenderPass *);
    virtual void RestoreGeometry(BSRenderPass *);
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
    BSShadowFrustumLight * pLight;  // 0x240
};

class BSImagespaceShaderVLSSliceScatterRay : public BSImagespaceShader {
public:
    BSImagespaceShaderVLSSliceScatterRay();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
    virtual void SetupGeometry(BSRenderPass *);
    virtual void RestoreGeometry(BSRenderPass *);
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
    BSShadowFrustumLight * pLight;  // 0x240
};

class BSImagespaceShaderVLSSliceScatterInterp : public BSImagespaceShader {
public:
    BSImagespaceShaderVLSSliceScatterInterp();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
    virtual void SetupGeometry(BSRenderPass *);
    virtual void RestoreGeometry(BSRenderPass *);
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
};

class VLSDynamicTriShape : public BSDynamicTriShape {
public:
    void UpdateDynamicTexCoords(NiPoint2 *, NiColorA *);
};

class BSImagespaceShaderVLSScatterAccum : public BSImagespaceShader {
public:
    BSImagespaceShaderVLSScatterAccum();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
    virtual void SetupGeometry(BSRenderPass *);
    virtual void RestoreGeometry(BSRenderPass *);
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
    BSShadowFrustumLight * pLight;  // 0x240
};

class BSImagespaceShaderVLSSpotLight : public BSImagespaceShader {
public:
    BSImagespaceShaderVLSSpotLight();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderVLSApplication : public BSImagespaceShader {
public:
    BSImagespaceShaderVLSApplication();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderVLSComposite : public BSImagespaceShader {
public:
    BSImagespaceShaderVLSComposite();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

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
    BSImagespaceShaderVLSSliceCoord() : BSImagespaceShader("ISVLSCoord") {
        pLight = 0;
        pTextures.SetSize(3);
        pTechniqueName = "BSImagespaceShaderVLSSliceCoord";
        pFXFilename = "ISVLS_Coord";

        RESERVE_NAMES(PixelConstantNamesA, 2);
        PixelConstantNamesA.Add("islightonscreen_znear_zfar");
        PixelConstantNamesA.Add("lightscreenpos_numslice_numsampperslice");

        TextureNamesA.Add("Image");
        TextureNamesA.Add("Depth");

        uiVersion = 1;
        Initialize();
    }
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
    BSImagespaceShaderVLSSliceInterp() : BSImagespaceShader("ISVLSSliceInterp") {
        pLight = 0;
        pTextures.SetSize(3);
        pTechniqueName = "BSImagespaceShaderVLSSliceInterp";
        pFXFilename = "ISVLS";

        RESERVE_NAMES(PixelConstantNamesA, 2);
        PixelConstantNamesA.Add("islightonscreen_znear_zfar");
        PixelConstantNamesA.Add("lightscreenpos_numslice_numsampperslice");

        TextureNamesA.Add("Image");
        TextureNamesA.Add("slice_camz");

        uiVersion = 1;
        Initialize();
    }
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
    BSImagespaceShaderVLSSliceStencil() : BSImagespaceShader("ISVLSSliceStencil") {
        pLight = 0;
        pTextures.SetSize(3);
        pTechniqueName = "BSImagespaceShaderVLSSliceStencil";
        pFXFilename = "ISVLS_Stencil";

        RESERVE_NAMES(PixelConstantNamesA, 1);
        PixelConstantNamesA.Add("lightscreenpos_numslice_numsampperslice");

        TextureNamesA.Add("Image");
        TextureNamesA.Add("slice_interp");

        uiVersion = 1;
        Initialize();
    }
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
    BSImagespaceShaderVLSSliceScatterRay() : BSImagespaceShader("ISVLSSliceScatterRay") {
        pLight = 0;
        pTextures.SetSize(6);
        pTechniqueName = "BSImagespaceShaderVLSSliceScatterRay";
        pFXFilename = "ISVLS_SliceScatterRay";

        RESERVE_NAMES(PixelConstantNamesA, 16);
        PixelConstantNamesA.Add("lightcenter");
        PixelConstantNamesA.Add("lightposition");
        PixelConstantNamesA.Add("globalvieworigin");
        PixelConstantNamesA.Add("lightrightdir");
        PixelConstantNamesA.Add("lightspecularscale");
        PixelConstantNamesA.Add("lightspotdir");
        PixelConstantNamesA.Add("vls_numsamples_zfar_znear_zscale");
        PixelConstantNamesA.Add("localtolights");
        PixelConstantNamesA.Add("localtolightt");
        PixelConstantNamesA.Add("localtolightr");
        PixelConstantNamesA.Add("localtolightq");
        PixelConstantNamesA.Add("vlsattenuationscaleunknown");
        PixelConstantNamesA.Add("worldtolights");
        PixelConstantNamesA.Add("worldtolightt");
        PixelConstantNamesA.Add("worldtolightr");
        PixelConstantNamesA.Add("worldtolightq");

        TextureNamesA.Add("Image");
        TextureNamesA.Add("ShadowMap");
        TextureNamesA.Add("Depth");
        TextureNamesA.Add("slice_coord");
        TextureNamesA.Add("slice_camz");

        uiVersion = 1;
        Initialize();
    }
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
    BSImagespaceShaderVLSSliceScatterInterp() : BSImagespaceShader("ISVLSSliceScatterInterp") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderVLSSliceScatterInterp";
        pFXFilename = "ISVLS_SliceScatterInterp";

        RESERVE_NAMES(PixelConstantNamesA, 1);
        PixelConstantNamesA.Add("worldtolightr");

        TextureNamesA.Add("Image");

        uiVersion = 1;
        Initialize();
    }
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
    BSImagespaceShaderVLSScatterAccum() : BSImagespaceShader("ISVLSScatterAccum") {
        pLight = 0;
        pTextures.SetSize(6);
        pTechniqueName = "BSImagespaceShaderVLSScatterAccum";
        pFXFilename = "ISVLS_ScatterAccum";

        RESERVE_NAMES(PixelConstantNamesA, 16);
        PixelConstantNamesA.Add("lightcenter");
        PixelConstantNamesA.Add("lightposition");
        PixelConstantNamesA.Add("globalvieworigin");
        PixelConstantNamesA.Add("lightrightdir");
        PixelConstantNamesA.Add("lightspecularscale");
        PixelConstantNamesA.Add("lightspotdir");
        PixelConstantNamesA.Add("vls_numsamples_zfar_znear_zscale");
        PixelConstantNamesA.Add("localtolights");
        PixelConstantNamesA.Add("localtolightt");
        PixelConstantNamesA.Add("localtolightr");
        PixelConstantNamesA.Add("localtolightq");
        PixelConstantNamesA.Add("vlsattenuationscaleunknown");
        PixelConstantNamesA.Add("worldtolights");
        PixelConstantNamesA.Add("worldtolightt");
        PixelConstantNamesA.Add("worldtolightr");
        PixelConstantNamesA.Add("worldtolightq");

        TextureNamesA.Add("Image");
        TextureNamesA.Add("ShadowMap");
        TextureNamesA.Add("Depth");
        TextureNamesA.Add("scatter");
        TextureNamesA.Add("scatter_z");

        uiVersion = 1;
        Initialize();
    }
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
    BSImagespaceShaderVLSSpotLight() : BSImagespaceShader("ISVLSSpotLight") {
        pTextures.SetSize(4);
        pTechniqueName = "BSImagespaceShaderVLSSpotLight";
        pFXFilename = "ISVLS";

        RESERVE_NAMES(PixelConstantNamesA, 16);
        PixelConstantNamesA.Add("lightcenter");
        PixelConstantNamesA.Add("lightposition");
        PixelConstantNamesA.Add("globalvieworigin");
        PixelConstantNamesA.Add("lightrightdir");
        PixelConstantNamesA.Add("lightspecularscale");
        PixelConstantNamesA.Add("lightspotdir");
        PixelConstantNamesA.Add("vls_numsamples_zfar_znear_zscale");
        PixelConstantNamesA.Add("localtolights");
        PixelConstantNamesA.Add("localtolightt");
        PixelConstantNamesA.Add("localtolightr");
        PixelConstantNamesA.Add("localtolightq");
        PixelConstantNamesA.Add("vlsattenuationscaleunknown");
        PixelConstantNamesA.Add("worldtolights");
        PixelConstantNamesA.Add("worldtolightt");
        PixelConstantNamesA.Add("worldtolightr");
        PixelConstantNamesA.Add("worldtolightq");

        TextureNamesA.Add("Image");
        TextureNamesA.Add("ShadowMap");
        TextureNamesA.Add("Depth");

        uiVersion = 2;
        ucMinTempRegisters = 47;
        Initialize();
    }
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
    BSImagespaceShaderVLSApplication() : BSImagespaceShader("ISVLSApplication") {
        pTextures.SetSize(4);
        pTechniqueName = "BSImagespaceShaderVLSApplication";
        pFXFilename = "ISVLS";

        RESERVE_NAMES(PixelConstantNamesA, 3);
        PixelConstantNamesA.Add("lightcenter");
        PixelConstantNamesA.Add("lightcolor0");
        PixelConstantNamesA.Add("lightcolor");

        TextureNamesA.Add("Image");
        TextureNamesA.Add("NoiseLUT");
        TextureNamesA.Add("Depth");

        uiVersion = 1;
        Initialize();
    }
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
    BSImagespaceShaderVLSComposite() : BSImagespaceShader("ISVLSComposite") {
        pTextures.SetSize(3);
        pTechniqueName = "BSImagespaceShaderVLSComposite";
        pFXFilename = "ISVLS";

        RESERVE_NAMES(PixelConstantNamesA, 1);
        PixelConstantNamesA.Add("Param");

        TextureNamesA.Add("Image");
        TextureNamesA.Add("Depth");

        uiVersion = 1;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "COMPOSITE";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

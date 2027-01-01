#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"
#include "gamebryo/corelibs/nimain/nicolor.h"

class BSRenderPass;
class BSTriShape;
class ImageSpaceEffectParam;
namespace BSGraphics { class Texture; struct ShaderMacro; }

class BSImagespaceShaderHUDGlass : public BSImagespaceShader {
public:
    BSImagespaceShaderHUDGlass() : BSImagespaceShader("ISHUDGlass") {
        pTextures.SetSize(3);
        pTechniqueName = "BSImagespaceShaderHUDGlass";
        pFXFilename = "ISHUDGlass";

        PixelConstantNamesA.SetAllocSize(PixelConstantNamesA.QSize() + 2);
        PixelConstantNamesA.Add("TexelSize");
        PixelConstantNamesA.Add("Params0");

        TextureNamesA.Add("Image");
        TextureNamesA.Add("Blur");

        ucMinTempRegisters = 13;
        uiVersion = 0;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = 0;
        apMacros->Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderHUDGlassDropShadow : public BSImagespaceShader {
public:
    BSImagespaceShaderHUDGlassDropShadow() : BSImagespaceShader("ISHUDGlassDS") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderHUDGlassDropShadow";
        pFXFilename = "ISHUDGlass";

        TextureNamesA.Add("Image");

        uiVersion = 0;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "DROPSHADOW";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderHUDGlassBlurY : public BSImagespaceShader {
public:
    BSImagespaceShaderHUDGlassBlurY() : BSImagespaceShader("ISHUDGlassBY") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderHUDGlassBlurY";
        pFXFilename = "ISHUDGlass";

        TextureNamesA.Add("Image");

        uiVersion = 0;

        PixelConstantNamesA.SetAllocSize(PixelConstantNamesA.QSize() + 1);
        PixelConstantNamesA.Add("TexelSize");

        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "BLURY";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderHUDGlassBlurX : public BSImagespaceShader {
public:
    BSImagespaceShaderHUDGlassBlurX() : BSImagespaceShader("ISHUDGlassBX") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderHUDGlassBlurX";
        pFXFilename = "ISHUDGlass";

        TextureNamesA.Add("Image");

        uiVersion = 0;

        PixelConstantNamesA.SetAllocSize(PixelConstantNamesA.QSize() + 1);
        PixelConstantNamesA.Add("TexelSize");

        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "BLURX";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderHUDGlassMarkers : public BSImagespaceShader {
public:
    BSImagespaceShaderHUDGlassMarkers() : BSImagespaceShader("ISHUDGlassMarkers"), pTexture(nullptr), fXOffset(0.0f), fYOffset(0.0f) {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderHUDGlassMarkers";
        pFXFilename = "ISHUDGlass";

        PixelConstantNamesA.SetAllocSize(PixelConstantNamesA.QSize() + 1);
        PixelConstantNamesA.Add("Color");

        TextureNamesA.Add("Image");

        uiVersion = 0;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "MARKERS";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
    virtual void SetupGeometry(BSRenderPass *);
    BSGraphics::Texture * pTexture;  // 0x240
    float fXOffset;  // 0x248
    float fYOffset;  // 0x24c
    NiColorA kColor;  // 0x250
};

class BSImagespaceShaderHUDGlassClear : public BSImagespaceShader {
public:
    BSImagespaceShaderHUDGlassClear() :
        BSImagespaceShader("ISHUDGlassClear") {
        pTextures.SetSize(1);
        pTechniqueName = "BSImagespaceShaderHUDGlasslear";
        pFXFilename = "ISHUDGlass";
        uiVersion = 0;
        BSImagespaceShader::Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "CLEAR";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
    virtual void SetupGeometry(BSRenderPass *apRenderPass) {}
};

class BSImagespaceShaderHUDGlassCopy : public BSImagespaceShader {
public:
    BSImagespaceShaderHUDGlassCopy() : BSImagespaceShader("ISHUDGlassCopy") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderHUDGlasslear";
        pFXFilename = "ISHUDGlass";

        TextureNamesA.Add("Image");

        PixelConstantNamesA.Add("Color");

        uiVersion = 0;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "COPY";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
    virtual void SetupGeometry(BSRenderPass *);
    virtual void RestoreGeometry(BSRenderPass * apCurrentPass);
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
    NiColorA kColor;  // 0x240
};

#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

class BSRenderPass;
namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderGammaCorrect : public BSImagespaceShader {
public:
    BSImagespaceShaderGammaCorrect() : BSImagespaceShader("ISGamma") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderGammaCorrect";
        pFXFilename = "ISGamma";

        RESERVE_NAMES(PixelConstantNamesA, 0);

        TextureNamesA.Add("Image");
        ucMinTempRegisters = 4;
        uiVersion = 1;
        bIsActive = false;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = 0;
        apMacros->Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderGammaCorrectResize : public BSImagespaceShader {
public:
    BSImagespaceShaderGammaCorrectResize() : BSImagespaceShader("ISGamma") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderGammaCorrectResize";
        pFXFilename = "ISGammaResize";

        RESERVE_NAMES(PixelConstantNamesA, 1);
        PixelConstantNamesA.Add("dynamicResolutionInfos");

        TextureNamesA.Add("Image");
        ucMinTempRegisters = 4;
        uiVersion = 1;
        bUseDynamicResolution = false;
        bIsActive = false;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "RESIZE";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
    virtual void SetupGeometry(BSRenderPass *);
};

class BSImagespaceShaderGammaLinearize : public BSImagespaceShader {
public:
    BSImagespaceShaderGammaLinearize() : BSImagespaceShader("ISGammaLinearize") {
        pTextures.SetSize(2);
        pTechniqueName = "BSImagespaceShaderGammaLinearize";
        pFXFilename = "ISGamma";

        RESERVE_NAMES(PixelConstantNamesA, 0);

        TextureNamesA.Add("Image");
        ucMinTempRegisters = 4;
        uiVersion = 1;
        bIsActive = true;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "LINEARIZE";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};

class BSImagespaceShaderGammaCorrectLUT : public BSImagespaceShader {
public:
    BSImagespaceShaderGammaCorrectLUT() : BSImagespaceShader("ISGammaLUT") {
        pTextures.SetSize(3);
        pTechniqueName = "BSImagespaceShaderGammaCorrectLUT";
        pFXFilename = "ISGamma";

        RESERVE_NAMES(PixelConstantNamesA, 2);
        PixelConstantNamesA.Add("dynamicResolutionInfos");
        PixelConstantNamesA.Add("LUTWeights");

        TextureNamesA.Add("Image");

        ucMinTempRegisters = 4;
        uiVersion = 1;
        bIsActive = true;
        for (unsigned int i = 0; i < pEffectList.GetSize(); ++i)
            pEffectList.GetAt(i)->SetDynamicResolution(true);
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "LUT";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
    virtual void SetupGeometry(BSRenderPass *);
};

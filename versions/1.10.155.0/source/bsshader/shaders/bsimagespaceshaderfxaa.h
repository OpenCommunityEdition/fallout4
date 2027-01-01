#pragma once
#include "bsshader/imagespaceshaderparam.h"
#include "bsshader/shaders/bsimagespaceshader.h"

class BSTriShape;
class ImageSpaceEffectParam;
namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderFXAA : public BSImagespaceShader {
public:
    BSImagespaceShaderFXAA() : BSImagespaceShader("ISFXAA") {
        pTextures.SetSize(4);

        pTechniqueName = "BSImagespaceShaderFXAA";
        pFXFilename = "ISFXAA";
        RESERVE_NAMES(PixelConstantNamesA, 1);
        PixelConstantNamesA.Add("Offsets0");
        PixelConstantNamesA.Add("Offsets1");
        PixelConstantNamesA.Add("Offsets2");
        PixelConstantNamesA.Add("Offsets3");
        Param.ResizeConstantGroup(0, 4);

        TextureNamesA.Add("Src0");
        TextureNamesA.Add("Src1");
        TextureNamesA.Add("Src2");

        bIsActive = true;
        Initialize();
    }
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = 0;
        apMacros->Definition = 0;
        return apMacros;
    }
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
    ImageSpaceShaderParam Param;  // 0x240
};

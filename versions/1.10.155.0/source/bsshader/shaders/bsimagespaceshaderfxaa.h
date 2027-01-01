#pragma once
#include "bsshader/imagespaceshaderparam.h"
#include "bsshader/shaders/bsimagespaceshader.h"

class BSTriShape;
class ImageSpaceEffectParam;
namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderFXAA : public BSImagespaceShader {
public:
    BSImagespaceShaderFXAA();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
    ImageSpaceShaderParam Param;  // 0x240
};

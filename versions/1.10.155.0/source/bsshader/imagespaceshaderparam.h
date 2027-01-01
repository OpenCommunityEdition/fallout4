#pragma once
#include "bsgraphics/bsgraphicstypes.h"
#include "bsshader/imagespaceeffectparam.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

template <class T> class NiPointer;

class ImageSpaceShaderParam : public ImageSpaceEffectParam {
public:
    ImageSpaceShaderParam();
    virtual ~ImageSpaceShaderParam();
    void ClearConstantGroup();
    void ResizeConstantGroup(int aiVSize, int aiPSize);
    void SetVertexConstant(int aiIndex, float afVal0, float afVal1, float afVal2, float afVal3);
    void SetVertexConstant(int aiIndex, float * const apfVal);
    void SetPixelConstant(int aiIndex, float * apSrc, int aiLength);
    void SetPixelConstant(int aiIndex, float afVal0, float afVal1, float afVal2, float afVal3);
    void SetPixelConstant(int aiIndex, float * const apfVal);
    float * GetVertexConstant(int aiIndex) { return &pfVertexConstantGroup[aiIndex * 4]; }
    float * GetPixelConstant(int aiIndex) { return &pfPixelConstantGroup[aiIndex * 4]; }
    void SetDispatchValues(unsigned int auiDispatchX, unsigned int auiDispatchY) {
        uiDispatchX = auiDispatchX;
        uiDispatchY = auiDispatchY;
    }
    void SetBlurClearMode();
protected:
    static const int VCONSTANT_REG_START;
    static const int PCONSTANT_REG_START;
    static const int TEXOFFSET_MAX;
public:
    BSGraphics::TextureFilterMode iFiltermode;  // 0x8
    bool bClear;  // 0xc
    NiColorA fClearColor;  // 0x10
    bool bStencil;  // 0x20
    BSGraphics::DepthStencilStencilMode eDepthStencilStencilMode;  // 0x24
    unsigned int uiStencilTestRef;  // 0x28
    float fDOFBlurRadius;  // 0x2c
    float * pfVertexConstantGroup;  // 0x30
    int iVSize;  // 0x38
    float * pfPixelConstantGroup;  // 0x40
    int iPSize;  // 0x48
    NiTObjectArray<NiPointer<NiTexture> > pInputTextures;  // 0x50
    NiTPrimitiveArray<BSGraphics::TextureFilterMode> pInputFilterModes;  // 0x68
    unsigned int uiDispatchX;  // 0x80
    unsigned int uiDispatchY;  // 0x84
    unsigned int uiSlice;  // 0x88
};

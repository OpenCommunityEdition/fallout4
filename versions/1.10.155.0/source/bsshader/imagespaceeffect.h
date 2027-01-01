#pragma once
#include "bsgraphics/bsgraphicstypes.h"
#include "gamebryo/corelibs/nimain/nitarray.h"

class BSTriShape;
class ImageSpaceEffect;
class ImageSpaceEffectParam;
class ImageSpaceManager;
class ImageSpaceTexture;

class ImageSpaceEffect {
public:
    struct EffectDesc {
        EffectDesc() : StartEffect(0), LastEffect(0), pParentEffect(0), LabelWait(0), pWriteLabel(0) {}
        unsigned int StartEffect;  // 0x0
        unsigned int LastEffect;  // 0x4
        ImageSpaceEffect * pParentEffect;  // 0x8
        unsigned __int64 LabelWait;  // 0x10
        unsigned __int64 * pWriteLabel;  // 0x18
    };
    class EffectInput {
    public:
        int iTexIndex;  // 0x0
        BSGraphics::TextureFilterMode iFilterMode;  // 0x4
    };
    virtual ~ImageSpaceEffect();
    virtual void Render(BSTriShape * apGeometry, ImageSpaceEffectParam * apParam);
    virtual void Dispatch(ImageSpaceEffectParam *, bool, unsigned int, ImageSpaceEffect::EffectDesc *);
    virtual void Setup(ImageSpaceManager * apManager, ImageSpaceEffectParam * apParam) {}
    virtual void Shutdown() {}
    virtual void BorrowTextures(ImageSpaceEffectParam * apParam) {}
    virtual void ReturnTextures() {}
    virtual void UpdateComputeShaderParam(unsigned int) {}
    virtual bool IsActive() const { return bIsActive; }
    virtual bool UpdateParams(ImageSpaceEffectParam * apParam) { return false; }
    virtual bool SetRenderStates(ImageSpaceEffectParam * apParam) { return false; }
    virtual bool RestoreRenderStates(ImageSpaceEffectParam * apParam) { return false; }
#ifdef BETAVERSION
    virtual const char *GetEffectName() { return "ImageSpaceEffect"; }
#endif
    ImageSpaceEffect();
    void AcquireRenderTargets();
    void ReleaseRenderTargets();
    void SetActive(bool abActive) { bIsActive = abActive; }
    bool IsComputeShader() { return bIsComputeShader; }
    bool UseDynamicResolution() { return bUseDynamicResolution; }
    void SetDynamicResolution(bool abUseDynamicResolution) { bUseDynamicResolution = abUseDynamicResolution; }
    void SetDynamicResolutionWholeEffect(bool abUseDynamicResolution) {
        for (unsigned int i = 0; i < pEffectList.GetSize(); ++i)
            pEffectList.GetAt(i)->bUseDynamicResolution = abUseDynamicResolution;
    }
    ImageSpaceTexture * GetTexture(int aiIndex) const { return pTextures.GetAt(aiIndex); }
    void ApplyEffectTextures(int aiEffectIndex);
    void SetEffectCount(int aiCount);
    void SetEffect(int aiEffectIndex, ImageSpaceEffect * apEffect, ImageSpaceEffectParam * apParam, int aiOutput1, int aiOutput2, int aiOutput3, int aiOutput4);
    void SetEffect(int aiEffectIndex, ImageSpaceEffect * apEffect, ImageSpaceEffectParam * apParam, int aiOutput1, int aiOutput2, int aiOutput3);
    void SetEffect(int aiEffectIndex, ImageSpaceEffect * apEffect, ImageSpaceEffectParam * apParam, int aiOutput1, int aiOutput2);
    void SetEffect(int aiEffectIndex, ImageSpaceEffect * apEffect, ImageSpaceEffectParam * apParam, int aiOutput);
    void SetEffectInputs(int aiEffectIndex, int aiInput1, int aiInput2, int aiInput3, int aiInput4, int aiInput5, int aiInput6, BSGraphics::TextureFilterMode aiFilterMode1, BSGraphics::TextureFilterMode aiFilterMode2, BSGraphics::TextureFilterMode aiFilterMode3, BSGraphics::TextureFilterMode aiFilterMode4, BSGraphics::TextureFilterMode aiFilterMode5, BSGraphics::TextureFilterMode aiFilterMode6);
    void SetEffectInputs(int aiEffectIndex, int aiInput1, int aiInput2, int aiInput3, int aiInput4, int aiInput5, BSGraphics::TextureFilterMode aiFilterMode1, BSGraphics::TextureFilterMode aiFilterMode2, BSGraphics::TextureFilterMode aiFilterMode3, BSGraphics::TextureFilterMode aiFilterMode4, BSGraphics::TextureFilterMode aiFilterMode5);
    void SetEffectInputs(int aiEffectIndex, int aiInput1, int aiInput2, int aiInput3, int aiInput4, BSGraphics::TextureFilterMode aiFilterMode1, BSGraphics::TextureFilterMode aiFilterMode2, BSGraphics::TextureFilterMode aiFilterMode3, BSGraphics::TextureFilterMode aiFilterMode4);
    void SetEffectInputs(int aiEffectIndex, int aiInput1, int aiInput2, int aiInput3, BSGraphics::TextureFilterMode aiFilterMode1, BSGraphics::TextureFilterMode aiFilterMode2, BSGraphics::TextureFilterMode aiFilterMode3);
    void SetEffectInputs(int aiEffectIndex, int aiInput1, int aiInput2, BSGraphics::TextureFilterMode aiFilterMode1, BSGraphics::TextureFilterMode aiFilterMode2);
    void SetEffectInputs(int aiEffectIndex, int aiInput1, BSGraphics::TextureFilterMode aiFilterMode1);
    void SetTexture(int aiIndex, ImageSpaceTexture * apTex, BSGraphics::TextureFilterMode aiFilterMode);
    void SetVSTexture(int aiIndex, ImageSpaceTexture * apTex, BSGraphics::TextureFilterMode aiFilterMode);
    void SetNbOutput(int aiNbOutput) { iNbOutput = aiNbOutput; }
    int GetNbOutput() { return iNbOutput; }
protected:
    bool bIsActive;  // 0x8
    bool bParamsChanged;  // 0x9
    NiTPrimitiveArray<ImageSpaceEffect *> pEffectList;  // 0x10
    NiTPrimitiveArray<ImageSpaceEffectParam *> pEffectParamList;  // 0x28
    NiTPrimitiveArray<ImageSpaceTexture *> pTextures;  // 0x40
    NiTPrimitiveArray<ImageSpaceTexture *> pVSTextures;  // 0x58
    NiTPrimitiveArray<ImageSpaceEffect::EffectInput *> pEffectInputs;  // 0x70
    NiTPrimitiveArray<int *> pEffectOutput;  // 0x88
    bool bIsComputeShader;  // 0xa0
    unsigned int iNbOutput;  // 0xa4
    bool bUseDynamicResolution;  // 0xa8
};

class ImageSpaceEffectOption : public ImageSpaceEffect {
    virtual void Render(BSTriShape * apGeometry, ImageSpaceEffectParam * apParam);
protected:
    NiTPrimitiveArray<bool> pEffectOn;  // 0xb0
};

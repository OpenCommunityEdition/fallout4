#pragma once
#include "bsshader/imagespaceeffect.h"

class BSTriShape;
class ImageSpaceEffectParam;
class ImageSpaceManager;

class ImageSpaceEffectScalableAmbientObscuranceCS : public ImageSpaceEffect {
public:
    enum TextureListEnum : unsigned int {
        TEXTURE_DEST,
        TEXTURE_SRC,
        TEXTURE_DEPTH,
        TEXTURE_NORMALS,
        TEXTURE_MOTIONVECTORS,
        TEXTURE_CAMERAZ,
        TEXTURE_CAMERAZ_MIP0,
        TEXTURE_CAMERAZ_MIP1,
        TEXTURE_CAMERAZ_MIP2,
        TEXTURE_CAMERAZ_MIP3,
        TEXTURE_CAMERAZ_MIP4,
        TEXTURE_RAW_AO,
        TEXTURE_RAW_AO_2,
        TEXTURE_TEMP_BLUR,
        TEXTURE_RAW_AO_2X,
        TEXTURE_RAW_AO_2_2X,
        TEXTURE_TEMP_BLUR_2X,
        TEXTURE_DEST_2X,
        TEXTURE_COUNT,
    };
    enum EffectListEnum : unsigned int {
        EFFECT_CAMERA_Z_AND_MIPS,
        EFFECT_MIPS,
        EFFECT_MIPS1,
        EFFECT_MIPS2,
        EFFECT_MIPS3,
        EFFECT_ONLY_MIPS_COUNT,
        EFFECT_RAWAO = 5,
        EFFECT_RAWAO2,
        EFFECT_AO_BLUR_H,
        EFFECT_AO_BLUR_H2,
        EFFECT_AO_BLUR_V,
        EFFECT_COUNT,
    };
    struct ISSAORawAOCS_CB {
        float ProgInfos[4];  // 0x0
        float SSAOInfos[4];  // 0x10
        float ScreenInfos[4];  // 0x20
        float DynamicResolutionInfo[4];  // 0x30
    };
    struct ISSAOCameraZAndMipsCS_CB {
        float ClipInfos[4];  // 0x0
    };
    struct ISAOBlurCS_CB {
        float ScreenInfos[4];  // 0x0
    };
    ImageSpaceEffectScalableAmbientObscuranceCS();
    virtual ~ImageSpaceEffectScalableAmbientObscuranceCS();
    virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
    virtual bool UpdateParams(ImageSpaceEffectParam *);
    void ToggleSAO();
    virtual void UpdateComputeShaderParam(unsigned int aEffect);
    virtual void Render(BSTriShape * apGeometry, ImageSpaceEffectParam * apParam);
#ifdef BETAVERSION
    virtual const char *GetEffectName() { return "ImageSpaceEffectScalableAmbientObscuranceCS"; }
#endif
    void ActivateEditorMode();
    void ActivateDownsample2X();
    void ActivateFullResolution();
    static void Init();
    static void SetUseAsync(bool aUseAsync) { UseAsync = aUseAsync; }
    static bool QUseAsync() { return UseAsync; }
    bool QDepthBufferRendering() const;
    void SetDepthBufferRendering(bool aValue) {
        DepthBufferRendering = aValue;
        if (!aValue && AOEnabled == aValue)
            bIsActive = aValue;
        else
            bIsActive = true;
    }
    bool QAOEnabled() const { return AOEnabled; }
    void SetAOEnabled(bool aValue) {
        AOEnabled = aValue;
        if (!DepthBufferRendering && !aValue)
            bIsActive = aValue;
        else
            bIsActive = true;
    }
    static bool IsDownscaled;
    static bool IsEnableMovementBased;
    static bool RawAOCS;
#ifdef BETAVERSION
    static bool ForcePixelShaderForRawAOPass;
#endif
private:
    static bool UseAsync;
public:
    ImageSpaceEffectScalableAmbientObscuranceCS::ISSAORawAOCS_CB RawAOData;  // 0xb0
    ImageSpaceEffectScalableAmbientObscuranceCS::ISSAOCameraZAndMipsCS_CB CameraZAndMipsData;  // 0xf0
    ImageSpaceEffectScalableAmbientObscuranceCS::ISAOBlurCS_CB BlurData;  // 0x100
    int m_CurrentFrame;  // 0x110
    bool EditorMode;  // 0x114
    float previousDynamicWidthRatio;  // 0x118
    float previousDynamicHeightRatio;  // 0x11c
private:
    bool DepthBufferRendering;  // 0x120
    bool AOEnabled;  // 0x121
};

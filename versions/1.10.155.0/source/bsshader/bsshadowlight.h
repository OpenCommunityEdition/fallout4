#pragma once
#include <directxmath.h>
#include "bscore/bstarray.h"
#include "bsshader/bslight.h"
#include "gamebryo/corelibs/nimain/nifrustumplanes.h"
#include "gamebryo/corelibs/nimain/nirect.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSCullingGroup;
class BSCullingProcess;
class BSShaderAccumulator;
class BSTArrayHeapAllocator;
class NiAVObject;
class NiCamera;

class BSShadowLight : public BSLight {
public:
    struct ShadowMapData {
        ShadowMapData();
        DirectX::XMFLOAT4X4A kProjection;  // 0x0
        NiPointer<NiCamera> spCamera;  // 0x40
        NiPointer<BSShaderAccumulator> spAccumulator;  // 0x48
        int iShadowMap;  // 0x50
        int iShadowMapIndex;  // 0x54
        NiFrustumPlanes kClipPlanes;  // 0x58
        float fUnitsPerTexel;  // 0xc8
        int iUnitsPerTexel;  // 0xcc
        NiRect<unsigned int> kShadowMapRect;  // 0xd0
        BSCullingProcess * pCullingProcess;  // 0xe0
        bool bVisible;  // 0xe8
        bool bClearRenderTarget;  // 0xe9
        bool bResolveRenderTarget;  // 0xea
    };
    virtual bool GetIsFrustumLight() const { return false; }
    virtual bool GetIsDirectionalLight() const { return false; }
    virtual bool GetIsParabolicLight() const { return false; }
    virtual bool GetIsDualParabolicLight() const { return false; }
    virtual void Accumulate(BSCullingGroup *) = 0;
    virtual void Render(unsigned int) = 0;
    virtual void SetShadowMapCount(unsigned int auiMapCount);
    virtual unsigned int GetPassExtraParam(unsigned int) const { return 0; }
    virtual bool GetNeedsClipPlanes() const { return false; }
protected:
    virtual bool UpdateCamerasI(const NiCamera *) = 0;
public:
    BSShadowLight();
    virtual ~BSShadowLight();
protected:
    void ClearShadowMapData(unsigned int auiClearIndex);
public:
    virtual bool GetIsShadowLight() const { return true; }
    bool UpdateCameras(const NiCamera * apViewCamera) { return UpdateCamerasI(apViewCamera); }
    void AccumulateShadowMap(BSShadowLight::ShadowMapData & aData, BSCullingGroup * apFullCuller);
    void RenderShadowMap(BSShadowLight::ShadowMapData & aData);
    unsigned int QMapCount() const { return uiShadowMapCount; }
    int QShadowMap(unsigned int auiMapIndex) const { return lShadowMapData[auiMapIndex].iShadowMap; }
    int QShadowMapIndex(unsigned int auiMapIndex) const { return lShadowMapData[auiMapIndex].iShadowMapIndex; }
    virtual void GetProjection(unsigned int auiMapIndex, DirectX::XMFLOAT4X4A & aProjection) const;
    void QClipPlanes(unsigned int auiMapIndex, NiFrustumPlanes & akPlanes) const;
    const float * QClipPlanesForD3D(unsigned int auiMapIndex) const {
        return reinterpret_cast<const float *>(&lShadowMapData[auiMapIndex].kClipPlanes);
    }
    NiCamera * QCamera(unsigned int auiMapIndex) { return lShadowMapData[auiMapIndex].spCamera; }
    BSShaderAccumulator * QAccumulator(unsigned int auiMapIndex) { return lShadowMapData[auiMapIndex].spAccumulator; }
    BSCullingProcess * QCullingProcess(unsigned int auiMapIndex) const { return lShadowMapData[auiMapIndex].pCullingProcess; }
    void QShadowMapRange(unsigned int auiMapIndex, unsigned int & akX, unsigned int & akY) const {
        akX = lShadowMapData[auiMapIndex].kShadowMapRect.m_right - lShadowMapData[auiMapIndex].kShadowMapRect.m_left;
        akY = lShadowMapData[auiMapIndex].kShadowMapRect.m_top - lShadowMapData[auiMapIndex].kShadowMapRect.m_bottom;
    }
    void QShadowMapRect(unsigned int auiMapIndex, NiRect<unsigned int> & arRect) { arRect = lShadowMapData[auiMapIndex].kShadowMapRect; }
    void SetMaskIndex(unsigned int auiMaskIndex) { uiMaskIndex = auiMaskIndex; }
    unsigned int QMaskIndex();
    void SetShadowBias(float afBias) { fShadowBias = afBias; }
    float QShadowBias() const { return fShadowBias; }
    void SetVolumetric(bool vol) { bVolumetricLight = vol; }
    bool GetIsLightVolumetric() const { return bVolumetricLight; }
    void SetVolumetricIntensity(float afVal) { fVolumetricLightIntensity = afVal; }
    float GetVolumetricIntensity() const { return fVolumetricLightIntensity; }
    void SetGodrayEmitter(bool abIsEmitter);
    bool QIsGodrayEmitter() const;
    void SetGodrayIntensity(float afIntensity);
    float QGodrayIntensity() const;
    void SetGodrayNearClipDistance(float afNearClipDistance);
    float QGodrayNearClipDistance() const;
    void SetGodrayGridResolution(unsigned int auiGridResolution);
    unsigned int QGodrayGridResolution() const;
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> & QSceneAccumArray() { return kSceneAccumA; }
    NiRect<unsigned int> & QProjectedBoundingBox();
    void SetProjectedBoundingBox(unsigned int, unsigned int, unsigned int, unsigned int);
    static unsigned int uiPrimaryResolution;
    static float fFadeDistance;
    static float fFadeDistanceSquared;
    static float fDirShadowDistance;
    static float fDepthBiasScale;
    static float fSecondSplitBiasScale;
    static float fSunShadowBlend;
protected:
    unsigned int uiShadowMapCount;  // 0x190
    BSTArray<BSShadowLight::ShadowMapData, BSTArrayHeapAllocator> lShadowMapData;  // 0x198
    unsigned int uiMaskIndex;  // 0x1b0
    unsigned int uiAccumulationIndex;  // 0x1b4
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> kSceneAccumA;  // 0x1b8
    float fShadowBias;  // 0x1d0
    bool bVolumetricLight;  // 0x1d4
    float fVolumetricLightIntensity;  // 0x1d8
    bool bIsGodrayEmitter;  // 0x1dc
    float fGodrayIntensity;  // 0x1e0
    float fGodrayNearClipDistance;  // 0x1e4
    unsigned int uiGodrayGridResolution;  // 0x1e8
    NiRect<unsigned int> kProjectedBoundingBox;  // 0x1ec
};

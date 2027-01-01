#pragma once
#include "bsshader/bsshadowlight.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSCullingGroup;
class BSGeometryListCullingProcess;
class NiCamera;
class NiFrustumPlanes;

class BSShadowDirectionalLight : public BSShadowLight {
public:
    virtual void ResetShadowMapScale();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 blocksize);
    static void operator delete(void *, void *);
    static void operator delete(void * ptr);
    BSShadowDirectionalLight(unsigned int aiSplitCount);
    virtual ~BSShadowDirectionalLight();
    virtual void Accumulate(BSCullingGroup *);
    virtual void Render(unsigned int auiIndexFlags);
    virtual unsigned int GetPassExtraParam(unsigned int auiAccumFlag) const;
    virtual bool GetIsDirectionalLight() const { return true; }
    virtual bool GetNeedsClipPlanes() const { return true; }
    float QSplit(unsigned int auisplit) { return fsplits[auisplit]; }
    void AccumulateFromLists(BSCullingGroup & aFullCuller);
protected:
    virtual bool UpdateCamerasI(const NiCamera * apViewCamera);
    void ComputeCullingPlanesFromHull(NiFrustumPlanes & aPlanes, const NiPoint3A * apFrustumCorners, const unsigned int * pHullSegmentIndices, unsigned int auiHullIndexCount, const NiPoint3A & arProjectionDir, const NiPoint3A & arCameraPosition, unsigned int auiMaxDepthIndex);
public:
    static const float fSplitBlend;
protected:
#ifdef BETAVERSION
public:
    bool bCurrentFrameCompute;
protected:
#endif
    NiPoint3A kSunVector;  // 0x200
    NiPoint3A kLastSunVector;  // 0x210
    float fSunUpdate;  // 0x220
    NiPoint3A kLastViewVector;  // 0x230
    NiPoint3A kLastViewPos;  // 0x240
    float fsplits[4];  // 0x250
    NiPoint3 splitbounds[4][2];  // 0x260
    NiPointer<NiCamera> spFullFrustumCamera;  // 0x2c0
    BSGeometryListCullingProcess * pFullFrustumCullProc;  // 0x2c8
    bool bClipSpacePlanesReady;  // 0x2d0
};

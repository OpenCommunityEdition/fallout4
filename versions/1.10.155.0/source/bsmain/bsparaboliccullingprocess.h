#pragma once
#include "bsmain/bscullingprocess.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/niplane.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSGeometry;
class BSMultiBound;
class BSOcclusionPlane;
class NiAVObject;
class NiAccumulator;
class NiCamera;
class NiRTTI;
class NiVisibleArray;

class BSParabolicCullingProcess : public BSCullingProcess {
public:
    virtual const NiRTTI * GetRTTI() const;
    BSParabolicCullingProcess(NiVisibleArray * apVisibleSet);
    virtual ~BSParabolicCullingProcess();
    virtual void Process(const NiCamera * apCamera, NiAVObject * apScene, NiVisibleArray * apVisibleSet);
    virtual void Process(NiAVObject * apObject);
    void SetCamera(NiCamera * apCamera, float afRadius, bool abOwnCamera);
    void SetBackAccumulator(NiAccumulator * apBackAccumulator);
    virtual void AppendVirtual(BSGeometry & kVisible);
    void DoParabolicCulling(NiAVObject * apObject);
    virtual bool TestBaseVisibility(BSMultiBound & aBound);
    virtual bool TestBaseVisibility(BSOcclusionPlane & aBound);
    virtual bool TestBaseVisibility(const NiBound & aBound) const;
protected:
    unsigned int TestParabolicCulling(const NiBound & arBound);
public:
    static const NiRTTI ms_RTTI;
protected:
    float fCameraRadius;  // 0x1a0
    NiPointer<NiAccumulator> spBackAccumulator;  // 0x1a8
    NiPlane kCameraPlane;  // 0x1b0
    NiBound kCameraBound;  // 0x1c0
    unsigned int uiAppendState;  // 0x1d0
    NiPointer<NiCamera> spOwnedCamera;  // 0x1d8
};

#pragma once
#include "gamebryo/corelibs/nianimation/niinterpcontroller.h"
#include "gamebryo/corelibs/nianimation/niblendtransforminterpolator.h"
#include "gamebryo/corelibs/nimain/niavobject.h"

class BSFixedString;
class NiAVObject;
class NiBlendInterpolator;
class NiBlendTransformInterpolator;
class NiCloningProcess;
class NiInterpolator;
class NiMultiTargetTransformController;
class NiObject;
class NiRTTI;
class NiStream;
class NiUpdateData;

class NiMultiTargetTransformController : public NiInterpController {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiMultiTargetTransformController *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
    NiMultiTargetTransformController(unsigned short usCount) :
        m_pkBlendInterps(0),
        m_ppkTargets(0),
        m_usNumInterps(0) {
        AllocateStorage(usCount);
    }
    NiMultiTargetTransformController() : m_pkBlendInterps(0), m_ppkTargets(0), m_usNumInterps(0) {}
    virtual ~NiMultiTargetTransformController();
    virtual void Update(NiUpdateData &UpdateData);
    unsigned short GetArrayCount() { return m_usNumInterps; }
    NiBlendTransformInterpolator *GetBlendInterpolator(unsigned short usIndex);
    NiAVObject *GetInterpolatorTarget(unsigned short usIndex) { return m_ppkTargets[usIndex]; }
    void SetInterpolatorTarget(unsigned short usIndex, NiAVObject *pkTarget);
    unsigned short GetInterpolatorTargetIndex(const NiAVObject *pkObj) const;
    unsigned short AddInterpolatorTarget(NiAVObject *pkTarget);
    virtual unsigned short GetInterpolatorCount() const;
    virtual const char *GetInterpolatorID(unsigned short usIndex);
    virtual unsigned short GetInterpolatorIndex(const char *pcID) const;
    virtual unsigned short GetInterpolatorIndexFx(const BSFixedString &arName) const;
    virtual NiInterpolator *GetInterpolator(unsigned short usIndex) const;
    virtual void SetInterpolator(NiInterpolator *pkInterpolator, unsigned short usIndex);
    virtual void ResetTimeExtrema();
    void ClearInterpolators();
    bool GetForceScale() { return m_uFlags.GetBit(FORCE_SCALE_MASK); }
    void SetForceScale(bool);
    virtual NiInterpolator *CreatePoseInterpolator(unsigned short usIndex);
    virtual void SynchronizePoseInterpolator(NiInterpolator *pkMultiTransform, unsigned short usIndex);
    virtual NiBlendInterpolator *CreateBlendInterpolator(unsigned short usIndex, bool bManagerControlled, bool bAccumulateAnimations, float fWeightThreshold, unsigned char ucArraySize) const;
    virtual void GuaranteeTimeRange(float fStartTime, float fEndTime);
    virtual bool TargetIsRequiredType() const;
    virtual void ProcessClone(NiCloningProcess &kCloning);
    void ReAllocateStorage(unsigned short usCount);
protected:
    virtual bool InterpolatorIsCorrectType(NiInterpolator *pkInterpolator, unsigned short usIndex) const;
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
protected:
#endif
    void AllocateStorage(unsigned short usCount);
public:
    static const NiRTTI ms_RTTI;
protected:
    NiBlendTransformInterpolator *m_pkBlendInterps;
    NiAVObject **m_ppkTargets;
    unsigned short m_usNumInterps;

protected:
    enum {
        FORCE_SCALE_MASK = 0x40,
    };
};

#include "gamebryo/corelibs/nianimation/nimultitargettransformcontroller.inl"

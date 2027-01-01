#pragma once
#include "gamebryo/corelibs/niparticle/nipsysmodifierctlr.h"

class NiBlendInterpolator;
class NiCloningProcess;
class NiInterpolator;
class NiObject;
class NiPSysModifierFloatCtlr;
class NiRTTI;
class NiStream;
class NiUpdateData;

class NiPSysModifierFloatCtlr : public NiPSysModifierCtlr {
protected:
    virtual void GetTargetFloatValue(float &) = 0;
    virtual void SetTargetFloatValue(float) = 0;
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    void CopyMembers(NiPSysModifierFloatCtlr *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    virtual void Update(NiUpdateData &UpdateData);
    virtual NiInterpolator *CreatePoseInterpolator(unsigned short usIndex);
    virtual void SynchronizePoseInterpolator(NiInterpolator *pkInterp, unsigned short usIndex);
    virtual NiBlendInterpolator *CreateBlendInterpolator(unsigned short, bool, bool, float, unsigned char) const;
protected:
    NiPSysModifierFloatCtlr();
    NiPSysModifierFloatCtlr(const char *pcModifierName);
    virtual bool InterpolatorIsCorrectType(NiInterpolator *pkInterpolator, unsigned short usIndex) const;
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
protected:
#endif
public:
    static const NiRTTI ms_RTTI;
};

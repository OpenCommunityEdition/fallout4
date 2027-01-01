#pragma once
#include "gamebryo/corelibs/nianimation/nisingleinterpcontroller.h"

class NiBlendInterpolator;
class NiBoolInterpController;
class NiCloningProcess;
class NiInterpolator;
class NiObject;
class NiRTTI;
class NiStream;

class NiBoolInterpController : public NiSingleInterpController {
protected:
    virtual void GetTargetBoolValue(bool &) = 0;
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    void CopyMembers(NiBoolInterpController *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    virtual NiInterpolator *CreatePoseInterpolator(unsigned short usIndex);
    virtual void SynchronizePoseInterpolator(NiInterpolator *pkInterp, unsigned short usIndex);
    virtual NiBlendInterpolator *CreateBlendInterpolator(unsigned short usIndex, bool bManagerControlled, bool bAccumulateAnimations, float fWeightThreshold, unsigned char ucArraySize) const;
protected:
    NiBoolInterpController();
    virtual bool InterpolatorIsCorrectType(NiInterpolator *pkInterpolator, unsigned short usIndex) const;
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
protected:
#endif
public:
    static const NiRTTI ms_RTTI;
};

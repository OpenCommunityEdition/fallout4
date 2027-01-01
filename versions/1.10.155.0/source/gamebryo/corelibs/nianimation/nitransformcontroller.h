#pragma once
#include "gamebryo/corelibs/nianimation/nisingleinterpcontroller.h"

class NiBlendInterpolator;
class NiCloningProcess;
class NiInterpolator;
class NiObject;
class NiObjectNET;
class NiRTTI;
class NiStream;
class NiTransformController;
class NiUpdateData;

class NiTransformController : public NiSingleInterpController {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiTransformController *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
    NiTransformController();
    virtual void Update(NiUpdateData &UpdateData);
    virtual bool IsTransformController() const;
    virtual NiInterpolator *CreatePoseInterpolator(unsigned short usIndex);
    virtual void SynchronizePoseInterpolator(NiInterpolator *pkInterp, unsigned short usIndex);
    virtual NiBlendInterpolator *CreateBlendInterpolator(unsigned short usIndex, bool bManagerControlled, bool bAccumulateAnimations, float fWeightThreshold, unsigned char ucArraySize) const;
protected:
    virtual bool InterpTargetIsCorrectType(NiObjectNET *pkTarget) const;
    virtual bool InterpolatorIsCorrectType(NiInterpolator *pkInterpolator, unsigned short usIndex) const;
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
protected:
#endif
public:
    static const NiRTTI ms_RTTI;
};

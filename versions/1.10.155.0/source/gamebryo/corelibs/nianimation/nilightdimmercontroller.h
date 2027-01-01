#pragma once
#include "gamebryo/corelibs/nianimation/nifloatinterpcontroller.h"

class NiCloningProcess;
class NiLightDimmerController;
class NiObject;
class NiObjectNET;
class NiRTTI;
class NiStream;
class NiUpdateData;

class NiLightDimmerController : public NiFloatInterpController {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiLightDimmerController *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
    NiLightDimmerController();
    virtual ~NiLightDimmerController();
    virtual void Update(NiUpdateData &UpdateData);
protected:
    virtual bool InterpTargetIsCorrectType(NiObjectNET *pkTarget) const;
    virtual void GetTargetFloatValue(float &fValue);
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
protected:
#endif
public:
    static const NiRTTI ms_RTTI;
};

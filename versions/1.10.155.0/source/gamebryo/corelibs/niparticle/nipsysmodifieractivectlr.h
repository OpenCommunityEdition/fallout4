#pragma once
#include "gamebryo/corelibs/niparticle/nipsysmodifierboolctlr.h"

class NiCloningProcess;
class NiObject;
class NiObjectNET;
class NiPSysModifierActiveCtlr;
class NiRTTI;
class NiStream;

class NiPSysModifierActiveCtlr : public NiPSysModifierBoolCtlr {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiPSysModifierActiveCtlr *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
protected:
    NiPSysModifierActiveCtlr();
public:
    NiPSysModifierActiveCtlr(const char *pcModifierName);
protected:
    virtual bool InterpTargetIsCorrectType(NiObjectNET *pkTarget) const;
    virtual void GetTargetBoolValue(bool &bValue);
    virtual void SetTargetBoolValue(bool bValue);
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
protected:
#endif
public:
    static const NiRTTI ms_RTTI;
};

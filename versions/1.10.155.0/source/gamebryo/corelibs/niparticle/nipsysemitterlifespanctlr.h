#pragma once
#include "gamebryo/corelibs/niparticle/nipsysmodifierfloatctlr.h"

class NiCloningProcess;
class NiObject;
class NiObjectNET;
class NiPSysEmitterLifeSpanCtlr;
class NiRTTI;
class NiStream;

class NiPSysEmitterLifeSpanCtlr : public NiPSysModifierFloatCtlr {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiPSysEmitterLifeSpanCtlr *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
protected:
    NiPSysEmitterLifeSpanCtlr();
public:
    NiPSysEmitterLifeSpanCtlr(const char *pcModifierName);
protected:
    virtual bool InterpTargetIsCorrectType(NiObjectNET *pkTarget) const;
    virtual void GetTargetFloatValue(float &fValue);
    virtual void SetTargetFloatValue(float fValue);
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
protected:
#endif
public:
    static const NiRTTI ms_RTTI;
};

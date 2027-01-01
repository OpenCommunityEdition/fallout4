#pragma once
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

class NiCloningProcess;
class NiObject;
class NiObjectNET;
class NiPSysUpdateCtlr;
class NiRTTI;
class NiStream;
class NiUpdateData;

class NiPSysUpdateCtlr : public NiTimeController {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiPSysUpdateCtlr *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
    NiPSysUpdateCtlr();
    virtual void Update(NiUpdateData &UpdateData);
    virtual void SetTarget(NiObjectNET *pkTarget);
protected:
    virtual bool TargetIsRequiredType() const;
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
protected:
#endif
public:
    static const NiRTTI ms_RTTI;
};

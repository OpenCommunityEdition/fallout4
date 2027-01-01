#pragma once
#include "gamebryo/corelibs/nianimation/niboolinterpcontroller.h"

class NiCloningProcess;
class NiObject;
class NiObjectNET;
class NiRTTI;
class NiStream;
class NiUpdateData;
class NiVisController;

class NiVisController : public NiBoolInterpController {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiVisController *pDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
    NiVisController();
    virtual void Update(NiUpdateData &UpdateData);
protected:
    virtual bool InterpTargetIsCorrectType(NiObjectNET *pkTarget) const;
    virtual void GetTargetBoolValue(bool &bValue);
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
protected:
#endif
public:
    static const NiRTTI ms_RTTI;
};

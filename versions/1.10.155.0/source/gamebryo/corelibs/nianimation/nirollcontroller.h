#pragma once
#include "gamebryo/corelibs/nianimation/nifloatcontroller.h"
#include "gamebryo/corelibs/nimain/niavobject.h"

class NiCloningProcess;
class NiFloatData;
class NiObject;
class NiRTTI;
class NiRollController;
class NiStream;
class NiUpdateData;

class NiRollController : public NiFloatController {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiRollController *pDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &stream);
    virtual void LinkObject(NiStream &stream);
    virtual bool RegisterStreamables(NiStream &stream);
    virtual void SaveBinary(NiStream &stream);
    virtual bool IsEqual(NiObject *pObject);
    static NiObject *CreateObject();
    virtual void Update(NiUpdateData &UpdateData);
    virtual bool IsTransformController() const { return true; }
protected:
    NiRollController(NiFloatData *pData);
    virtual bool TargetIsRequiredType() const;
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
protected:
#endif
public:
    static const NiRTTI ms_RTTI;
};

#include "gamebryo/corelibs/nianimation/nirollcontroller.inl"

#pragma once
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class NiUpdateData;
template <class T> class NiTPrimitiveArray;

class bhkBlendController : public NiTimeController {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    void CopyMembers(bhkBlendController *pDest, NiCloningProcess &arCloneData);
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
    static NiObject *CreateObject();
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    virtual void PostLinkObject(NiStream &arStream);
    virtual void Update(NiUpdateData &UpdateData);
    virtual bool TargetIsRequiredType() const;
protected:
    bhkBlendController();
public:
    static const NiRTTI ms_RTTI;
};

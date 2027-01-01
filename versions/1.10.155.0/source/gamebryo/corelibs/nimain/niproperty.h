#pragma once
#include "gamebryo/corelibs/nimain/niobjectnet.h"

class NiCloningProcess;
class NiObject;
class NiProperty;
class NiRTTI;
class NiStream;
class NiUpdateData;

class NiProperty : public NiObjectNET {
public:
    virtual int Type() const = 0;
    virtual void Update(NiUpdateData &UpdateData);
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    void CopyMembers(NiProperty *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    NiProperty() {}
    static const NiRTTI ms_RTTI;
};

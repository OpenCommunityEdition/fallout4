#pragma once
#include "gamebryo/corelibs/nimain/nilight.h"

class NiAmbientLight;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;

class NiAmbientLight : public NiLight {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiAmbientLight *pDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &stream);
    virtual void LinkObject(NiStream &stream);
    virtual bool RegisterStreamables(NiStream &stream);
    virtual void SaveBinary(NiStream &stream);
    virtual bool IsEqual(NiObject *pObject);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    static NiObject *CreateObject();
    NiAmbientLight();
    static const NiRTTI ms_RTTI;
};

#pragma once
#include "gamebryo/corelibs/nimain/niextradata.h"

class NiCloningProcess;
class NiIntegerExtraData;
class NiObject;
class NiRTTI;
class NiStream;

class NiIntegerExtraData : public NiExtraData {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiIntegerExtraData *pDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pObject);
    static NiObject *CreateObject();
protected:
    NiIntegerExtraData();
public:
    NiIntegerExtraData(const int iValue);
    virtual ~NiIntegerExtraData();
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    void SetValue(const int iValue);
    int GetValue() const { return m_iValue; }
    static const NiRTTI ms_RTTI;
protected:
    int m_iValue;
};

#include "gamebryo/corelibs/nimain/niintegerextradata.inl"

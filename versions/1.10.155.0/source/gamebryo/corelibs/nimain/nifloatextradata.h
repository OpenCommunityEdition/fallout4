#pragma once
#include "gamebryo/corelibs/nimain/niextradata.h"

class NiCloningProcess;
class NiFloatExtraData;
class NiObject;
class NiRTTI;
class NiStream;

class NiFloatExtraData : public NiExtraData {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiFloatExtraData *pDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pObject);
    static NiObject *CreateObject();
protected:
    NiFloatExtraData();
public:
    NiFloatExtraData(const float);
    virtual ~NiFloatExtraData();
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    void SetValue(const float fValue);
    float GetValue() const { return m_fValue; }
    static const NiRTTI ms_RTTI;
protected:
    float m_fValue;
};

#include "gamebryo/corelibs/nimain/nifloatextradata.inl"

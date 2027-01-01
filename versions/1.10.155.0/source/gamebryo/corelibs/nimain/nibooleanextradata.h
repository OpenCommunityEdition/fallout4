#pragma once
#include "gamebryo/corelibs/nimain/niextradata.h"

class NiBooleanExtraData;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;

class NiBooleanExtraData : public NiExtraData {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiBooleanExtraData *pDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pObject);
    static NiObject *CreateObject();
protected:
    NiBooleanExtraData();
public:
    NiBooleanExtraData(const bool);
    virtual ~NiBooleanExtraData();
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    void SetValue(const bool);
    bool GetValue() const;
    static const NiRTTI ms_RTTI;
protected:
    bool m_bValue;
};

#include "gamebryo/corelibs/nimain/nibooleanextradata.inl"

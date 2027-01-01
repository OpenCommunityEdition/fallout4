#pragma once
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"
#include "gamebryo/corelibs/nimain/niextradata.h"

class NiCloningProcess;
class NiFloatsExtraData;
class NiObject;
class NiRTTI;
class NiStream;

class NiFloatsExtraData : public NiExtraData {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiFloatsExtraData *pDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pObject);
    static NiObject *CreateObject();
protected:
    NiFloatsExtraData();
public:
    NiFloatsExtraData(const unsigned int uiSize, const float *pfValue);
    virtual ~NiFloatsExtraData();
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    void SetArray(const unsigned int uiSize, const float *pfValue);
    void GetArray(unsigned int &, float *&) const;
    bool SetValue(const unsigned int uiIndex, float fValue);
    float GetValue(const unsigned int uiIndex) const;
    static const NiRTTI ms_RTTI;
protected:
    unsigned int m_uiSize;
    float *m_pfValue;
};

#include "gamebryo/corelibs/nimain/nifloatsextradata.inl"

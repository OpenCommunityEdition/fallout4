#pragma once
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"
#include "gamebryo/corelibs/nimain/niextradata.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class NiStringsExtraData;

class NiStringsExtraData : public NiExtraData {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiStringsExtraData *pDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pObject);
    static NiObject *CreateObject();
protected:
    NiStringsExtraData();
public:
    NiStringsExtraData(const unsigned int uiSize, const char *const *ppcValue);
    virtual ~NiStringsExtraData();
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    void SetArray(const unsigned int uiSize, const char *const *ppcValue);
    void GetArray(unsigned int &uiSize, char **&ppcValue) const {
        uiSize = m_uiSize;
        ppcValue = m_ppcValue;
    }
    unsigned int QArraySize() const { return m_uiSize; }
    bool SetValue(const unsigned int uiIndex, char *pcValue);
    char *GetValue(const unsigned int uiIndex) const;
    static const NiRTTI ms_RTTI;
protected:
    unsigned int m_uiSize;
    char **m_ppcValue;
};

#include "gamebryo/corelibs/nimain/nistringsextradata.inl"

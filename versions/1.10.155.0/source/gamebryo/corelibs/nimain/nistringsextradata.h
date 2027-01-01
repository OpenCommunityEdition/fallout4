#pragma once
#include "gamebryo/corelibs/nimain/niextradata.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class NiStringsExtraData;

class NiStringsExtraData : public NiExtraData {
public:
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(NiStringsExtraData * pDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pObject);
    static NiObject * CreateObject();
protected:
    NiStringsExtraData();
public:
    NiStringsExtraData(const unsigned int uiSize, const char * const * ppcValue);
    virtual ~NiStringsExtraData();
    void SetArray(const unsigned int uiSize, const char * const * ppcValue);
    void GetArray(unsigned int & uiSize, char **& ppcValue) const;
    unsigned int QArraySize() const;
    bool SetValue(const unsigned int uiIndex, char * pcValue);
    char * GetValue(const unsigned int uiIndex) const;
    static const NiRTTI ms_RTTI;
protected:
    unsigned int m_uiSize;  // 0x18
    char ** m_ppcValue;  // 0x20
};

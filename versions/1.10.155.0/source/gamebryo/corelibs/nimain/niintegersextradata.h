#pragma once
#include "gamebryo/corelibs/nimain/niextradata.h"

class NiCloningProcess;
class NiIntegersExtraData;
class NiObject;
class NiRTTI;
class NiStream;

class NiIntegersExtraData : public NiExtraData {
public:
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(NiIntegersExtraData * pDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pObject);
    static NiObject * CreateObject();
protected:
    NiIntegersExtraData();
public:
    NiIntegersExtraData(const unsigned int uiSize, const int * piValue);
    virtual ~NiIntegersExtraData();
    void SetArray(const unsigned int uiSize, const int * piValue);
    void GetArray(unsigned int & uiSize, int *& piValue) const;
    bool SetValue(const unsigned int uiIndex, int iValue);
    int GetValue(const unsigned int uiIndex) const;
    static const NiRTTI ms_RTTI;
protected:
    unsigned int m_uiSize;  // 0x18
    int * m_piValue;  // 0x20
};

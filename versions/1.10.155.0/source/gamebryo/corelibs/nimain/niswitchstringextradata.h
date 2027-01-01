#pragma once
#include "gamebryo/corelibs/nimain/niextradata.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class NiSwitchStringExtraData;

class NiSwitchStringExtraData : public NiExtraData {
public:
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(NiSwitchStringExtraData * pDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pObject);
    static NiObject * CreateObject();
protected:
    NiSwitchStringExtraData();
public:
    NiSwitchStringExtraData(const unsigned int uiSize, const char ** ppcValue, const int iIndex);
    virtual ~NiSwitchStringExtraData();
    void SetValue(const unsigned int auiSize, const char ** appcValue, const int aiIndex);
    void GetValue(unsigned int &, char **&, int &) const;
    void SetActiveIndex(const int);
    const int GetActiveIndex() const;
    static const NiRTTI ms_RTTI;
protected:
    unsigned int m_uiSize;  // 0x18
    char ** m_ppcValue;  // 0x20
    int m_iIndex;  // 0x28
};

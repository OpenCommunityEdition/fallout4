#pragma once
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niextradata.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class NiStringExtraData;

class NiStringExtraData : public NiExtraData {
public:
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(NiStringExtraData * pDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & stream);
    virtual void LinkObject(NiStream & stream);
    virtual bool RegisterStreamables(NiStream & stream);
    virtual void SaveBinary(NiStream & stream);
    virtual bool IsEqual(NiObject * pObject);
    static NiObject * CreateObject();
protected:
    NiStringExtraData();
public:
    NiStringExtraData(const BSFixedString & kString);
    virtual ~NiStringExtraData();
    void SetValue(const BSFixedString & kString);
    const BSFixedString & GetValue() const;
    static const NiRTTI ms_RTTI;
protected:
    BSFixedString m_kString;  // 0x18
};

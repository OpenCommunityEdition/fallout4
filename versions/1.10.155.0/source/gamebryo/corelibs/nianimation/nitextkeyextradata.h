#pragma once
#include "gamebryo/corelibs/nimain/niextradata.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class NiTextKey;
class NiTextKeyExtraData;

class NiTextKeyExtraData : public NiExtraData {
public:
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(NiTextKeyExtraData * pDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & stream);
    virtual void LinkObject(NiStream & stream);
    virtual bool RegisterStreamables(NiStream & stream);
    virtual void SaveBinary(NiStream & stream);
    virtual bool IsEqual(NiObject * pObject);
    static NiObject * CreateObject();
    NiTextKeyExtraData(NiTextKey *, unsigned int);
    NiTextKeyExtraData();
    virtual ~NiTextKeyExtraData();
    void SetKeys(NiTextKey * pKeys, unsigned int uiNumKeys);
    NiTextKey * GetKeys(unsigned int & uiNumKeys) const;
    virtual bool KeepForExporterOnly() const;
    static const NiRTTI ms_RTTI;
protected:
    unsigned int m_uiNumKeys;  // 0x18
    NiTextKey * m_pKeys;  // 0x20
};

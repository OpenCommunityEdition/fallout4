#pragma once
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nimain/niobject.h"

class NiBoolKey;
class NiFloatKey;
class NiRTTI;
class NiStream;

class NiPSysEmitterCtlrData : public NiObject {
public:
    virtual const NiRTTI * GetRTTI() const;
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
    virtual ~NiPSysEmitterCtlrData();
    unsigned int GetNumBirthRateKeys() const;
    NiFloatKey * GetBirthRateKeys(unsigned int & uiNumKeys, NiAnimationKey::KeyType & eType, unsigned char & ucSize) const;
    void ReplaceBirthRateKeys(NiFloatKey * pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    unsigned int GetNumEmitterActiveKeys() const;
    NiBoolKey * GetEmitterActiveKeys(unsigned int & uiNumKeys, NiAnimationKey::KeyType & eType, unsigned char & ucSize);
    void ReplaceEmitterActiveKeys(NiBoolKey * pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void SetBirthRateKeys(NiFloatKey * pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void SetEmitterActiveKeys(NiBoolKey * pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void GuaranteeKeysAtStartAndEnd(float fStartTime, float fEndTime);
protected:
    NiPSysEmitterCtlrData();
public:
    static const NiRTTI ms_RTTI;
protected:
    unsigned int m_uiNumBirthRateKeys;  // 0x10
    NiFloatKey * m_pkBirthRateKeys;  // 0x18
    NiAnimationKey::KeyType m_eBirthRateKeyType;  // 0x20
    unsigned char m_ucBirthRateSize;  // 0x24
    unsigned int m_uiNumEmitterActiveKeys;  // 0x28
    NiBoolKey * m_pkEmitterActiveKeys;  // 0x30
    NiAnimationKey::KeyType m_eEmitterActiveKeyType;  // 0x38
    unsigned char m_ucEmitterActiveSize;  // 0x3c
};

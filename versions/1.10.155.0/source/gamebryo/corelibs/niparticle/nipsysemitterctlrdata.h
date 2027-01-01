#pragma once
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/niboolkey.h"
#include "gamebryo/corelibs/nianimation/nifloatkey.h"
#include "gamebryo/corelibs/nimain/niobject.h"

class NiBoolKey;
class NiFloatKey;
class NiRTTI;
class NiStream;

class NiPSysEmitterCtlrData : public NiObject {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
    virtual ~NiPSysEmitterCtlrData();
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    unsigned int GetNumBirthRateKeys() const;
    NiFloatKey *GetBirthRateKeys(unsigned int &uiNumKeys, NiAnimationKey::KeyType &eType, unsigned char &ucSize) const {
        uiNumKeys = m_uiNumBirthRateKeys;
        eType = m_eBirthRateKeyType;
        ucSize = m_ucBirthRateSize;
        return m_pkBirthRateKeys;
    }
    void ReplaceBirthRateKeys(NiFloatKey *pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    unsigned int GetNumEmitterActiveKeys() const;
    NiBoolKey *GetEmitterActiveKeys(unsigned int &uiNumKeys, NiAnimationKey::KeyType &eType, unsigned char &ucSize) {
        uiNumKeys = m_uiNumEmitterActiveKeys;
        eType = m_eEmitterActiveKeyType;
        ucSize = m_ucEmitterActiveSize;
        return m_pkEmitterActiveKeys;
    }
    void ReplaceEmitterActiveKeys(NiBoolKey *pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void SetBirthRateKeys(NiFloatKey *pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void SetEmitterActiveKeys(NiBoolKey *pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void GuaranteeKeysAtStartAndEnd(float fStartTime, float fEndTime);
protected:
    NiPSysEmitterCtlrData();
public:
    static const NiRTTI ms_RTTI;
protected:
    unsigned int m_uiNumBirthRateKeys;
    NiFloatKey *m_pkBirthRateKeys;
    NiAnimationKey::KeyType m_eBirthRateKeyType;
    unsigned char m_ucBirthRateSize;
    unsigned int m_uiNumEmitterActiveKeys;
    NiBoolKey *m_pkEmitterActiveKeys;
    NiAnimationKey::KeyType m_eEmitterActiveKeyType;
    unsigned char m_ucEmitterActiveSize;
};

#include "gamebryo/corelibs/niparticle/nipsysemitterctlrdata.inl"

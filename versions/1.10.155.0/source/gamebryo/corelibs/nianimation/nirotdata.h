#pragma once
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nimain/niobject.h"

class NiRTTI;
class NiRotData;
class NiRotKey;
class NiStream;
template <class T> class NiPointer;

class NiRotData : public NiObject {
public:
    virtual const NiRTTI * GetRTTI() const;
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
    NiRotData();
    virtual ~NiRotData();
    unsigned int GetNumKeys() const;
    NiRotKey * GetAnim(unsigned int & iNumKeys, NiAnimationKey::KeyType & eType, unsigned char & ucSize) const;
    void ReplaceAnim(NiRotKey * pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void SetAnim(NiRotKey * pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void GuaranteeKeysAtStartAndEnd(float fStartTime, float fEndTime);
    void GetSequenceData(float fStartTime, float fEndTime, NiPointer<NiRotData> & aspRotData);
    static const NiRTTI ms_RTTI;
protected:
    unsigned int m_uiNumKeys;  // 0x10
    NiRotKey * m_pkKeys;  // 0x18
    NiAnimationKey::KeyType m_eType;  // 0x20
    unsigned char m_ucKeySize;  // 0x24
};

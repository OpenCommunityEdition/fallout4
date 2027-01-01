#pragma once
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nimain/niobject.h"

class NiFloatData;
class NiFloatKey;
class NiRTTI;
class NiStream;
template <class T> class NiPointer;

class NiFloatData : public NiObject {
public:
    virtual const NiRTTI * GetRTTI() const;
    virtual void LoadBinary(NiStream & stream);
    virtual void LinkObject(NiStream & stream);
    virtual bool RegisterStreamables(NiStream & stream);
    virtual void SaveBinary(NiStream & stream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
    NiFloatData();
    virtual ~NiFloatData();
    unsigned int GetNumKeys() const;
    NiFloatKey * GetAnim(unsigned int & uiNumKeys, NiAnimationKey::KeyType & eType, unsigned char & ucSize) const;
    void ReplaceAnim(NiFloatKey * pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void SetAnim(NiFloatKey * pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void GuaranteeKeysAtStartAndEnd(float fStartTime, float fEndTime);
    void GetSequenceData(float fStartTime, float fEndTime, NiPointer<NiFloatData> & aspFloatData);
    static const NiRTTI ms_RTTI;
protected:
    unsigned int m_uiNumKeys;  // 0x10
    NiFloatKey * m_pkKeys;  // 0x18
    NiAnimationKey::KeyType m_eType;  // 0x20
    unsigned char m_ucKeySize;  // 0x24
};

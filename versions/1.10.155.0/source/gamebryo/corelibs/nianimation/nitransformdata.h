#pragma once
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nimain/niobject.h"

class NiFloatKey;
class NiPosKey;
class NiRTTI;
class NiRotKey;
class NiStream;
class NiTransformData;
template <class T> class NiPointer;

class NiTransformData : public NiObject {
public:
    virtual const NiRTTI * GetRTTI() const;
    virtual void LoadBinary(NiStream & stream);
    virtual void LinkObject(NiStream & stream);
    virtual bool RegisterStreamables(NiStream & stream);
    virtual void SaveBinary(NiStream & stream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
    NiTransformData();
    virtual ~NiTransformData();
    unsigned int GetNumRotKeys() const;
    NiRotKey * GetRotAnim(unsigned int & uiNumKeys, NiAnimationKey::KeyType & eType, unsigned char & ucSize) const;
    void ReplaceRotAnim(NiRotKey * pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void SetRotAnim(NiRotKey * pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    unsigned int GetNumPosKeys() const;
    NiPosKey * GetPosAnim(unsigned int & iNumKeys, NiAnimationKey::KeyType & eType, unsigned char & ucSize) const;
    void ReplacePosAnim(NiPosKey * pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void SetPosAnim(NiPosKey * pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    unsigned int GetNumScaleKeys() const;
    NiFloatKey * GetScaleAnim(unsigned int & uiNumKeys, NiAnimationKey::KeyType & eType, unsigned char & ucSize) const;
    void ReplaceScaleAnim(NiFloatKey * pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void SetScaleAnim(NiFloatKey * pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void GuaranteeKeysAtStartAndEnd(float fStartTime, float fEndTime);
    void GetSequenceData(float fStartTime, float fEndTime, NiPointer<NiTransformData> & aspTransformData);
protected:
    void CleanRotAnim(NiRotKey * pkRotKeys, unsigned int uiRotKeys, NiAnimationKey::KeyType eType);
public:
    static const NiRTTI ms_RTTI;
protected:
    unsigned short m_usNumRotKeys;  // 0x10
    unsigned short m_usNumPosKeys;  // 0x12
    unsigned short m_usNumScaleKeys;  // 0x14
    NiAnimationKey::KeyType m_eRotType;  // 0x18
    NiAnimationKey::KeyType m_ePosType;  // 0x1c
    NiAnimationKey::KeyType m_eScaleType;  // 0x20
    unsigned char m_ucRotSize;  // 0x24
    unsigned char m_ucPosSize;  // 0x25
    unsigned char m_ucScaleSize;  // 0x26
    NiRotKey * m_pkRotKeys;  // 0x28
    NiPosKey * m_pkPosKeys;  // 0x30
    NiFloatKey * m_pkScaleKeys;  // 0x38
};

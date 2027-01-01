#pragma once
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nimain/niobject.h"

class NiBoolData;
class NiBoolKey;
class NiRTTI;
class NiStream;
template <class T> class NiPointer;

class NiBoolData : public NiObject {
public:
    virtual const NiRTTI * GetRTTI() const;
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & stream);
    virtual bool RegisterStreamables(NiStream & stream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
    NiBoolData();
    virtual ~NiBoolData();
    unsigned int GetNumKeys() const;
    NiBoolKey * GetAnim(unsigned int & uiNumKeys, NiAnimationKey::KeyType & eType, unsigned char & ucSize) const;
    void ReplaceAnim(NiBoolKey * pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void SetAnim(NiBoolKey * pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void GuaranteeKeysAtStartAndEnd(float fStartTime, float fEndTime);
    void GetSequenceData(float fStartTime, float fEndTime, NiPointer<NiBoolData> & aspBoolData);
    static const NiRTTI ms_RTTI;
protected:
    unsigned int m_uiNumKeys;  // 0x10
    NiBoolKey * m_pkKeys;  // 0x18
    NiAnimationKey::KeyType m_eType;  // 0x20
    unsigned char m_ucKeySize;  // 0x24
};

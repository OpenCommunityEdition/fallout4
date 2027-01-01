#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nimain/niobject.h"

class NiFloatData;
class NiFloatKey;
class NiRTTI;
class NiStream;

class NiFloatData : public NiObject {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void LoadBinary(NiStream &stream);
    virtual void LinkObject(NiStream &stream);
    virtual bool RegisterStreamables(NiStream &stream);
    virtual void SaveBinary(NiStream &stream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
    NiFloatData();
    virtual ~NiFloatData();
    unsigned int GetNumKeys() const { return m_uiNumKeys; }
    NiFloatKey *GetAnim(unsigned int &uiNumKeys, NiAnimationKey::KeyType &eType, unsigned char &ucSize) const;
    void ReplaceAnim(NiFloatKey *pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void SetAnim(NiFloatKey *pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void GuaranteeKeysAtStartAndEnd(float fStartTime, float fEndTime);
    void GetSequenceData(float fStartTime, float fEndTime, NiPointer<NiFloatData> &aspFloatData);
    static const NiRTTI ms_RTTI;
protected:
    unsigned int m_uiNumKeys;
    NiFloatKey *m_pkKeys;
    NiAnimationKey::KeyType m_eType;
    unsigned char m_ucKeySize;
};

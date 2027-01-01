#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nimain/niobject.h"

class NiFloatKey;
class NiPosKey;
class NiRTTI;
class NiRotKey;
class NiStream;
class NiTransformData;

class NiTransformData : public NiObject {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void LoadBinary(NiStream &stream);
    virtual void LinkObject(NiStream &stream);
    virtual bool RegisterStreamables(NiStream &stream);
    virtual void SaveBinary(NiStream &stream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
    NiTransformData();
    virtual ~NiTransformData();
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    unsigned int GetNumRotKeys() const { return m_usNumRotKeys; }
    NiRotKey *GetRotAnim(unsigned int &uiNumKeys, NiAnimationKey::KeyType &eType, unsigned char &ucSize) const;
    void ReplaceRotAnim(NiRotKey *pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void SetRotAnim(NiRotKey *pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    unsigned int GetNumPosKeys() const { return m_usNumPosKeys; }
    NiPosKey *GetPosAnim(unsigned int &iNumKeys, NiAnimationKey::KeyType &eType, unsigned char &ucSize) const;
    void ReplacePosAnim(NiPosKey *pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void SetPosAnim(NiPosKey *pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    unsigned int GetNumScaleKeys() const { return m_usNumScaleKeys; }
    NiFloatKey *GetScaleAnim(unsigned int &uiNumKeys, NiAnimationKey::KeyType &eType, unsigned char &ucSize) const;
    void ReplaceScaleAnim(NiFloatKey *pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void SetScaleAnim(NiFloatKey *pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void GuaranteeKeysAtStartAndEnd(float fStartTime, float fEndTime);
    void GetSequenceData(float fStartTime, float fEndTime, NiPointer<NiTransformData> &aspTransformData);
protected:
    void CleanRotAnim(NiRotKey *pkRotKeys, unsigned int uiRotKeys, NiAnimationKey::KeyType eType);
public:
    static const NiRTTI ms_RTTI;
protected:
    unsigned short m_usNumRotKeys;
    unsigned short m_usNumPosKeys;
    unsigned short m_usNumScaleKeys;
    NiAnimationKey::KeyType m_eRotType;
    NiAnimationKey::KeyType m_ePosType;
    NiAnimationKey::KeyType m_eScaleType;
    unsigned char m_ucRotSize;
    unsigned char m_ucPosSize;
    unsigned char m_ucScaleSize;
    NiRotKey *m_pkRotKeys;
    NiPosKey *m_pkPosKeys;
    NiFloatKey *m_pkScaleKeys;
};

#include "gamebryo/corelibs/nianimation/nitransformdata.inl"

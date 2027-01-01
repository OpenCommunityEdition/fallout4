#pragma once
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nimain/niobject.h"

class NiFloatKey;
class NiRTTI;
class NiStream;

class NiUVData : public NiObject {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
    NiUVData();
    virtual ~NiUVData();
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    unsigned int GetNumUOffsetKeys() const;
    NiFloatKey *GetUOffsetAnim(unsigned int &, NiAnimationKey::KeyType &, unsigned char &) const;
    unsigned int GetNumVOffsetKeys() const;
    NiFloatKey *GetVOffsetAnim(unsigned int &, NiAnimationKey::KeyType &, unsigned char &) const;
    void ReplaceUOffsetAnim(NiFloatKey *pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void ReplaceVOffsetAnim(NiFloatKey *pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void SetUOffsetAnim(NiFloatKey *pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void SetVOffsetAnim(NiFloatKey *pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    unsigned int GetNumUTilingKeys() const;
    NiFloatKey *GetUTilingAnim(unsigned int &, NiAnimationKey::KeyType &, unsigned char &) const;
    unsigned int GetNumVTilingKeys() const;
    NiFloatKey *GetVTilingAnim(unsigned int &, NiAnimationKey::KeyType &, unsigned char &) const;
    void ReplaceUTilingAnim(NiFloatKey *pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void ReplaceVTilingAnim(NiFloatKey *pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void SetUTilingAnim(NiFloatKey *pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void SetVTilingAnim(NiFloatKey *pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    float GetLastUOffset() const;
    float GetLastVOffset() const;
    float GetLastUTiling() const;
    float GetLastVTiling() const;
    void SetLastUVOffsetTiling(float, float, float, float);
    void GuaranteeKeysAtStartAndEnd(float fStartTime, float fEndTime);
    static const NiRTTI ms_RTTI;
protected:
    unsigned int m_uiNumUOffsetKeys;
    NiFloatKey *m_pkUOffsetKeys;
    NiAnimationKey::KeyType m_eUOffsetType;
    unsigned int m_uiNumVOffsetKeys;
    NiFloatKey *m_pkVOffsetKeys;
    NiAnimationKey::KeyType m_eVOffsetType;
    unsigned int m_uiNumUTilingKeys;
    NiFloatKey *m_pkUTilingKeys;
    NiAnimationKey::KeyType m_eUTilingType;
    unsigned int m_uiNumVTilingKeys;
    NiFloatKey *m_pkVTilingKeys;
    NiAnimationKey::KeyType m_eVTilingType;
    float m_fLastUOffset;
    float m_fLastVOffset;
    float m_fLastUTiling;
    float m_fLastVTiling;
    unsigned char m_ucUOffsetSize;
    unsigned char m_ucVOffsetSize;
    unsigned char m_ucUTilingSize;
    unsigned char m_ucVTilingSize;
};

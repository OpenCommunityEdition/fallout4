#pragma once
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nimain/niobject.h"

class NiFloatKey;
class NiRTTI;
class NiStream;

class NiUVData : public NiObject {
public:
    virtual const NiRTTI * GetRTTI() const;
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
    NiUVData();
    virtual ~NiUVData();
    unsigned int GetNumUOffsetKeys() const;
    NiFloatKey * GetUOffsetAnim(unsigned int &, NiAnimationKey::KeyType &, unsigned char &) const;
    unsigned int GetNumVOffsetKeys() const;
    NiFloatKey * GetVOffsetAnim(unsigned int &, NiAnimationKey::KeyType &, unsigned char &) const;
    void ReplaceUOffsetAnim(NiFloatKey * pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void ReplaceVOffsetAnim(NiFloatKey * pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void SetUOffsetAnim(NiFloatKey * pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void SetVOffsetAnim(NiFloatKey * pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    unsigned int GetNumUTilingKeys() const;
    NiFloatKey * GetUTilingAnim(unsigned int &, NiAnimationKey::KeyType &, unsigned char &) const;
    unsigned int GetNumVTilingKeys() const;
    NiFloatKey * GetVTilingAnim(unsigned int &, NiAnimationKey::KeyType &, unsigned char &) const;
    void ReplaceUTilingAnim(NiFloatKey * pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void ReplaceVTilingAnim(NiFloatKey * pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void SetUTilingAnim(NiFloatKey * pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void SetVTilingAnim(NiFloatKey * pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    float GetLastUOffset() const;
    float GetLastVOffset() const;
    float GetLastUTiling() const;
    float GetLastVTiling() const;
    void SetLastUVOffsetTiling(float, float, float, float);
    void GuaranteeKeysAtStartAndEnd(float fStartTime, float fEndTime);
    static const NiRTTI ms_RTTI;
protected:
    unsigned int m_uiNumUOffsetKeys;  // 0x10
    NiFloatKey * m_pkUOffsetKeys;  // 0x18
    NiAnimationKey::KeyType m_eUOffsetType;  // 0x20
    unsigned int m_uiNumVOffsetKeys;  // 0x24
    NiFloatKey * m_pkVOffsetKeys;  // 0x28
    NiAnimationKey::KeyType m_eVOffsetType;  // 0x30
    unsigned int m_uiNumUTilingKeys;  // 0x34
    NiFloatKey * m_pkUTilingKeys;  // 0x38
    NiAnimationKey::KeyType m_eUTilingType;  // 0x40
    unsigned int m_uiNumVTilingKeys;  // 0x44
    NiFloatKey * m_pkVTilingKeys;  // 0x48
    NiAnimationKey::KeyType m_eVTilingType;  // 0x50
    float m_fLastUOffset;  // 0x54
    float m_fLastVOffset;  // 0x58
    float m_fLastUTiling;  // 0x5c
    float m_fLastVTiling;  // 0x60
    unsigned char m_ucUOffsetSize;  // 0x64
    unsigned char m_ucVOffsetSize;  // 0x65
    unsigned char m_ucUTilingSize;  // 0x66
    unsigned char m_ucVTilingSize;  // 0x67
};

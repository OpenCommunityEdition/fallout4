#pragma once
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nikeybasedinterpolator.h"
#include "gamebryo/corelibs/nianimation/niquattransform.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class NiCloningProcess;
class NiColorA;
class NiFloatKey;
class NiInterpolator;
class NiObject;
class NiObjectNET;
class NiPoint3;
class NiPosKey;
class NiQuaternion;
class NiRTTI;
class NiRotKey;
class NiStream;
class NiTransformData;
class NiTransformInterpolator;

class NiTransformInterpolator : public NiKeyBasedInterpolator {
public:
    enum Channel {
        POSITION,
        ROTATION,
        SCALE,
    };
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(NiTransformInterpolator * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
    NiTransformInterpolator(NiQuatTransform pkData);
    NiTransformInterpolator(NiTransformData * pkData);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, NiQuaternion & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, NiColorA & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, NiPoint3 & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, float & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, bool & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, NiQuatTransform & kValue);
    virtual bool IsTransformValueSupported() const;
    NiTransformData * GetTransformData() const;
    void SetTransformData(NiTransformData * pkData);
    unsigned int GetNumPosKeys() const;
    NiPosKey * GetPosData(unsigned int & uiNumKeys, NiAnimationKey::KeyType & eType, unsigned char & ucSize) const;
    void ReplacePosData(NiPosKey *, unsigned int, NiAnimationKey::KeyType);
    void SetPoseTranslate(NiPoint3 kTranslate);
    unsigned int GetNumRotKeys() const;
    NiRotKey * GetRotData(unsigned int & uiNumKeys, NiAnimationKey::KeyType & eType, unsigned char & ucSize) const;
    void ReplaceRotData(NiRotKey *, unsigned int, NiAnimationKey::KeyType);
    void SetPoseRotate(NiQuaternion kRotate);
    unsigned int GetNumScaleKeys() const;
    NiFloatKey * GetScaleData(unsigned int & uiNumKeys, NiAnimationKey::KeyType & eType, unsigned char & ucSize) const;
    void ReplaceScaleData(NiFloatKey *, unsigned int, NiAnimationKey::KeyType);
    void SetPoseScale(float fScale);
    void SetPoseValue(NiQuatTransform kPoseValue);
    virtual unsigned short GetKeyChannelCount() const;
    virtual unsigned int GetKeyCount(unsigned short usChannel) const;
    virtual NiAnimationKey::KeyType GetKeyType(unsigned short usChannel) const;
    virtual NiAnimationKey::KeyContent GetKeyContent(unsigned short usChannel) const;
    virtual NiAnimationKey * GetKeyArray(unsigned short usChannel) const;
    virtual unsigned char GetKeyStride(unsigned short usChannel) const;
    virtual bool GetChannelPosed(unsigned short usChannel) const;
    virtual void Collapse();
    virtual void GuaranteeTimeRange(float fStartTime, float fEndTime);
    virtual NiInterpolator * GetSequenceInterpolator(float aStartTime, float aEndTime);
    static const NiRTTI ms_RTTI;
protected:
    NiQuatTransform m_kTransformValue;  // 0x18
    NiPointer<NiTransformData> m_spData;  // 0x38
    unsigned short m_usLastTransIdx;  // 0x40
    unsigned short m_usLastRotIdx;  // 0x42
    unsigned short m_usLastScaleIdx;  // 0x44
    bool bPose;  // 0x46
};

#pragma once
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nikeybasedinterpolator.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class NiBoolData;
class NiBoolInterpolator;
class NiBoolKey;
class NiCloningProcess;
class NiColorA;
class NiInterpolator;
class NiObject;
class NiObjectNET;
class NiPoint3;
class NiQuatTransform;
class NiQuaternion;
class NiRTTI;
class NiStream;

class NiBoolInterpolator : public NiKeyBasedInterpolator {
public:
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(NiBoolInterpolator * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
    NiBoolInterpolator(bool pkBoolData);
    NiBoolInterpolator(NiBoolData * pkBoolData);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, NiQuatTransform & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, NiColorA & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, NiPoint3 & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, NiQuaternion & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, float & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, bool & kValue);
    virtual bool IsBoolValueSupported() const;
    NiBoolData * GetBoolData() const;
    void SetBoolData(NiBoolData * pkBoolData);
    void SetPoseValue(bool bPoseValue);
    NiBoolKey * GetKeys(unsigned int & uiNumKeys, NiAnimationKey::KeyType & eType, unsigned char & ucSize) const;
    void ReplaceKeys(NiBoolKey * pkKeys, NiAnimationKey::KeyType eType, unsigned int uiNumKeys);
    void SetKeys(NiBoolKey *, NiAnimationKey::KeyType, unsigned int);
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
    virtual NiBoolInterpolator * IsNiBoolInterpolator();
    static const NiRTTI ms_RTTI;
protected:
    unsigned char m_bBoolValue;  // 0x18
    NiPointer<NiBoolData> m_spBoolData;  // 0x20
    unsigned int m_uiLastIdx;  // 0x28
};

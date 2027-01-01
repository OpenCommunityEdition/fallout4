#pragma once
#include "gamebryo/corelibs/nianimation/nirotdata.h"
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nikeybasedinterpolator.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class NiCloningProcess;
class NiColorA;
class NiInterpolator;
class NiObject;
class NiObjectNET;
class NiPoint3;
class NiQuatTransform;
class NiQuaternionInterpolator;
class NiRTTI;
class NiRotData;
class NiRotKey;
class NiStream;

class NiQuaternionInterpolator : public NiKeyBasedInterpolator {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiQuaternionInterpolator *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
    NiQuaternionInterpolator(NiQuaternion pkQuaternionData);
    NiQuaternionInterpolator(NiRotData *pkQuaternionData);
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, float &kValue) {
        return NiInterpolator::Update(fTime, pkInterpTarget, kValue);
    }
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, NiColorA &kValue) {
        return NiInterpolator::Update(fTime, pkInterpTarget, kValue);
    }
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, NiPoint3 &kValue) {
        return NiInterpolator::Update(fTime, pkInterpTarget, kValue);
    }
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, NiQuatTransform &kValue) {
        return NiInterpolator::Update(fTime, pkInterpTarget, kValue);
    }
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, bool &kValue) {
        return NiInterpolator::Update(fTime, pkInterpTarget, kValue);
    }
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, NiQuaternion &kValue);
    virtual bool IsQuaternionValueSupported() const;
    NiRotData *GetQuaternionData() const;
    void SetQuaternionData(NiRotData *pkQuaternionData) { m_spQuaternionData = pkQuaternionData; }
    void SetPoseValue(NiQuaternion kPoseValue);
    NiRotKey *GetKeys(unsigned int &uiNumKeys, NiAnimationKey::KeyType &eType, unsigned char &ucSize) const;
    void ReplaceKeys(NiRotKey *, unsigned int, NiAnimationKey::KeyType);
    void SetKeys(NiRotKey *, unsigned int, NiAnimationKey::KeyType);
    virtual unsigned short GetKeyChannelCount() const;
    virtual unsigned int GetKeyCount(unsigned short usChannel) const;
    virtual NiAnimationKey::KeyType GetKeyType(unsigned short usChannel) const;
    virtual NiAnimationKey::KeyContent GetKeyContent(unsigned short usChannel) const;
    virtual NiAnimationKey *GetKeyArray(unsigned short usChannel) const;
    virtual unsigned char GetKeyStride(unsigned short usChannel) const;
    virtual bool GetChannelPosed(unsigned short usChannel) const;
    virtual void Collapse();
    virtual void GuaranteeTimeRange(float fStartTime, float fEndTime);
    virtual NiInterpolator *GetSequenceInterpolator(float aStartTime, float aEndTime);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    static const NiRTTI ms_RTTI;
private:
    NiQuaternion m_kQuaternionValue;
    NiPointer<NiRotData> m_spQuaternionData;
    unsigned int m_uiLastIdx;
};

#include "gamebryo/corelibs/nianimation/niquaternioninterpolator.inl"

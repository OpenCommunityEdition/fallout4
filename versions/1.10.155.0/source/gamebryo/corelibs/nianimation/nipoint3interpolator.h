#pragma once
#include "gamebryo/corelibs/nianimation/niposdata.h"
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nikeybasedinterpolator.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"

class NiCloningProcess;
class NiColorA;
class NiInterpolator;
class NiObject;
class NiObjectNET;
class NiPoint3Interpolator;
class NiPosData;
class NiPosKey;
class NiQuatTransform;
class NiQuaternion;
class NiRTTI;
class NiStream;

class NiPoint3Interpolator : public NiKeyBasedInterpolator {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiPoint3Interpolator *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
    NiPoint3Interpolator(NiPoint3 pkPoint3Data);
    NiPoint3Interpolator(NiPosData *pkPoint3Data);
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, NiQuaternion &kValue) {
        return NiInterpolator::Update(fTime, pkInterpTarget, kValue);
    }
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, NiColorA &kValue) {
        return NiInterpolator::Update(fTime, pkInterpTarget, kValue);
    }
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, float &kValue) {
        return NiInterpolator::Update(fTime, pkInterpTarget, kValue);
    }
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, NiQuatTransform &kValue) {
        return NiInterpolator::Update(fTime, pkInterpTarget, kValue);
    }
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, bool &kValue) {
        return NiInterpolator::Update(fTime, pkInterpTarget, kValue);
    }
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, NiPoint3 &kValue);
    virtual bool IsPoint3ValueSupported() const;
    NiPosData *GetPoint3Data() const;
    void SetPoint3Data(NiPosData *pkPoint3Data) { m_spPoint3Data = pkPoint3Data; }
    void SetPoseValue(NiPoint3 kPoseValue);
    NiPosKey *GetKeys(unsigned int &uiNumKeys, NiAnimationKey::KeyType &eType, unsigned char &ucSize) const;
    void ReplaceKeys(NiPosKey *, unsigned int, NiAnimationKey::KeyType);
    void SetKeys(NiPosKey *pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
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
protected:
    NiPoint3 m_kPoint3Value;
    NiPointer<NiPosData> m_spPoint3Data;
    unsigned int m_uiLastIdx;
};

#include "gamebryo/corelibs/nianimation/nipoint3interpolator.inl"

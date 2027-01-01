#pragma once
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nikeybasedinterpolator.h"
#include "gamebryo/corelibs/nianimation/niquattransform.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSTreadTransfInterpolator;
class NiCloningProcess;
class NiColorA;
class NiFloatData;
class NiObject;
class NiObjectNET;
class NiPoint3;
class NiQuaternion;
class NiRTTI;
class NiStream;

class BSTreadTransfInterpolator : public NiKeyBasedInterpolator {
public:
    struct LinkInfo {
        NiQuatTransform Start;
        NiQuatTransform End;
        BSFixedString Name;
    };
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(BSTreadTransfInterpolator *pkDest, NiCloningProcess &kCloning);
    BSTreadTransfInterpolator(unsigned int auiNumLinks, LinkInfo *apLinks, NiFloatData *apLerpData);
    BSTreadTransfInterpolator();
    virtual ~BSTreadTransfInterpolator();
    virtual unsigned short GetKeyChannelCount() const;
    virtual unsigned int GetKeyCount(unsigned short usChannel) const;
    virtual NiAnimationKey::KeyType GetKeyType(unsigned short usChannel) const;
    virtual NiAnimationKey::KeyContent GetKeyContent(unsigned short usChannel) const;
    virtual NiAnimationKey *GetKeyArray(unsigned short usChannel) const;
    virtual unsigned char GetKeyStride(unsigned short usChannel) const;
    virtual bool GetChannelPosed(unsigned short usChannel) const;
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, NiColorA &kValue) { return NiInterpolator::Update(fTime, pkInterpTarget, kValue); }
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, NiPoint3 &kValue) { return NiInterpolator::Update(fTime, pkInterpTarget, kValue); }
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, NiQuaternion &kValue) { return NiInterpolator::Update(fTime, pkInterpTarget, kValue); }
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, float &kValue) { return NiInterpolator::Update(fTime, pkInterpTarget, kValue); }
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, bool &kValue) { return NiInterpolator::Update(fTime, pkInterpTarget, kValue); }
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, NiQuatTransform &kValue);
    virtual bool IsTransformValueSupported() const;
    float QDiffLerp() { return fDiffLerp; }
    unsigned int QNumLinks() const { return uiNumLinks; }
    LinkInfo *QInfoAt(unsigned int auiIdx) const { return &Links[auiIdx]; }
    static const NiRTTI ms_RTTI;
protected:
    LinkInfo *Links;
    unsigned int uiNumLinks;
    float fCurrLerp;
    float fDiffLerp;
    unsigned int uiLastLerpIdx;
    NiPointer<NiFloatData> spLerpData;
};

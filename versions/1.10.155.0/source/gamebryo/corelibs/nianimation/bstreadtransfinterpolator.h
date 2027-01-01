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
        NiQuatTransform Start;  // 0x0
        NiQuatTransform End;  // 0x20
        BSFixedString Name;  // 0x40
    };
    virtual const NiRTTI * GetRTTI() const;
    virtual void LoadBinary(NiStream & arStream);
    virtual void LinkObject(NiStream & arStream);
    virtual bool RegisterStreamables(NiStream & arStream);
    virtual void SaveBinary(NiStream & arStream);
    virtual bool IsEqual(NiObject * apObject);
    static NiObject * CreateObject();
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(BSTreadTransfInterpolator * pkDest, NiCloningProcess & kCloning);
    BSTreadTransfInterpolator(unsigned int auiNumLinks, BSTreadTransfInterpolator::LinkInfo * apLinks, NiFloatData * apLerpData);
    BSTreadTransfInterpolator();
    virtual ~BSTreadTransfInterpolator();
    virtual unsigned short GetKeyChannelCount() const;
    virtual unsigned int GetKeyCount(unsigned short usChannel) const;
    virtual NiAnimationKey::KeyType GetKeyType(unsigned short usChannel) const;
    virtual NiAnimationKey::KeyContent GetKeyContent(unsigned short usChannel) const;
    virtual NiAnimationKey * GetKeyArray(unsigned short usChannel) const;
    virtual unsigned char GetKeyStride(unsigned short usChannel) const;
    virtual bool GetChannelPosed(unsigned short usChannel) const;
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, NiColorA & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, NiPoint3 & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, NiQuaternion & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, float & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, bool & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, NiQuatTransform & kValue);
    virtual bool IsTransformValueSupported() const;
    float QDiffLerp();
    unsigned int QNumLinks() const;
    BSTreadTransfInterpolator::LinkInfo * QInfoAt(unsigned int auiIdx) const;
    static const NiRTTI ms_RTTI;
protected:
    BSTreadTransfInterpolator::LinkInfo * Links;  // 0x18
    unsigned int uiNumLinks;  // 0x20
    float fCurrLerp;  // 0x24
    float fDiffLerp;  // 0x28
    unsigned int uiLastLerpIdx;  // 0x2c
    NiPointer<NiFloatData> spLerpData;  // 0x30
};

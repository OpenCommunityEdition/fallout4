#pragma once
#include "gamebryo/corelibs/nianimation/niblendinterpolator.h"

class BSBlendTreadTransfInterpolator;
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

class BSBlendTreadTransfInterpolator : public NiBlendInterpolator {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(BSBlendTreadTransfInterpolator *pkDest, NiCloningProcess &kCloning);
    BSBlendTreadTransfInterpolator();
    virtual ~BSBlendTreadTransfInterpolator();
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, NiQuaternion &kValue) { return NiInterpolator::Update(fTime, pkInterpTarget, kValue); }
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, NiColorA &kValue) { return NiInterpolator::Update(fTime, pkInterpTarget, kValue); }
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, NiPoint3 &kValue) { return NiInterpolator::Update(fTime, pkInterpTarget, kValue); }
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, float &kValue) { return NiInterpolator::Update(fTime, pkInterpTarget, kValue); }
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, bool &kValue) { return NiInterpolator::Update(fTime, pkInterpTarget, kValue); }
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, NiQuatTransform &kValue);
    float QCurrLerp() { return fCurrLerp; }
protected:
    virtual bool InterpolatorIsCorrectType(NiInterpolator *pkInterpolator) const;
    bool StoreSingleValue(float fTime, NiObjectNET *pkInterpTarget, NiQuatTransform &kValue);
    bool BlendValues(float fTime, NiObjectNET *pkInterpTarget, NiQuatTransform &kValue);
public:
    static const NiRTTI ms_RTTI;
protected:
    float fCurrLerp;
};

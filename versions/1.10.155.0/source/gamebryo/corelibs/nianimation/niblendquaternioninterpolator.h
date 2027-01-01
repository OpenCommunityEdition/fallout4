#pragma once
#include "gamebryo/corelibs/nianimation/niblendinterpolator.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"

class NiBlendQuaternionInterpolator;
class NiCloningProcess;
class NiColorA;
class NiInterpolator;
class NiObject;
class NiObjectNET;
class NiPoint3;
class NiQuatTransform;
class NiRTTI;
class NiStream;

class NiBlendQuaternionInterpolator : public NiBlendInterpolator {
public:
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(NiBlendQuaternionInterpolator * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
protected:
    NiBlendQuaternionInterpolator();
public:
    NiBlendQuaternionInterpolator(bool bManagerControlled, float fWeightThreshold, unsigned char ucArraySize);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, NiQuatTransform & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, NiColorA & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, NiPoint3 & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, float & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, bool & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, NiQuaternion & kValue);
    virtual bool IsQuaternionValueSupported() const;
protected:
    virtual bool InterpolatorIsCorrectType(NiInterpolator * pkInterpolator) const;
    bool StoreSingleValue(float fTime, NiObjectNET * pkInterpTarget, NiQuaternion & kValue);
    bool BlendValues(float fTime, NiObjectNET * pkInterpTarget, NiQuaternion & kValue);
public:
    static const NiRTTI ms_RTTI;
protected:
    NiQuaternion m_kQuaternionValue;  // 0x48
};

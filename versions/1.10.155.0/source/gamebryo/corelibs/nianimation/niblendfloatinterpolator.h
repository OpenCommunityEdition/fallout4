#pragma once
#include "gamebryo/corelibs/nianimation/niblendinterpolator.h"

class NiBlendFloatInterpolator;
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

class NiBlendFloatInterpolator : public NiBlendInterpolator {
public:
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(NiBlendFloatInterpolator * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
protected:
    NiBlendFloatInterpolator();
public:
    NiBlendFloatInterpolator(bool bManagerControlled, float fWeightThreshold, unsigned char ucArraySize);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, NiQuatTransform & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, NiColorA & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, NiPoint3 & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, NiQuaternion & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, bool & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, float & kValue);
    virtual bool IsFloatValueSupported() const;
    float GetFloat();
protected:
    virtual bool InterpolatorIsCorrectType(NiInterpolator * pkInterpolator) const;
    bool StoreSingleValue(float fTime, NiObjectNET * pkInterpTarget, float & fValue);
    bool BlendValues(float fTime, NiObjectNET * pkInterpTarget, float & fValue);
public:
    static const NiRTTI ms_RTTI;
protected:
    float m_fFloatValue;  // 0x48
};

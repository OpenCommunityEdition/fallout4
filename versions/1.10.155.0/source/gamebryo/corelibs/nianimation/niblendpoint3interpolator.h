#pragma once
#include "gamebryo/corelibs/nianimation/niblendinterpolator.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class NiBlendPoint3Interpolator;
class NiCloningProcess;
class NiColorA;
class NiInterpolator;
class NiObject;
class NiObjectNET;
class NiQuatTransform;
class NiQuaternion;
class NiRTTI;
class NiStream;

class NiBlendPoint3Interpolator : public NiBlendInterpolator {
public:
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(NiBlendPoint3Interpolator * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
protected:
    NiBlendPoint3Interpolator();
public:
    NiBlendPoint3Interpolator(bool bManagerControlled, float fWeightThreshold, unsigned char ucArraySize);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, NiQuaternion & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, NiColorA & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, NiQuatTransform & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, float & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, bool & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, NiPoint3 & kValue);
    virtual bool IsPoint3ValueSupported() const;
protected:
    virtual bool InterpolatorIsCorrectType(NiInterpolator * pkInterpolator) const;
    bool StoreSingleValue(float fTime, NiObjectNET * pkInterpTarget, NiPoint3 & kValue);
    bool BlendValues(float fTime, NiObjectNET * pkInterpTarget, NiPoint3 & kValue);
public:
    static const NiRTTI ms_RTTI;
protected:
    NiPoint3 m_kPoint3Value;  // 0x48
    bool m_bValidValue;  // 0x54
};

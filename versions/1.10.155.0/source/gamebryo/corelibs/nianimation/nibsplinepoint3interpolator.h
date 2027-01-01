#pragma once
#include "gamebryo/corelibs/nianimation/nibsplineinterpolator.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class NiBSplineBasisData;
class NiBSplineData;
class NiBSplinePoint3Interpolator;
class NiCloningProcess;
class NiColorA;
class NiObject;
class NiObjectNET;
class NiQuatTransform;
class NiQuaternion;
class NiRTTI;
class NiStream;

class NiBSplinePoint3Interpolator : public NiBSplineInterpolator {
public:
    enum Channel {
        POINT3,
    };
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(NiBSplinePoint3Interpolator * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
    NiBSplinePoint3Interpolator(const NiPoint3 & kPoseValue);
    NiBSplinePoint3Interpolator(NiBSplineData * pkData, unsigned int kPoint3CPHandle, NiBSplineBasisData * pkBasisData);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, NiQuaternion & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, NiColorA & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, float & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, NiQuatTransform & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, bool & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, NiPoint3 & kValue);
    virtual bool IsPoint3ValueSupported() const;
    void SetPoseValue(NiPoint3 & rkPoseValue);
    virtual unsigned short GetChannelCount() const;
    virtual unsigned int GetDimension(unsigned short usChannel) const;
    virtual unsigned int GetDegree(unsigned short usChannel) const;
    virtual bool GetChannelPosed(unsigned short usChannel) const;
    virtual unsigned int GetControlHandle(unsigned short usChannel) const;
    virtual void SetControlHandle(unsigned int kControlHandle, unsigned short usChannel);
    static const NiRTTI ms_RTTI;
protected:
    NiPoint3 m_kPoint3Value;  // 0x30
    unsigned int m_kPoint3CPHandle;  // 0x3c
};

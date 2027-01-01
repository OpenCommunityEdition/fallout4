#pragma once
#include "gamebryo/corelibs/nianimation/nibsplinepoint3interpolator.h"

class NiBSplineBasisData;
class NiBSplineCompPoint3Interpolator;
class NiBSplineData;
class NiCloningProcess;
class NiColorA;
class NiObject;
class NiObjectNET;
class NiPoint3;
class NiQuatTransform;
class NiQuaternion;
class NiRTTI;
class NiStream;

class NiBSplineCompPoint3Interpolator : public NiBSplinePoint3Interpolator {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiBSplineCompPoint3Interpolator *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
    NiBSplineCompPoint3Interpolator(const NiPoint3 &kPoseValue);
    NiBSplineCompPoint3Interpolator(NiBSplineData *pkData, unsigned int kPoint3CPHandle, NiBSplineBasisData *pkBasisData);
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, NiQuaternion &kValue) { return NiInterpolator::Update(fTime, pkInterpTarget, kValue); }
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, NiColorA &kValue) { return NiInterpolator::Update(fTime, pkInterpTarget, kValue); }
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, float &kValue) { return NiInterpolator::Update(fTime, pkInterpTarget, kValue); }
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, NiQuatTransform &kValue) { return NiInterpolator::Update(fTime, pkInterpTarget, kValue); }
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, bool &kValue) { return NiInterpolator::Update(fTime, pkInterpTarget, kValue); }
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, NiPoint3 &kValue);
    void SetOffset(float fOffset, unsigned short usChannel);
    void SetHalfRange(float fHalfRange, unsigned short usChannel);
    float GetOffset(unsigned short usChannel) const;
    float GetHalfRange(unsigned short usChannel) const;
    virtual bool UsesCompressedControlPoints() const;
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    static const NiRTTI ms_RTTI;
protected:
    float m_afCompScalars[2];
};

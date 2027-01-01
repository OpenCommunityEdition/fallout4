#pragma once
#include "gamebryo/corelibs/nianimation/niblendinterpolator.h"

class NiBlendTransformInterpolator;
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

class NiBlendTransformInterpolator : public NiBlendInterpolator {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiBlendTransformInterpolator *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
    NiBlendTransformInterpolator();
    NiBlendTransformInterpolator(bool bManagerControlled, float fWeightThreshold, unsigned char ucArraySize);
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, NiQuaternion &kValue) { return NiInterpolator::Update(fTime, pkInterpTarget, kValue); }
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, NiColorA &kValue) { return NiInterpolator::Update(fTime, pkInterpTarget, kValue); }
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, NiPoint3 &kValue) { return NiInterpolator::Update(fTime, pkInterpTarget, kValue); }
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, float &kValue) { return NiInterpolator::Update(fTime, pkInterpTarget, kValue); }
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, bool &kValue) { return NiInterpolator::Update(fTime, pkInterpTarget, kValue); }
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, NiQuatTransform &kValue);
    virtual bool IsTransformValueSupported() const;
    void CreateCloneInPlace(NiBlendTransformInterpolator *pkClone, NiCloningProcess &kCloning);
    static void SetAlwaysBlend(bool abTF) { bsAlwaysBlend = abTF; }
    static bool QAlwaysBlend();
protected:
    virtual bool InterpolatorIsCorrectType(NiInterpolator *pkInterpolator) const;
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
protected:
#endif
    bool StoreSingleValue(float fTime, NiObjectNET *pkInterpTarget, NiQuatTransform &kValue);
    bool BlendValues(float fTime, NiObjectNET *pkInterpTarget, NiQuatTransform &kValue);
public:
    static const NiRTTI ms_RTTI;
    static bool bsAlwaysBlend;
};

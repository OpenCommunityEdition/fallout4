#pragma once
#include "gamebryo/corelibs/nianimation/nibsplineinterpolator.h"
#include "gamebryo/corelibs/nianimation/niquattransform.h"

class NiBSplineBasisData;
class NiBSplineData;
class NiBSplineTransformInterpolator;
class NiCloningProcess;
class NiColorA;
class NiObject;
class NiObjectNET;
class NiPoint3;
class NiQuaternion;
class NiRTTI;
class NiStream;

class NiBSplineTransformInterpolator : public NiBSplineInterpolator {
public:
    enum Channel {
        POSITION,
        ROTATION,
        SCALE,
    };
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiBSplineTransformInterpolator *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
    NiBSplineTransformInterpolator(NiQuatTransform kPoseValue);
    NiBSplineTransformInterpolator(NiBSplineData *pkData, unsigned int kTransCPHandle, unsigned int kRotCPHandle, unsigned int kScaleCPHandle, NiBSplineBasisData *pkBasisData);
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, NiQuaternion &kValue) { return NiInterpolator::Update(fTime, pkInterpTarget, kValue); }
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, NiColorA &kValue) { return NiInterpolator::Update(fTime, pkInterpTarget, kValue); }
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, NiPoint3 &kValue) { return NiInterpolator::Update(fTime, pkInterpTarget, kValue); }
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, float &kValue) { return NiInterpolator::Update(fTime, pkInterpTarget, kValue); }
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, bool &kValue) { return NiInterpolator::Update(fTime, pkInterpTarget, kValue); }
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, NiQuatTransform &kValue);
    virtual bool IsTransformValueSupported() const;
    void SetPoseTranslate(NiPoint3 kTranslate);
    void SetPoseRotate(NiQuaternion kRotate);
    void SetPoseScale(float fScale);
    void SetPoseValue(NiQuatTransform kPoseValue);
    virtual unsigned short GetChannelCount() const;
    virtual unsigned int GetDimension(unsigned short usChannel) const;
    virtual unsigned int GetDegree(unsigned short usChannel) const;
    virtual bool GetChannelPosed(unsigned short usChannel) const;
    virtual unsigned int GetControlHandle(unsigned short usChannel) const;
    virtual void SetControlHandle(unsigned int kControlHandle, unsigned short usChannel);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    static const NiRTTI ms_RTTI;
protected:
    NiQuatTransform m_kTransformValue;
    unsigned int m_kTransCPHandle;
    unsigned int m_kRotCPHandle;
    unsigned int m_kScaleCPHandle;
};

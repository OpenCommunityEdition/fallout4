#pragma once
#include "gamebryo/corelibs/nianimation/niblendinterpolator.h"
#include "gamebryo/corelibs/nianimation/niquattransform.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"

class NiBlendAccumTransformInterpolator;
class NiCloningProcess;
class NiColorA;
class NiInterpolator;
class NiObject;
class NiObjectNET;
class NiPoint3;
class NiQuaternion;
class NiRTTI;
class NiStream;

class NiBlendAccumTransformInterpolator : public NiBlendInterpolator {
public:
    class AccumArrayItem {
    public:
        AccumArrayItem();
        void ClearValues();
        void LoadBinary(NiStream &kStream) {
            m_kLastValue.LoadBinary(kStream);
            m_kDeltaValue.LoadBinary(kStream);
            m_kRefFrame.LoadBinary(kStream);
        }
        void SaveBinary(NiStream &kStream) {
            m_kLastValue.SaveBinary(kStream);
            m_kDeltaValue.SaveBinary(kStream);
            m_kRefFrame.SaveBinary(kStream);
        }
        float m_fLastTime;
        NiQuatTransform m_kLastValue;
        NiQuatTransform m_kDeltaValue;
        NiMatrix3 m_kRefFrame;
    };
    virtual bool GetValue(NiQuatTransform &kValue) const;
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiBlendAccumTransformInterpolator *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
protected:
    NiBlendAccumTransformInterpolator();
public:
    NiBlendAccumTransformInterpolator(bool bManagerControlled, float fWeightThreshold, unsigned char ucArraySize);
    virtual ~NiBlendAccumTransformInterpolator();
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, NiQuaternion &kValue) { return NiInterpolator::Update(fTime, pkInterpTarget, kValue); }
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, NiColorA &kValue) { return NiInterpolator::Update(fTime, pkInterpTarget, kValue); }
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, NiPoint3 &kValue) { return NiInterpolator::Update(fTime, pkInterpTarget, kValue); }
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, float &kValue) { return NiInterpolator::Update(fTime, pkInterpTarget, kValue); }
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, bool &kValue) { return NiInterpolator::Update(fTime, pkInterpTarget, kValue); }
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, NiQuatTransform &kValue);
    virtual bool IsTransformValueSupported() const;
    virtual unsigned char AddInterpInfo(NiInterpolator *pkInterpolator, float fWeight, char cPriority, float fEaseSpinner);
    virtual void RemoveInterpInfo(unsigned char ucIndex);
    void ClearAccumulatedTransform();
    void SetAccumulatedTransform(const NiQuatTransform &kTransform);
protected:
    virtual bool InterpolatorIsCorrectType(NiInterpolator *pkInterpolator) const;
    bool StoreSingleValue(float fTime, NiObjectNET *pkInterpTarget, NiQuatTransform &kValue);
    bool BlendValues(float, NiObjectNET *, NiQuatTransform &);
    virtual bool ReallocateArrays();
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
protected:
#endif
    void CalculateSingleValue(float fTime, NiObjectNET *pkInterpTarget);
    void CalculateValue(unsigned char ucIndex, float fTime, NiObjectNET *pkInterpTarget);
public:
    static const NiRTTI ms_RTTI;
protected:
    NiQuatTransform m_kAccumulatedTransformValue;
    AccumArrayItem *m_pkAccumArray;
    bool m_bReset;
};

#include "gamebryo/corelibs/nianimation/niblendaccumtransforminterpolator.inl"

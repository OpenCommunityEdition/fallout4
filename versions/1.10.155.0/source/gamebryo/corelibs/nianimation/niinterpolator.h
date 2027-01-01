#pragma once
#include "gamebryo/corelibs/nimain/niobject.h"

class NiAVObjectPalette;
class NiBoolInterpolator;
class NiCloningProcess;
class NiColorA;
class NiInterpolator;
class NiObjectNET;
class NiPoint3;
class NiQuatTransform;
class NiQuaternion;
class NiRTTI;
class NiStream;

class NiInterpolator : public NiObject {
public:
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, bool &kValue);
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, float &kValue);
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, NiQuaternion &kValue);
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, NiPoint3 &kValue);
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, NiColorA &kValue);
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, NiQuatTransform &kValue);
    virtual bool IsBoolValueSupported() const;
    virtual bool IsFloatValueSupported() const;
    virtual bool IsQuaternionValueSupported() const;
    virtual bool IsPoint3ValueSupported() const;
    virtual bool IsColorAValueSupported() const;
    virtual bool IsTransformValueSupported() const;
    virtual void Collapse();
    virtual void GuaranteeTimeRange(float fStartTime, float fEndTime);
    virtual NiInterpolator *GetSequenceInterpolator(float aStartTime, float aEndTime);
    virtual bool ResolveDependencies(NiAVObjectPalette *pkPalette);
    virtual bool SetUpDependencies();
    virtual bool AlwaysUpdate() const;
    virtual NiBoolInterpolator *IsNiBoolInterpolator() { return 0; }
private:
    virtual void GetActiveTimeRangeImpl(float &, float &) const = 0;
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    void CopyMembers(NiInterpolator *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    virtual ~NiInterpolator();
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    void ForceNextUpdate();
    void GetActiveTimeRange(float &arBeginTime, float &arEndTime, bool aZeroRangeOnError) const;
protected:
    NiInterpolator();
    bool TimeHasChanged(float fTime) { return fTime != m_fLastTime; }
public:
    static const NiRTTI ms_RTTI;
    static const unsigned char INVALID_BOOL;
    static const float INVALID_FLOAT;
    static const NiQuaternion INVALID_QUATERNION;
    static const NiPoint3 INVALID_POINT3;
    static const NiColorA INVALID_COLORA;
protected:
    float m_fLastTime;
};

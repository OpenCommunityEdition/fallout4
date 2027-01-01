#pragma once
#include "gamebryo/corelibs/nianimation/niboolinterpolator.h"

class NiBoolData;
class NiBoolTimelineInterpolator;
class NiCloningProcess;
class NiColorA;
class NiObject;
class NiObjectNET;
class NiPoint3;
class NiQuatTransform;
class NiQuaternion;
class NiRTTI;
class NiStream;

class NiBoolTimelineInterpolator : public NiBoolInterpolator {
public:
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(NiBoolTimelineInterpolator * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
    NiBoolTimelineInterpolator(bool pkBoolData);
    NiBoolTimelineInterpolator(NiBoolData * pkBoolData);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, NiQuatTransform & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, NiColorA & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, NiPoint3 & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, NiQuaternion & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, float & kValue);
    virtual bool Update(float fTime, NiObjectNET * pkInterpTarget, bool & kValue);
    static const NiRTTI ms_RTTI;
protected:
    unsigned int m_uiPreviousIdx;  // 0x30
    bool m_bPreviousValue;  // 0x34
};

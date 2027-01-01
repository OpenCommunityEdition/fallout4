#pragma once
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

class NiAVObject;
class NiCloningProcess;
class NiObject;
class NiPSysFieldModifier;
class NiRTTI;
class NiStream;

class NiPSysFieldModifier : public NiPSysModifier {
public:
    virtual const NiRTTI * GetRTTI() const;
    void CopyMembers(NiPSysFieldModifier * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
protected:
    NiPSysFieldModifier();
public:
    NiPSysFieldModifier(const char * pcName, NiAVObject * pkFieldObj, float fMagnitude, float fAttenuation, bool bUseMaxDistance, float fMaxDistance);
    NiAVObject * GetFieldObj() const;
    void SetFieldObj(NiAVObject *);
    float GetMagnitude() const;
    void SetMagnitude(float fMagnitude);
    float GetAttenuation() const;
    void SetAttenuation(float fAttenuation);
    bool GetUseMaxDistance() const;
    void SetUseMaxDistance(bool);
    float GetMaxDistance() const;
    void SetMaxDistance(float fMaxDistance);
    virtual void ProcessClone(NiCloningProcess & kCloning);
    static const NiRTTI ms_RTTI;
protected:
    NiAVObject * m_pkFieldObj;  // 0x30
    float m_fMagnitude;  // 0x38
    float m_fAttenuation;  // 0x3c
    bool m_bUseMaxDistance;  // 0x40
    float m_fMaxDistance;  // 0x44
    float m_fMaxDistanceSqr;  // 0x48
};

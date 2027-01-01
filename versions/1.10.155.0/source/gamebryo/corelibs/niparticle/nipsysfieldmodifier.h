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
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    void CopyMembers(NiPSysFieldModifier *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
protected:
    NiPSysFieldModifier();
public:
    NiPSysFieldModifier(const char *pcName, NiAVObject *pkFieldObj, float fMagnitude, float fAttenuation, bool bUseMaxDistance, float fMaxDistance);
    NiAVObject *GetFieldObj() const;
    void SetFieldObj(NiAVObject *);
    float GetMagnitude() const { return m_fMagnitude; }
    void SetMagnitude(float fMagnitude) { m_fMagnitude = fMagnitude; }
    float GetAttenuation() const { return m_fAttenuation; }
    void SetAttenuation(float fAttenuation) { m_fAttenuation = fAttenuation; }
    bool GetUseMaxDistance() const;
    void SetUseMaxDistance(bool);
    float GetMaxDistance() const { return m_fMaxDistance; }
    void SetMaxDistance(float fMaxDistance) {
        m_fMaxDistance = fMaxDistance;
        m_fMaxDistanceSqr = fMaxDistance * fMaxDistance;
    }
    virtual void ProcessClone(NiCloningProcess &kCloning);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    static const NiRTTI ms_RTTI;
protected:
    NiAVObject *m_pkFieldObj;
    float m_fMagnitude;
    float m_fAttenuation;
    bool m_bUseMaxDistance;
    float m_fMaxDistance;
    float m_fMaxDistanceSqr;
};

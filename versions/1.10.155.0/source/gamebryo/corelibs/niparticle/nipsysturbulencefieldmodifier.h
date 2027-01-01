#pragma once
#include "gamebryo/corelibs/niparticle/nipsysfieldmodifier.h"

class NiAVObject;
class NiCloningProcess;
class NiColorA;
class NiObject;
class NiPSysData;
class NiPSysTurbulenceFieldModifier;
class NiPoint3;
class NiRTTI;
class NiStream;

class NiPSysTurbulenceFieldModifier : public NiPSysFieldModifier {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiPSysTurbulenceFieldModifier *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
protected:
    NiPSysTurbulenceFieldModifier();
public:
    NiPSysTurbulenceFieldModifier(const char *pcName, NiAVObject *pkFieldObj, float fMagnitude, float fAttenuation, bool bUseMaxDistance, float fMaxDistance, float fFrequency);
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
    const float GetFrequency() const;
    void SetFrequency(float fFrequency) {
        m_fFrequency = fFrequency;
        if (fFrequency < 0.0001f)
            m_fFrequencyUpdateTime = 10000.0f;
        else
            m_fFrequencyUpdateTime = 1.0f / fFrequency;
    }
    virtual void ProcessClone(NiCloningProcess &kCloning);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
protected:
    void UpateNoAttenuationNoDistance(float, NiPSysData *);
    void UpateNoAttenuation(float, NiPSysData *, const NiPoint3 *);
public:
    static const NiRTTI ms_RTTI;
protected:
    float m_fFrequency;
    float m_fFrequencyUpdateTime;
    float m_fLastUpdateTime;
};

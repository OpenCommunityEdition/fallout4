#pragma once
#include "gamebryo/corelibs/niparticle/nipsysfieldmodifier.h"

class NiAVObject;
class NiCloningProcess;
class NiColorA;
class NiObject;
class NiPSysData;
class NiPSysRadialFieldModifier;
class NiPoint3;
class NiRTTI;
class NiStream;

class NiPSysRadialFieldModifier : public NiPSysFieldModifier {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiPSysRadialFieldModifier *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
protected:
    NiPSysRadialFieldModifier();
public:
    NiPSysRadialFieldModifier(const char *pcName, NiAVObject *pkFieldObj, float fMagnitude, float fAttenuation, bool bUseMaxDistance, float fMaxDistance, float fRadialType);
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
    float GetRadialType() const;
    void SetRadialType(float fRadialType);
    virtual void ProcessClone(NiCloningProcess &kCloning);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
protected:
    void UpdateNoAttenuationNoDirNoDist(float fTime, NiPSysData *pkData, NiPoint3 *apVerts);
public:
    static const NiRTTI ms_RTTI;
protected:
    float m_fRadialType;
};

#include "gamebryo/corelibs/niparticle/nipsysradialfieldmodifier.inl"

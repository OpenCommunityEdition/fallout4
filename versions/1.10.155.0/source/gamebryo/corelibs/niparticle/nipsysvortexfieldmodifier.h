#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/niparticle/nipsysfieldmodifier.h"

class NiAVObject;
class NiCloningProcess;
class NiColorA;
class NiObject;
class NiPSysData;
class NiPSysVortexFieldModifier;
class NiRTTI;
class NiStream;

class NiPSysVortexFieldModifier : public NiPSysFieldModifier {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiPSysVortexFieldModifier *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
protected:
    NiPSysVortexFieldModifier();
public:
    NiPSysVortexFieldModifier(const char *pcName, NiAVObject *pkFieldObj, float fMagnitude, float fAttenuation, bool bUseMaxDistance, float fMaxDistance, NiPoint3 kDirection);
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
    const NiPoint3 &GetDirection() const;
    void SetDirection(const NiPoint3 &);
    virtual void ProcessClone(NiCloningProcess &kCloning);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
protected:
    NiPoint3 VortexDirection(NiPoint3 &kVortexPos, NiPoint3 &kDirection, NiPoint3 &kParticle);
    void UpdateNoAttenuation(float fTime, NiPSysData *pkData, const NiPoint3 *apVerts);
    void UpdateNoAttenuationNoDist(float fTime, NiPSysData *pkData, const NiPoint3 *apVerts);
public:
    static const NiRTTI ms_RTTI;
protected:
    NiPoint3 m_kDirection;
};

#include "gamebryo/corelibs/niparticle/nipsysvortexfieldmodifier.inl"

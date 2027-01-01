#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/niparticle/nipsysfieldmodifier.h"

class NiAVObject;
class NiCloningProcess;
class NiColorA;
class NiObject;
class NiPSysData;
class NiPSysGravityFieldModifier;
class NiRTTI;
class NiStream;

class NiPSysGravityFieldModifier : public NiPSysFieldModifier {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiPSysGravityFieldModifier *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
protected:
    NiPSysGravityFieldModifier();
public:
    NiPSysGravityFieldModifier(const char *pcName, NiAVObject *pkFieldObj, float fMagnitude, float fAttenuation, bool bUseMaxDistance, float fMaxDistance, NiPoint3 kDirection);
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
    const NiPoint3 &GetDirection() const;
    void SetDirection(const NiPoint3 &kDirection);
    virtual void ProcessClone(NiCloningProcess &kCloning);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
protected:
    void UpdateNoAttenuationNoDist(float fTime, NiPSysData *pkData);
    void UpdateNoAttenuationNoDirNoDist(float, NiPSysData *);
public:
    static const NiRTTI ms_RTTI;
protected:
    NiPoint3 m_kDirection;
    NiPoint3 m_kUnitDirection;
};

#include "gamebryo/corelibs/niparticle/nipsysgravityfieldmodifier.inl"

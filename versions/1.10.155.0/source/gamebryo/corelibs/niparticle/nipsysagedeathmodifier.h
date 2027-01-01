#pragma once
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

class NiCloningProcess;
class NiColorA;
class NiObject;
class NiPSysAgeDeathModifier;
class NiPSysData;
class NiPSysSpawnModifier;
class NiPoint3;
class NiRTTI;
class NiStream;

class NiPSysAgeDeathModifier : public NiPSysModifier {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiPSysAgeDeathModifier *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
protected:
    NiPSysAgeDeathModifier();
public:
    NiPSysAgeDeathModifier(const char *pcName, bool bSpawnOnDeath, NiPSysSpawnModifier *pkSpawnModifier);
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
    bool GetSpawnOnDeath() const;
    void SetSpawnOnDeath(bool);
    NiPSysSpawnModifier *GetSpawnModifier() const;
    void SetSpawnModifier(NiPSysSpawnModifier *);
    virtual void ProcessClone(NiCloningProcess &kCloning);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    static const NiRTTI ms_RTTI;
protected:
    bool m_bSpawnOnDeath;
    NiPSysSpawnModifier *m_pkSpawnModifier;
};

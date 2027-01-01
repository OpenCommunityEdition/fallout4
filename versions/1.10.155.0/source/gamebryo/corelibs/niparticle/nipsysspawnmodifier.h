#pragma once
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

class NiCloningProcess;
class NiColorA;
class NiObject;
class NiPSysData;
class NiPSysSpawnModifier;
class NiParticleSystem;
class NiPoint3;
class NiRTTI;
class NiStream;

class NiPSysSpawnModifier : public NiPSysModifier {
public:
    virtual void SpawnParticles(float fCurrentTime, float fSpawnTime, unsigned short usOldIndex, NiParticleSystem *pkOldPSystem, const NiPoint3 *apOldPositions, const NiColorA *apOldColors);
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiPSysSpawnModifier *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
protected:
    NiPSysSpawnModifier();
public:
    NiPSysSpawnModifier(const char *pcName, unsigned short usNumSpawnGenerations, float fPercentageSpawned, unsigned short usMinNumToSpawn, unsigned short usMaxNumToSpawn, float fSpawnSpeedChaos, float fSpawnDirChaos, float fLifeSpan, float fLifeSpanVar);
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    unsigned short GetNumSpawnGenerations() const;
    void SetNumSpawnGenerations(unsigned short);
    float GetPercentageSpawned() const;
    void SetPercentageSpawned(float);
    unsigned short GetMinNumToSpawn() const;
    void SetMinNumToSpawn(unsigned short);
    unsigned short GetMaxNumToSpawn() const;
    void SetMaxNumToSpawn(unsigned short);
    float GetSpawnSpeedChaos() const;
    void SetSpawnSpeedChaos(float);
    float GetSpawnDirChaos() const;
    void SetSpawnDirChaos(float);
    float GetLifeSpan() const;
    void SetLifeSpan(float);
    float GetLifeSpanVar() const;
    void SetLifeSpanVar(float);
    static const NiRTTI ms_RTTI;
protected:
    unsigned short m_usNumSpawnGenerations;
    float m_fPercentageSpawned;
    unsigned short m_usMinNumToSpawn;
    unsigned short m_usMaxNumToSpawn;
    float m_fSpawnSpeedChaos;
    float m_fSpawnDirChaos;
    float m_fLifeSpan;
    float m_fLifeSpanVar;
};

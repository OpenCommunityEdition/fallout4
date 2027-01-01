#pragma once
#include "gamebryo/corelibs/niparticle/nipsysemitterctlr.h"

class BSMasterParticleSystem;
class BSPSysMultiTargetEmitterCtlr;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class NiUpdateData;

class BSPSysMultiTargetEmitterCtlr : public NiPSysEmitterCtlr {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(BSPSysMultiTargetEmitterCtlr *pDest, NiCloningProcess &arCloneData);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    static NiObject *CreateObject();
protected:
    BSPSysMultiTargetEmitterCtlr();
public:
    BSPSysMultiTargetEmitterCtlr(const char *pcModifierName, BSMasterParticleSystem *apMasterParticleSystem, unsigned short ausMaxFullEmitters);
    virtual ~BSPSysMultiTargetEmitterCtlr();
    virtual void ProcessClone(NiCloningProcess &kCloning);
    virtual void Update(NiUpdateData &UpdateData);
    void SetMasterParticleSystem(BSMasterParticleSystem * apMasterParticleSystem) { pMasterParticleSystem = apMasterParticleSystem; }
    BSMasterParticleSystem * GetMasterParticleSystem() { return pMasterParticleSystem; }
    static void SetMaxParticlesPerEmitter(unsigned short asValue) { usMaxParticlesPerEmitterS = asValue; }
    static unsigned short QMaxParticlesPerEmitterS();
    unsigned int QMaxEmitters() const { return usMaxFullEmitters; }
protected:
    void EmitParticles(float afTime, float afCurTime, float afLastTime, float afEmitStart, float afEmitStop, float afBirthRate);
public:
    static const NiRTTI ms_RTTI;
protected:
    static unsigned short usMaxParticlesPerEmitterS;
    BSMasterParticleSystem *pMasterParticleSystem;
    unsigned short usMaxFullEmitters;
};

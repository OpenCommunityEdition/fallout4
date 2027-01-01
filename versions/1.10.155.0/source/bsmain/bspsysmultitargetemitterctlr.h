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
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(BSPSysMultiTargetEmitterCtlr * pDest, NiCloningProcess & arCloneData);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
protected:
    BSPSysMultiTargetEmitterCtlr();
public:
    BSPSysMultiTargetEmitterCtlr(const char * pcModifierName, BSMasterParticleSystem * apMasterParticleSystem, unsigned short ausMaxFullEmitters);
    virtual ~BSPSysMultiTargetEmitterCtlr();
    virtual void ProcessClone(NiCloningProcess & kCloning);
    virtual void Update(NiUpdateData & UpdateData);
    void SetMasterParticleSystem(BSMasterParticleSystem * apMasterParticleSystem);
    BSMasterParticleSystem * GetMasterParticleSystem();
    static void SetMaxParticlesPerEmitter(unsigned short asValue);
    static unsigned short QMaxParticlesPerEmitterS();
    unsigned int QMaxEmitters() const;
protected:
    void EmitParticles(float afTime, float afCurTime, float afLastTime, float afEmitStart, float afEmitStop, float afBirthRate);
public:
    static const NiRTTI ms_RTTI;
protected:
    static unsigned short usMaxParticlesPerEmitterS;
    BSMasterParticleSystem * pMasterParticleSystem;  // 0x80
    unsigned short usMaxFullEmitters;  // 0x88
};

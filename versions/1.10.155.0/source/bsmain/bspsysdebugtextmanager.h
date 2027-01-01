#pragma once
#include "gamebryo/corelibs/nimain/nitarray.h"

class BSPSysDebugTextManager;
class NiParticleSystem;

class BSPSysDebugTextManager {
public:
    class DebugInfo {
    public:
        unsigned int uiParticleSystemCount;
        unsigned int uiModifierCount;
        unsigned int uiActiveParticleCount;
        unsigned int uiMaxParticleCount;
    };
    typedef NiTPrimitiveArray<NiParticleSystem *> PSysListT;
    BSPSysDebugTextManager();
    ~BSPSysDebugTextManager();
    static void Initialize();
    static void Shutdown();
    static BSPSysDebugTextManager *GetManager() { return pInstance; }
    void RegisterParticleSystem(NiParticleSystem *);
    void ClearActiveParticleSystems();
    void GetDebugInfo(BSPSysDebugTextManager::DebugInfo &apInfo);
protected:
    static BSPSysDebugTextManager *pInstance;
    NiTPrimitiveArray<NiParticleSystem *> ActiveParticleSystems;
};

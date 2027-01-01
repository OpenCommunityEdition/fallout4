#pragma once
#include "gamebryo/corelibs/nimain/nitarray.h"

class BSPSysDebugTextManager;
class NiParticleSystem;

class BSPSysDebugTextManager {
public:
    class DebugInfo {
    public:
        unsigned int uiParticleSystemCount;  // 0x0
        unsigned int uiModifierCount;  // 0x4
        unsigned int uiActiveParticleCount;  // 0x8
        unsigned int uiMaxParticleCount;  // 0xc
    };
    typedef NiTPrimitiveArray<NiParticleSystem *> PSysListT;
    BSPSysDebugTextManager();
    ~BSPSysDebugTextManager();
    static void Initialize();
    static void Shutdown();
    static BSPSysDebugTextManager * GetManager();
    void RegisterParticleSystem(NiParticleSystem *);
    void ClearActiveParticleSystems();
    void GetDebugInfo(BSPSysDebugTextManager::DebugInfo & apInfo);
protected:
    static BSPSysDebugTextManager * pInstance;
    NiTPrimitiveArray<NiParticleSystem *> ActiveParticleSystems;  // 0x0
};

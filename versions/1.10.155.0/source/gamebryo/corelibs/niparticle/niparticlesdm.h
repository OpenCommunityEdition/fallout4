#pragma once

class NiParticleSDM {
public:
    NiParticleSDM();
    static void Init();
    static void Shutdown();
protected:
    static bool ms_bInitialized;
};

#pragma once

class NiCollisionSDM {
public:
    NiCollisionSDM();
    static void Init();
    static void Shutdown();
protected:
    static bool ms_bInitialized;
};

#pragma once

class NiMainSDM {
public:
    NiMainSDM();
    static void Init();
    static void Shutdown();
protected:
    static bool ms_bInitialized;
};

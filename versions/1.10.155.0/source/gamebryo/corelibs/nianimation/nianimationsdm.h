#pragma once

class NiAnimationSDM {
public:
    NiAnimationSDM();
    static void Init();
    static void Shutdown();
protected:
    static bool ms_bInitialized;
};

#pragma once

class NiSystemSDM {
public:
    NiSystemSDM();
    static void Init();
    static void Shutdown();
protected:
    static bool ms_bInitialized;
};

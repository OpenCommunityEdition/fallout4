#pragma once

class NiSystemDesc;

class NiSystemDesc {
public:
    enum PlatformID {
        NI_WIN32,
        NI_XENON,
        NI_PS3,
        NI_DURANGO,
        NI_ORBIS,
        NI_NUM_PLATFORM_IDS,
    };
    static const NiSystemDesc &GetSystemDesc() { return *ms_pkSystemDesc; }
    bool IsLittleEndian() const { return true; }
    unsigned int GetLogicalProcessorCount() const;
    PlatformID GetPlatformID() const;
    float GetPerformanceCounterHz() const;
    static void InitSystemDesc();
    static void ShutdownSystemDesc();
protected:
    NiSystemDesc(const NiSystemDesc &);
    NiSystemDesc();
    static NiSystemDesc *ms_pkSystemDesc;
    unsigned int m_uiNumLogicalProcessors;
    float m_fPCCyclesPerSecond;
};

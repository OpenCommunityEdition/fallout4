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
    static const NiSystemDesc & GetSystemDesc();
    bool IsLittleEndian() const;
    unsigned int GetLogicalProcessorCount() const;
    NiSystemDesc::PlatformID GetPlatformID() const;
    float GetPerformanceCounterHz() const;
    static void InitSystemDesc();
    static void ShutdownSystemDesc();
protected:
    NiSystemDesc(const NiSystemDesc &);
    NiSystemDesc();
    static NiSystemDesc * ms_pkSystemDesc;
    unsigned int m_uiNumLogicalProcessors;  // 0x0
    float m_fPCCyclesPerSecond;  // 0x4
};

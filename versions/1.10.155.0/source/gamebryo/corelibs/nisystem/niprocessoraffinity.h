#pragma once

class NiProcessorAffinity {
public:
    enum Processor {
        PROCESSOR_0 = 1,
        PROCESSOR_1,
        PROCESSOR_2 = 4,
        PROCESSOR_3 = 8,
        PROCESSOR_4 = 16,
        PROCESSOR_5 = 32,
        PROCESSOR_6 = 64,
        PROCESSOR_7 = 128,
        PROCESSOR_8 = 256,
        PROCESSOR_9 = 512,
        PROCESSOR_10 = 0x400,
        PROCESSOR_11 = 0x800,
        PROCESSOR_12 = 0x1000,
        PROCESSOR_13 = 0x2000,
        PROCESSOR_14 = 0x4000,
        PROCESSOR_15 = 0x8000,
        PROCESSOR_16 = 0x10000,
        PROCESSOR_17 = 0x20000,
        PROCESSOR_18 = 0x40000,
        PROCESSOR_19 = 0x80000,
        PROCESSOR_20 = 0x100000,
        PROCESSOR_21 = 0x200000,
        PROCESSOR_22 = 0x400000,
        PROCESSOR_23 = 0x800000,
        PROCESSOR_24 = 0x1000000,
        PROCESSOR_25 = 0x2000000,
        PROCESSOR_26 = 0x4000000,
        PROCESSOR_27 = 0x8000000,
        PROCESSOR_28 = 0x10000000,
        PROCESSOR_29 = 0x20000000,
        PROCESSOR_30 = 0x40000000,
        PROCESSOR_31 = -2147483648,
        PROCESSOR_XENON_CORE_0_THREAD_0 = 1,
        PROCESSOR_XENON_CORE_0_THREAD_1,
        PROCESSOR_XENON_CORE_1_THREAD_0 = 4,
        PROCESSOR_XENON_CORE_1_THREAD_1 = 8,
        PROCESSOR_XENON_CORE_2_THREAD_0 = 16,
        PROCESSOR_XENON_CORE_2_THREAD_1 = 32,
        PROCESSOR_XENON_CORE_0 = 3,
        PROCESSOR_XENON_CORE_1 = 12,
        PROCESSOR_XENON_CORE_2 = 48,
        PROCESSOR_DONT_CARE = -1,
    };
    NiProcessorAffinity(NiProcessorAffinity::Processor, unsigned int);
    NiProcessorAffinity();
    unsigned int GetAffinityMask() const;
    void SetAffinityMask(unsigned int);
    NiProcessorAffinity::Processor GetIdealProcessor() const;
    void SetIdealProcessor(NiProcessorAffinity::Processor);
private:
    NiProcessorAffinity::Processor m_eIdealProcessor;  // 0x0
    unsigned int m_uiAffinityMask;  // 0x4
};

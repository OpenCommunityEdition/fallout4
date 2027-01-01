#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/object/hksingleton.h"

class hkHardwareInfo;

class hkHardwareInfo : public hkReferencedObject, public hkSingleton<hkHardwareInfo> {
public:
    enum CpuFeature {
        CMPXCHG8,
        CMPXCHG16B,
        CMOV,
        CLFLUSH,
        PCLMULDQ,
        MOVBE,
        POPCNT,
        LZCNT,
        F16C,
        FMA,
        AES,
        MMX,
        AVX,
        AVX2,
        SSE,
        SSE2,
        SSE3,
        SSSE3,
        SSE41,
        SSE42,
        FP16C,
        BMI1,
        BMI2,
        DUMMY,
        NUM_CPU_FEATURES,
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkHardwareInfo);
    hkHardwareInfo();
    static bool hasFeatureSet(CpuFeature f0, CpuFeature f1 = DUMMY, CpuFeature f2 = DUMMY, CpuFeature f3 = DUMMY) {
        const unsigned int mask = (1 << f0) | (1 << f1) | (1 << f2) | (1 << f3);
        return (hkSingleton<hkHardwareInfo>::s_instance->m_cpuFeatures & mask) == mask;
    }
    static int getNumHardwareThreads() { return hkSingleton<hkHardwareInfo>::s_instance->m_numHardwareThreads; }
    static int calcNumHardwareThreads();
protected:
    int m_numHardwareThreads;
    unsigned int m_cpuFeatures;
};

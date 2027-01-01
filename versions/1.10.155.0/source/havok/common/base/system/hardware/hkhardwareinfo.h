#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/object/hksingleton.h"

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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkHardwareInfo();
    static bool hasFeatureSet(hkHardwareInfo::CpuFeature f0, hkHardwareInfo::CpuFeature f1, hkHardwareInfo::CpuFeature f2, hkHardwareInfo::CpuFeature f3);
    static int getNumHardwareThreads();
    static int calcNumHardwareThreads();
protected:
    int m_numHardwareThreads;  // 0x10
    unsigned int m_cpuFeatures;  // 0x14
};

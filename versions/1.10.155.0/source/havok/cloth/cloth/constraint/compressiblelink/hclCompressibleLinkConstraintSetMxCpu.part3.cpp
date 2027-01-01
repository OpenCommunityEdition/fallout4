#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>

// @f4 0x141f817e0
// hclCompressibleLinkConstraintSetMx::apply   hclcompressiblelinkconstraintsetmxcpu.cpp:45
namespace f4m_141f817f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMonitorStream_m_instance;
extern const char DAT_142c630d0[];

class hkVector4f {
public:
    __m128 m_quad;
};

class hkSimdFloat32 {
public:
    __m128 m_real;

    static hkSimdFloat32 fromFloat(float x) {
        hkSimdFloat32 r;
        r.m_real = _mm_set1_ps(x);
        return r;
    }
};

struct hkMonitorStream {
    struct TimerCommand {
        const char* m_commandAndMonitor;
        uint32_t m_time0;
        uint32_t m_pad;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    bool m_isBufferAllocatedOnTheHeap;

    static hkMonitorStream& getInstance() {
        return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    }
};

template <class T>
struct hclMxBatchReaderCpu {};

class hclClothInstance;

class hclSimClothInstance {
public:
    uint8_t pad00[0x18];
    hkVector4f* m_particlePositionsData;
};

class hclCompressibleLinkConstraintSetMx {
public:
    struct Batch {};

    virtual ~hclCompressibleLinkConstraintSetMx();
    virtual void apply(hclSimClothInstance* simClothInstance, hclClothInstance const* clothInstance, int index, float constraintStiffness, bool preserveVelocity) const;

private:
    template <class BatchReader>
    void _solveBatches(hkVector4f* particlePositions, const hkSimdFloat32& stiffness) const;
    void _solveSingles(hkVector4f* particlePositions, const hkSimdFloat32& stiffness) const;
};

// src: PC_PDB_2019 0x141f817f0
void hclCompressibleLinkConstraintSetMx::apply(
    hclSimClothInstance* simClothInstance,
    hclClothInstance const* clothInstance,
    int index,
    float constraintStiffness,
    bool preserveVelocity) const
{
    (void)clothInstance;
    (void)index;
    (void)preserveVelocity;

    if (constraintStiffness > 0.0f) {
        hkVector4f* positions = simClothInstance->m_particlePositionsData;
        hkMonitorStream& stream = hkMonitorStream::getInstance();
        if (stream.m_end < stream.m_capacityMinus16) {
            hkMonitorStream::TimerCommand* cmd = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
            cmd->m_commandAndMonitor = "TtCompressible Links MX";
            cmd->m_time0 = static_cast<uint32_t>(__rdtsc());
            stream.m_end = reinterpret_cast<char*>(cmd + 1);
        }

        _solveBatches<hclMxBatchReaderCpu<Batch> >(positions, hkSimdFloat32::fromFloat(constraintStiffness));
        _solveSingles(positions, hkSimdFloat32::fromFloat(constraintStiffness));

        if (stream.m_end < stream.m_capacityMinus16) {
            hkMonitorStream::TimerCommand* cmd = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
            cmd->m_commandAndMonitor = DAT_142c630d0;
            cmd->m_time0 = static_cast<uint32_t>(__rdtsc());
            stream.m_end = reinterpret_cast<char*>(cmd + 1);
        }
    }
}
}   // namespace f4m_141f817f0

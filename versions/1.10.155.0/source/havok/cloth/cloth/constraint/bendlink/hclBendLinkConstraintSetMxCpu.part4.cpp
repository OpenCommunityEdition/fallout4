#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141f79c20
// hclBendLinkConstraintSetMx::hclBendLinkConstraintSetMx   hclbendlinkconstraintsetmxcpu.cpp:30
namespace f4m_141f79c30 {
template <class T>
struct hkArray {
    __forceinline hkArray() : data(0), size(0), capacityAndFlags(0x80000000) {}

    T* data;
    int32_t size;
    int32_t capacityAndFlags;
};

class __declspec(novtable) hclConstraintSet {
public:
    __forceinline explicit hclConstraintSet(uint32_t type) {
        hclConstraintSet_ctor(type);
    }
    virtual ~hclConstraintSet();

    void hclConstraintSet_ctor(uint32_t type);

    uint8_t unk08[0x18];
};

class hclBendLinkConstraintSetMx : public hclConstraintSet {
public:
    __forceinline hclBendLinkConstraintSetMx() : hclConstraintSet(0xe) {}
    virtual ~hclBendLinkConstraintSetMx();

    hclBendLinkConstraintSetMx* hclBendLinkConstraintSetMx_ctor();

    hkArray<void*> batches;
    hkArray<void*> singles;
};

// Constructs the constraint set in place.
hclBendLinkConstraintSetMx* hclBendLinkConstraintSetMx::hclBendLinkConstraintSetMx_ctor() {
    this->hclBendLinkConstraintSetMx::hclBendLinkConstraintSetMx();
    return this;
}
}   // namespace f4m_141f79c30

// @f4 0x141f79c70
// hclBendLinkConstraintSetMx::spuSupported   hclbendlinkconstraintsetmxcpu.cpp:34
namespace f4m_141f79c80 {
unsigned char* hclBendLinkConstraintSetMx_spuSupported(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace f4m_141f79c80

// @f4 0x141f79c80
// hclBendLinkConstraintSetMx::spuElfsSupported   hclbendlinkconstraintsetmxcpu.cpp:39
namespace f4m_141f79c90 {
class hclBendLinkConstraintSetMx;

unsigned int hclBendLinkConstraintSetMx_spuElfsSupported(const hclBendLinkConstraintSetMx*)
{
    return 0x1u;
}
}   // namespace f4m_141f79c90

// @f4 0x141f79c90
// hclBendLinkConstraintSetMx::apply   hclbendlinkconstraintsetmxcpu.cpp:45
namespace f4m_141f79ca0 {
extern "C" {
    __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
    extern unsigned long hkMonitorStream_m_instance;
    extern const char DAT_142c630d0[];
}

struct hkMonitorStream {
    struct Command {
        const char* m_commandAndMonitor;
    };
    struct TimerCommand : Command {
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;

    static hkMonitorStream& getInstance() {
        return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    }

    bool memoryAvailable() const {
        return m_end < m_capacityMinus16;
    }

    void timerBegin(const char* name) {
        if (memoryAvailable()) {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end);
            h->m_commandAndMonitor = name;
            h->m_time0 = static_cast<hkUint32>(__rdtsc());
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }

    void timerEnd() {
        if (memoryAvailable()) {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end);
            h->m_commandAndMonitor = DAT_142c630d0;
            h->m_time0 = static_cast<hkUint32>(__rdtsc());
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }
};

template <class T>
struct hclMxBatchReaderCpu {};

class hclClothInstance;

class hclSimClothInstance {
public:
    uint8_t pad00[0x18];
    hkVector4f* m_particlePositions;
};

class hclBendLinkConstraintSetMx {
public:
    struct Batch {};
    struct Single {};

    virtual void apply(hclSimClothInstance* simClothInstance, hclClothInstance const* clothInstance, int index, float constraintStiffness, bool preserveVelocity) const;

private:
    template <class T>
    void _solveBatches(hkVector4f* positions, hkSimdFloat32 const& stiffness) const;
    void _solveSingles(hkVector4f* positions, hkSimdFloat32 const& stiffness) const;
};

// src: PC_PDB_2019 0x141f79ca0
void hclBendLinkConstraintSetMx::apply(hclSimClothInstance* simClothInstance, hclClothInstance const* clothInstance, int index, float constraintStiffness, bool preserveVelocity) const {
    (void)clothInstance;
    (void)index;
    (void)preserveVelocity;

    if (constraintStiffness > 0.0f) {
        hkVector4f* positions = simClothInstance->m_particlePositions;
        hkMonitorStream& stream = hkMonitorStream::getInstance();
        stream.timerBegin("TtBend Links MX");

        __m128 s = _mm_set1_ps(constraintStiffness);
        {
            hkSimdFloat32 stiffness;
            stiffness.m_real = s;
            _solveBatches<hclMxBatchReaderCpu<Batch> >(positions, stiffness);
        }
        {
            hkSimdFloat32 stiffness;
            stiffness.m_real = s;
            _solveSingles(positions, stiffness);
        }

        stream.timerEnd();
    }
}
}   // namespace f4m_141f79ca0

// @f4 0x141f7a6c0
// hkMxVectorf<4>::scatter<16>   hkmxvectorf.inl:1090
namespace f4m_141f7a6d0 {
class hkVector4f {
public:
    __m128 m_quad;
};

template <int N>
class hkMxVectorfStorage {
public:
    hkVector4f m_vec[N];
};

template <int N>
class hkMxVectorf {
public:
    hkMxVectorfStorage<N> m_vec;

    template <int I>
    void scatter(hkVector4f* base, unsigned short const* indices) const;
};

// src: PC_PDB_2019 0x141f7a6d0
template <>
template <>
void hkMxVectorf<4>::scatter<16>(hkVector4f* base, unsigned short const* indices) const
{
    __m128* d3 = reinterpret_cast<__m128*>(reinterpret_cast<char*>(base) + (unsigned(indices[3]) << 4));
    __m128* d2 = reinterpret_cast<__m128*>(reinterpret_cast<char*>(base) + (unsigned(indices[2]) << 4));
    __m128* d1 = reinterpret_cast<__m128*>(reinterpret_cast<char*>(base) + (unsigned(indices[1]) << 4));
    __m128* d0 = reinterpret_cast<__m128*>(reinterpret_cast<char*>(base) + (unsigned(indices[0]) << 4));
    *d0 = m_vec.m_vec[0].m_quad;
    *d1 = m_vec.m_vec[1].m_quad;
    *d2 = m_vec.m_vec[2].m_quad;
    *d3 = m_vec.m_vec[3].m_quad;
}
}   // namespace f4m_141f7a6d0

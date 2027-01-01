#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141f798d0
// hclBendLinkConstraintSet::apply   hclbendlinkconstraintset.cpp:119
namespace f4m_141f798e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t   hkMonitorStream_m_instance;   // TLS slot of the thread's monitor stream
extern const char DAT_142c630d0[]; // "Et" (end timer)
extern const char DAT_142ea7570[];         // "TtSolve Bend Links"

// src: Havok (hkMonitorStream: current write position at 0x08, end at 0x18)
struct hkMonitorStream_141f798e0
{
    uint64_t unk00;
    char*    current; // 0x08
    uint64_t unk10;
    char*    end;     // 0x18

    // HK_TIMER_BEGIN / HK_TIMER_END: writes a named timer marker with the low 32 bits of the time stamp.
    void Marker(const char* name)
    {
        if (current < end)
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(current);
            h->command = name;
            h->setTime();
            current = reinterpret_cast<char*>(h + 1);
        }
    }

    // src: Havok (hkMonitorStream::TimerCommand)
    struct TimerCommand
    {
        void setTime() { ticks = (uint32_t)__rdtsc(); }

        const char* command; // 0x00
        uint32_t    ticks;   // 0x08
        uint32_t    unk0C;
    };
};

struct FUN_141f798e0_Setup
{
    uint8_t unk00[0x38];
    void*   links; // 0x38
};

// src: Havok (hclSimulateOperator-style input: setup at 0x10, buffers at 0x18)
struct FUN_141f798e0_Input
{
    uint8_t              unk00[0x10];
    FUN_141f798e0_Setup* setup;   // 0x10
    void*                buffers; // 0x18
};

void solveBendLinkBatch(int32_t count, void* buffers, void* links, void* constraints, const __m128& dt);

// src: Havok (hclBendLinkConstraintSet: the links at 0x20, their count at 0x28)
struct FUN_141f798e0_BendLinks
{
    void hclBendLinkConstraintSet_apply(FUN_141f798e0_Input* input, void*, void*, float dt);

    uint8_t unk00[0x20];
    void*   constraints; // 0x20
    int32_t count;       // 0x28
};

// Solves the bend links for the time step, inside a "TtSolve Bend Links" timer.
void FUN_141f798e0_BendLinks::hclBendLinkConstraintSet_apply(FUN_141f798e0_Input* input, void*, void*, float dt)
{
    if (dt > 0.0f)
    {
        void* buffers = input->buffers;
        void* links = input->setup->links;
        hkMonitorStream_141f798e0& stream = *static_cast<hkMonitorStream_141f798e0*>(TlsGetValue(hkMonitorStream_m_instance));
        stream.Marker(DAT_142ea7570);
        __m128 step = _mm_set1_ps(dt);
        solveBendLinkBatch(count, buffers, links, constraints, step);
        stream.Marker(DAT_142c630d0);
    }
}
}   // namespace f4m_141f798e0

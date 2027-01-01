#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>

// @f4 0x141bcf850
// NiAlphaAccumulator::CopyMembers   nialphaaccumulator.cpp:51
namespace f4m_141bcf860 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x50];
	unsigned char u50;
	unsigned char u51;
};

struct Arg1
{
	char pad00[0x50];
	unsigned char u50;
	unsigned char u51;
};

void NiBackToFrontAccumulator_CopyMembers();

void NiAlphaAccumulator_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiBackToFrontAccumulator_CopyMembers();
	apArg1->u50 = (unsigned char)apThis->u50;
	unsigned char v0 = apThis->u51;
	apArg1->u51 = (unsigned char)v0;
}
}   // namespace f4m_141bcf860

// @f4 0x141bcf8f0
// NiAlphaAccumulator::CreateObject   nialphaaccumulator.cpp:62
namespace f4m_141bcf900 {
struct AlphaAccumulatorDispatch;

struct NiAlphaAccumulator {
    const AlphaAccumulatorDispatch* dispatch;
    unsigned char accumulationState[0x48];
    bool observeNoSortHint;
    bool sortByClosestPoint;
    bool interfaceSorting;
};

extern __declspec(thread) int32_t etMemContextS;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const AlphaAccumulatorDispatch DAT_142e19488;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void NiBackToFrontAccumulator_ctor(NiAlphaAccumulator* accumulator);

struct AllocationContext {
    int32_t previous;

    void Enter(int32_t tag)
    {
        previous = etMemContextS;
        etMemContextS = tag;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

inline NiAlphaAccumulator* CreateAccumulator(void* memory)
{
    NiAlphaAccumulator* accumulator = static_cast<NiAlphaAccumulator*>(memory);
    NiBackToFrontAccumulator_ctor(accumulator);
    accumulator->dispatch = &DAT_142e19488;
    accumulator->observeNoSortHint = true;
    accumulator->sortByClosestPoint = false;
    accumulator->interfaceSorting = false;
    return accumulator;
}

NiAlphaAccumulator* NiAlphaAccumulator_CreateObject()
{
    AllocationContext allocation;
    allocation.Enter(0x3b);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(NiAlphaAccumulator), 0, false);
    NiAlphaAccumulator* result = memory ? CreateAccumulator(memory) : 0;
    allocation.Leave();
    return result;
}
}   // namespace f4m_141bcf900

// @f4 0x142aefd40
// `dynamic initializer for 'NiAlphaAccumulator::ms_RTTI''   nialphaaccumulator.cpp:20
namespace f4m_142aefd50 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiAlphaAccumulator_ms_RTTI;
extern TypeInfo NiBackToFrontAccumulator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiAlphaAccumulator type by name.  src: STRING "NiAlphaAccumulator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiAlphaAccumulator_ms_RTTI, "NiAlphaAccumulator", &NiBackToFrontAccumulator_ms_RTTI);
}
}   // namespace f4m_142aefd50

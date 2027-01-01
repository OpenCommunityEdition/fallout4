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

// @f4 0x141bcf890
// NiAlphaAccumulator::LoadBinary   nialphaaccumulator.cpp:65
namespace f4m_141bcf8a0 {
void NiBackToFrontAccumulator_LoadBinary();

void NiAlphaAccumulator_LoadBinary(void)
{
    NiBackToFrontAccumulator_LoadBinary();
    return;
}
}   // namespace f4m_141bcf8a0

// @f4 0x141bcf8a0
// NiAlphaAccumulator::LinkObject   nialphaaccumulator.cpp:70
namespace f4m_141bcf8b0 {
void NiBackToFrontAccumulator_LinkObject();

void NiAlphaAccumulator_LinkObject(void)
{
    NiBackToFrontAccumulator_LinkObject();
    return;
}
}   // namespace f4m_141bcf8b0

// @f4 0x141bcf8b0
// NiAlphaAccumulator::RegisterStreamables   nialphaaccumulator.cpp:75
namespace f4m_141bcf8c0 {
void NiBackToFrontAccumulator_RegisterStreamables();

void NiAlphaAccumulator_RegisterStreamables(void)
{
    NiBackToFrontAccumulator_RegisterStreamables();
    return;
}
}   // namespace f4m_141bcf8c0

// @f4 0x141bcf8c0
// NiAlphaAccumulator::SaveBinary   nialphaaccumulator.cpp:80
namespace f4m_141bcf8d0 {
void NiBackToFrontAccumulator_SaveBinary();

void NiAlphaAccumulator_SaveBinary(void)
{
    NiBackToFrontAccumulator_SaveBinary();
    return;
}
}   // namespace f4m_141bcf8d0

// @f4 0x141bcf8d0
// NiAlphaAccumulator::IsEqual   nialphaaccumulator.cpp:85
namespace f4m_141bcf8e0 {
unsigned char NiBackToFrontAccumulator_IsEqual();

bool NiAlphaAccumulator_IsEqual()
{
    unsigned char result = NiBackToFrontAccumulator_IsEqual();
    return result != 0;
}
}   // namespace f4m_141bcf8e0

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

// @f4 0x141bcf9b0
// NiAlphaAccumulator::NiAlphaAccumulator   nialphaaccumulator.cpp:27
namespace f4m_141bcf9c0 {
// Constructs the base accumulator.  src: reasoned name
extern "C" void* NiBackToFrontAccumulator_ctor(void* aSelf);

// The NiAlphaAccumulator virtual table.  src: symbol map
extern "C" char DAT_142e19488[];

// The accumulator object.  src: reasoned name
struct Self
{
    void* m_pVtbl;              // 0x00
    char pad008[0x48];
    unsigned char m_b50;        // 0x50
    unsigned char m_b51;        // 0x51
    unsigned char m_b52;        // 0x52
};

// Constructs the alpha accumulator.  src: reasoned name
Self* NiAlphaAccumulator_ctor(Self* self)
{
    NiBackToFrontAccumulator_ctor(self);
    self->m_pVtbl = DAT_142e19488;
    self->m_b50 = 1;
    self->m_b51 = 0;
    self->m_b52 = 0;
    return self;
}
}   // namespace f4m_141bcf9c0

// @f4 0x141bcf9f0
// NiAlphaAccumulator::~NiAlphaAccumulator   nialphaaccumulator.cpp:30
namespace f4m_141bcfa00 {
struct DispatchObject141bcfa00 { const void* dispatch; };
extern const char DAT_142e19488[];
void NiBackToFrontAccumulator_dtor(DispatchObject141bcfa00* self);

void NiAlphaAccumulator_dtor(DispatchObject141bcfa00* self)
{
    self->dispatch = DAT_142e19488;
    NiBackToFrontAccumulator_dtor(self);
}
}   // namespace f4m_141bcfa00

// @f4 0x141bcfa10
// NiAlphaAccumulator::RegisterObjectArray   nialphaaccumulator.cpp:33
namespace f4m_141bcfa20 {
class NiAlphaAccumulator;

void NiAlphaAccumulator_RegisterObjectArray(NiAlphaAccumulator*)
{
}
}   // namespace f4m_141bcfa20

// @f4 0x141bcfa20
// NiAlphaAccumulator::RegisterObject   nialphaaccumulator.cpp:39
namespace f4m_141bcfa30 {
class NiAlphaAccumulator;

bool NiAlphaAccumulator_RegisterObject(const NiAlphaAccumulator*)
{
    return false;
}
}   // namespace f4m_141bcfa30

// @f4 0x141bcfa30
// CreateNS_NiAlphaAccumulator::Create   nialphaaccumulator.cpp:62
namespace f4m_141bcfa40 {
void NiAlphaAccumulator_CreateObject();

void CreateNS_NiAlphaAccumulator_Create(void)
{
    NiAlphaAccumulator_CreateObject();
    return;
}
}   // namespace f4m_141bcfa40

// @f4 0x141bcfa40
// NiAlphaAccumulator::`scalar deleting destructor'
namespace f4m_141bcfa50 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void NiBackToFrontAccumulator_dtor(void* object);

// src: RTTI (NiAlphaAccumulator, vtable slot 0 is its scalar deleting destructor)
class NiAlphaAccumulator
{
public:
	virtual ~NiAlphaAccumulator() { NiBackToFrontAccumulator_dtor(this); }

	void* NiAlphaAccumulator_scalar_deleting_destructor(unsigned int flags);
};

void* NiAlphaAccumulator::NiAlphaAccumulator_scalar_deleting_destructor(unsigned int flags)
{
	this->NiAlphaAccumulator::~NiAlphaAccumulator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141bcfa50

// @f4 0x141bcfaa0
// NiAlphaAccumulator::GetRTTI   nialphaaccumulator.h:29
namespace f4m_141bcfab0 {
struct NiRTTI;
extern const NiRTTI NiAlphaAccumulator_ms_RTTI;

class NiAlphaAccumulator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiAlphaAccumulator::GetRTTI() const
{
    return &NiAlphaAccumulator_ms_RTTI;
}
}   // namespace f4m_141bcfab0

// @f4 0x141bcfab0
// NiAccumulator::StartGroupingAlphas   niaccumulator.h:64
namespace f4m_141bcfac0 {
class NiAlphaAccumulator;

void NiAccumulator_StartGroupingAlphas(NiAlphaAccumulator*)
{
}
}   // namespace f4m_141bcfac0

// @f4 0x141bcfac0
// NiAccumulator::StopGroupingAlphas   niaccumulator.h:65
namespace f4m_141bcfad0 {
class NiAlphaAccumulator;

void NiAccumulator_StopGroupingAlphas(NiAlphaAccumulator*)
{
}
}   // namespace f4m_141bcfad0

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

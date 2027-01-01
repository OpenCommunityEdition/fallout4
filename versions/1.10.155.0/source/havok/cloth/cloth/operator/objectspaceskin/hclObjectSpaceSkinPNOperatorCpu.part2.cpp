#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <windows.h>
#include <intrin.h>

// @f4 0x141e89410
// hclObjectSpaceSkinPNOperator::hclObjectSpaceSkinPNOperator   hclobjectspaceskinpnoperatorcpu.cpp:22
namespace f4m_141e89420 {
extern "C" {
    extern void* DAT_142e897d8[];
    void __fastcall hclObjectSpaceSkinOperator_ctor(void* p, uint32_t id);
    void __fastcall hkStringPtr_op_assign(void* dst, const char* s);
}

struct _141e89420_Arr {
    void* data;
    uint32_t size;
    uint32_t cap;
    _141e89420_Arr() : data(0), size(0), cap(0x80000000u) {}
};

struct _141e89420_Base {
    void* vtbl;
    uint8_t pad08[8];
    uint8_t nameSlot[0x90];
    _141e89420_Base(uint32_t id) { hclObjectSpaceSkinOperator_ctor(this, id); }
};

struct _141e89420_Mid : public _141e89420_Base {
    _141e89420_Mid(uint32_t id) : _141e89420_Base(id) {
        vtbl = DAT_142e897d8;
    }
};

struct _141e89420_Op : public _141e89420_Mid {
    _141e89420_Arr a1;
    _141e89420_Arr a2;

    // Constructs mesh operator with identifier, empty arrays, and operator name.
    // src: reasoned name
    _141e89420_Op();
};

_141e89420_Op::_141e89420_Op() : _141e89420_Mid(0x17) {
    hkStringPtr_op_assign(nameSlot, "Object-Space Skin Operator (PN)");
}
}   // namespace f4m_141e89420

// @f4 0x141e89480
// hclObjectSpaceSkinPNOperator::~hclObjectSpaceSkinPNOperator   hclobjectspaceskinpnoperatorcpu.cpp:27
namespace f4m_141e89490 {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)hkContainerHeapAllocator_s_alloc.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
extern void* DAT_142e897d8[];
struct Owner {void* vtable;unsigned long long unk008; unsigned long long unk010; unsigned long long unk018; unsigned long long unk020; unsigned long long unk028; unsigned long long unk030; unsigned long long unk038; unsigned long long unk040; unsigned long long unk048; unsigned long long unk050; unsigned long long unk058; unsigned long long unk060; unsigned long long unk068; unsigned long long unk070; unsigned long long unk078; unsigned long long unk080; unsigned long long unk088; unsigned long long unk090; unsigned long long unk098;ArrayStorage first,second;void hclObjectSpaceSkinOperator_dtor();void hclObjectSpaceSkinPNOperator_dtor();};
void Owner::hclObjectSpaceSkinPNOperator_dtor(){vtable=DAT_142e897d8;second.release(512);first.release(256);hclObjectSpaceSkinOperator_dtor();}
}   // namespace f4m_141e89490

// @f4 0x141e89540
// hclObjectSpaceSkinPNOperator::spuElfsSupported   hclobjectspaceskinpnoperatorcpu.cpp:32
namespace f4m_141e89550 {
class hclObjectSpaceSkinPNOperator;

unsigned int hclObjectSpaceSkinPNOperator_spuElfsSupported(const hclObjectSpaceSkinPNOperator*)
{
    return 0x1u;
}
}   // namespace f4m_141e89550

// @f4 0x141e89550
// hclObjectSpaceSkinPNOperator::spuSupported   hclobjectspaceskinpnoperatorcpu.cpp:37
namespace f4m_141e89560 {
unsigned char* hclObjectSpaceSkinPNOperator_spuSupported(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace f4m_141e89560

// @f4 0x141e89560
// hclObjectSpaceSkinPNOperator::getBufferUsage   hclobjectspaceskinpnoperatorcpu.cpp:87
namespace f4m_141e89570 {
struct Object;

struct Member48_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x40];
	unsigned int u40;
	char pad44[0x4];
	Member48_Object k48;
};

void hclObjectSpaceDeformer_flagVerticesWritten(void*, unsigned __int64, unsigned int, unsigned int);

void hclObjectSpaceSkinPNOperator_getBufferUsage(Object* apThis, unsigned __int64 auiArg1)
{
	hclObjectSpaceDeformer_flagVerticesWritten(&apThis->k48, auiArg1, apThis->u40, 0);
	hclObjectSpaceDeformer_flagVerticesWritten(&apThis->k48, auiArg1, apThis->u40, 1);
}
}   // namespace f4m_141e89570

// @f4 0x141e895b0
// hclObjectSpaceSkinPNOperator::executeCpu   hclobjectspaceskinpnoperatorcpu.cpp:42
namespace f4m_141e895c0 {
extern "C" DWORD hkMonitorStream_m_instance;
extern "C" const char DAT_142c630d0[];

struct TimerEntry
{
    const char* m_name;
    unsigned int m_time;
    unsigned int m_pad;
};

struct TimerBuffer
{
    char m_pad0[8];
    TimerEntry* m_current;
    char m_pad1[8];
    TimerEntry* m_end;
};

static __forceinline void timerBegin(TimerBuffer* tls, const char* name)
{
    TimerEntry*& current = tls->m_current;
    if (current < tls->m_end)
    {
        current->m_name = name;
        unsigned long long stamp = __rdtsc();
        current->m_time = (unsigned int)stamp;
        current = current + 1;
    }
}

namespace hclObjectSpaceDeformer { struct LocalBlockPN; struct LocalBlockUnpackedPN; }
namespace hclNSObjectSpaceDeformer {
    struct PackedBlockData; struct UnpackedBlockData;
    struct FloatComponent; struct SIMDComponent; struct IgnoreComponent;
}

class hclTransformSet;
class hclBuffer;

template <class T>
struct BlockArray
{
    T* m_data;
    int m_size;
    int m_capacity;
};

class hclObjectSpaceSkinOperator
{
protected:
    char m_baseData[160];

    template<class A, class B, class C, class D, class E, class F>
    void _executeCpu(A const*, hclTransformSet const&, hclBuffer const&) const;
};

class hclObjectSpaceSkinPNOperator : public hclObjectSpaceSkinOperator
{
public:
    BlockArray<hclObjectSpaceDeformer::LocalBlockPN> m_localPNs;
    BlockArray<hclObjectSpaceDeformer::LocalBlockUnpackedPN> m_localUnpackedPNs;

    void executeCpu(hclTransformSet const& transformSetIn,
                    hclBuffer const& bufferOut) const;
};

class hclTransformSet { char m_data[48]; };
class hclBuffer { char m_data[272]; };

// src: PC_PDB_2019 0x141e895c0
void hclObjectSpaceSkinPNOperator::executeCpu(
    hclTransformSet const& transformSetIn, hclBuffer const& bufferOut) const
{
    TimerBuffer* __restrict tls = (TimerBuffer*)TlsGetValue(hkMonitorStream_m_instance);
    timerBegin(tls, "TtObject-Space Skin (PN)");

    int component = ((const char*)&bufferOut)[0x20];
    component &= 1;
    int normal = ((const char*)&bufferOut)[0x48];
    normal &= 1;
    component = (component << 4) + normal;

    if (m_localPNs.m_size > 0)
    {
        switch (component)
        {
        default:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockPN,
                        hclNSObjectSpaceDeformer::PackedBlockData,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent>(
                            m_localPNs.m_data, transformSetIn, bufferOut);
            break;
        case 0x10:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockPN,
                        hclNSObjectSpaceDeformer::PackedBlockData,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent>(
                            m_localPNs.m_data, transformSetIn, bufferOut);
            break;
        case 0x11:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockPN,
                        hclNSObjectSpaceDeformer::PackedBlockData,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent>(
                            m_localPNs.m_data, transformSetIn, bufferOut);
            break;
        }
    }
    else
    {
        switch (component)
        {
        default:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockUnpackedPN,
                        hclNSObjectSpaceDeformer::UnpackedBlockData,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent>(
                            m_localUnpackedPNs.m_data, transformSetIn, bufferOut);
            break;
        case 0x10:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockUnpackedPN,
                        hclNSObjectSpaceDeformer::UnpackedBlockData,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent>(
                            m_localUnpackedPNs.m_data, transformSetIn, bufferOut);
            break;
        case 0x11:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockUnpackedPN,
                        hclNSObjectSpaceDeformer::UnpackedBlockData,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent>(
                            m_localUnpackedPNs.m_data, transformSetIn, bufferOut);
            break;
        }
    }

    timerBegin(tls, DAT_142c630d0);
}
}   // namespace f4m_141e895c0

// @f4 0x141e89880
// hclObjectSpaceSkinOperator::_executeCpu<hclObjectSpaceDeformer::LocalBlockPN,hclNSObjectSpaceDeformer::PackedBlockData,hclNSObjectSpaceDeformer::FloatComponent,hclNSObjectSpaceDeformer::FloatComponent   hclobjectspaceskinoperatorcpu.cxx:18
namespace f4m_141e89890 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct StackBlock {
    uint64_t field_00;
    uint64_t field_08;
    int32_t limit;
    uint32_t field_14;
    char* cursor;
    char* end;
    char* previous;
};

struct TimerEntry {
    const char* label;
    uint32_t ticks;
    uint32_t field_0c;
};

struct TimerBuffer {
    uint64_t field_00;
    TimerEntry* cursor;
    uint64_t field_10;
    TimerEntry* end;
};

struct HeapTable;
struct Heap {
    HeapTable* table;
};
struct HeapTable {
    void* slot_00;
    void* slot_08;
    void* slot_10;
    void* slot_18;
    void (*release)(Heap* heap, void* memory, uint32_t size);
};

struct Source {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
    int32_t count;
};

struct Output {
    char field_00[0xc0];
    char field_c0[1];
};

struct Worker {
    char field_00[0x20];
    void* field_20;
    void* field_28;
    void* field_30;
    int32_t count;
    char field_3c[0xc];
    char field_48[1];
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint32_t hkMonitorStream_m_instance;
extern char DAT_142c630d0;
extern Heap hkContainerHeapAllocator_s_alloc;

char* hkLifoAllocator_allocateFromNewSlab(StackBlock* block, int32_t byteCount);
void hkLifoAllocator_slowBlockFree(StackBlock* block, char* memory, int32_t byteCount);
void hclObjectSpaceDeformer_objectSpaceDeformCpu(void* target, void* argument, char* memory, Output* output);
void hclObjectSpaceDeformer_buildCompositeMatricesCpu(void* target, void* input, void* first, uint32_t count, char* memory);
void hclObjectSpaceDeformer_buildCompositeMatricesSubsetCpu(void* target, void* input, void* second, void* first, int32_t count, char* memory);

inline void RecordTimer(TimerBuffer* timers, const char* label)
{
    if (timers->cursor < timers->end) {
        TimerEntry* __restrict entry = timers->cursor;
        entry->label = label;
        entry->ticks = (uint32_t)__rdtsc();
        timers->cursor = entry + 1;
    }
}

inline char* AllocateStack(int32_t count)
{
    StackBlock* block = (StackBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t size = (count * 64 + 127) & 0xffffff80;
    char* start = block->cursor;
    char* next = start + size;
    if (size <= block->limit && next <= block->end) {
        block->cursor = next;
        return start;
    }
    return hkLifoAllocator_allocateFromNewSlab(block, size);
}

inline void ReleaseStack(char* memory, int32_t size)
{
    StackBlock* block = (StackBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t rounded = (size + 15) & 0xfffffff0;
    if (size > block->limit || memory + rounded != block->cursor || block->previous == memory)
        hkLifoAllocator_slowBlockFree(block, memory, rounded);
    else
        block->cursor = memory;
}
// Reserves scratch space on the thread's stack allocator, runs two stages over it and releases it.
void hclObjectSpaceSkinOperator_executeCpu(Worker* worker, void* argument, Source* source, Output* output)
{
    int32_t count = worker->count;
    bool useWorker = count > 0;
    if (!useWorker)
        count = source->count;

    char* memory;
    if (count != 0)
        memory = AllocateStack(count);
    else
        memory = 0;

    int32_t flags = count | (int32_t)0x80000000;
    TimerBuffer* timers = (TimerBuffer*)TlsGetValue(hkMonitorStream_m_instance);
    RecordTimer(timers, "TtPrepare Matrices");

    void* first = worker->field_20;
    void* input = source->field_10;
    if (useWorker)
        hclObjectSpaceDeformer_buildCompositeMatricesSubsetCpu(output->field_c0, input, worker->field_30, first, count, memory);
    else
        hclObjectSpaceDeformer_buildCompositeMatricesCpu(output->field_c0, input, first, count, memory);

    RecordTimer(timers, &DAT_142c630d0);
    hclObjectSpaceDeformer_objectSpaceDeformCpu(worker->field_48, argument, memory, output);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        hkContainerHeapAllocator_s_alloc.table->release(&hkContainerHeapAllocator_s_alloc, memory, (flags & 0x3fffffff) * 64);
}
}   // namespace f4m_141e89890

// @f4 0x141e89a40
// hclObjectSpaceSkinOperator::_executeCpu<hclObjectSpaceDeformer::LocalBlockPN,hclNSObjectSpaceDeformer::PackedBlockData,hclNSObjectSpaceDeformer::SIMDComponent,hclNSObjectSpaceDeformer::SIMDComponent,h   hclobjectspaceskinoperatorcpu.cxx:18
namespace f4m_141e89a50 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct StackBlock {
    uint64_t field_00;
    uint64_t field_08;
    int32_t limit;
    uint32_t field_14;
    char* cursor;
    char* end;
    char* previous;
};

struct TimerEntry {
    const char* label;
    uint32_t ticks;
    uint32_t field_0c;
};

struct TimerBuffer {
    uint64_t field_00;
    TimerEntry* cursor;
    uint64_t field_10;
    TimerEntry* end;
};

struct HeapTable;
struct Heap {
    HeapTable* table;
};
struct HeapTable {
    void* slot_00;
    void* slot_08;
    void* slot_10;
    void* slot_18;
    void (*release)(Heap* heap, void* memory, uint32_t size);
};

struct Source {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
    int32_t count;
};

struct Output {
    char field_00[0xc0];
    char field_c0[1];
};

struct Worker {
    char field_00[0x20];
    void* field_20;
    void* field_28;
    void* field_30;
    int32_t count;
    char field_3c[0xc];
    char field_48[1];
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint32_t hkMonitorStream_m_instance;
extern char DAT_142c630d0;
extern Heap hkContainerHeapAllocator_s_alloc;

char* hkLifoAllocator_allocateFromNewSlab(StackBlock* block, int32_t byteCount);
void hkLifoAllocator_slowBlockFree(StackBlock* block, char* memory, int32_t byteCount);
void hclObjectSpaceDeformer_objectSpaceDeformCpu_2(void* target, void* argument, char* memory, Output* output);
void hclObjectSpaceDeformer_buildCompositeMatricesCpu(void* target, void* input, void* first, uint32_t count, char* memory);
void hclObjectSpaceDeformer_buildCompositeMatricesSubsetCpu(void* target, void* input, void* second, void* first, int32_t count, char* memory);

inline void RecordTimer(TimerBuffer* timers, const char* label)
{
    if (timers->cursor < timers->end) {
        TimerEntry* __restrict entry = timers->cursor;
        entry->label = label;
        entry->ticks = (uint32_t)__rdtsc();
        timers->cursor = entry + 1;
    }
}

inline char* AllocateStack(int32_t count)
{
    StackBlock* block = (StackBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t size = (count * 64 + 127) & 0xffffff80;
    char* start = block->cursor;
    char* next = start + size;
    if (size <= block->limit && next <= block->end) {
        block->cursor = next;
        return start;
    }
    return hkLifoAllocator_allocateFromNewSlab(block, size);
}

inline void ReleaseStack(char* memory, int32_t size)
{
    StackBlock* block = (StackBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t rounded = (size + 15) & 0xfffffff0;
    if (size > block->limit || memory + rounded != block->cursor || block->previous == memory)
        hkLifoAllocator_slowBlockFree(block, memory, rounded);
    else
        block->cursor = memory;
}
// Reserves scratch space on the thread's stack allocator, runs two stages over it and releases it.
void hclObjectSpaceSkinOperator_executeCpu_2(Worker* worker, void* argument, Source* source, Output* output)
{
    int32_t count = worker->count;
    bool useWorker = count > 0;
    if (!useWorker)
        count = source->count;

    char* memory;
    if (count != 0)
        memory = AllocateStack(count);
    else
        memory = 0;

    int32_t flags = count | (int32_t)0x80000000;
    TimerBuffer* timers = (TimerBuffer*)TlsGetValue(hkMonitorStream_m_instance);
    RecordTimer(timers, "TtPrepare Matrices");

    void* first = worker->field_20;
    void* input = source->field_10;
    if (useWorker)
        hclObjectSpaceDeformer_buildCompositeMatricesSubsetCpu(output->field_c0, input, worker->field_30, first, count, memory);
    else
        hclObjectSpaceDeformer_buildCompositeMatricesCpu(output->field_c0, input, first, count, memory);

    RecordTimer(timers, &DAT_142c630d0);
    hclObjectSpaceDeformer_objectSpaceDeformCpu_2(worker->field_48, argument, memory, output);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        hkContainerHeapAllocator_s_alloc.table->release(&hkContainerHeapAllocator_s_alloc, memory, (flags & 0x3fffffff) * 64);
}
}   // namespace f4m_141e89a50

// @f4 0x141e89c00
// hclObjectSpaceSkinOperator::_executeCpu<hclObjectSpaceDeformer::LocalBlockPN,hclNSObjectSpaceDeformer::PackedBlockData,hclNSObjectSpaceDeformer::SIMDComponent,hclNSObjectSpaceDeformer::FloatComponent,   hclobjectspaceskinoperatorcpu.cxx:18
namespace f4m_141e89c10 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct StackBlock {
    uint64_t field_00;
    uint64_t field_08;
    int32_t limit;
    uint32_t field_14;
    char* cursor;
    char* end;
    char* previous;
};

struct TimerEntry {
    const char* label;
    uint32_t ticks;
    uint32_t field_0c;
};

struct TimerBuffer {
    uint64_t field_00;
    TimerEntry* cursor;
    uint64_t field_10;
    TimerEntry* end;
};

struct HeapTable;
struct Heap {
    HeapTable* table;
};
struct HeapTable {
    void* slot_00;
    void* slot_08;
    void* slot_10;
    void* slot_18;
    void (*release)(Heap* heap, void* memory, uint32_t size);
};

struct Source {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
    int32_t count;
};

struct Output {
    char field_00[0xc0];
    char field_c0[1];
};

struct Worker {
    char field_00[0x20];
    void* field_20;
    void* field_28;
    void* field_30;
    int32_t count;
    char field_3c[0xc];
    char field_48[1];
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint32_t hkMonitorStream_m_instance;
extern char DAT_142c630d0;
extern Heap hkContainerHeapAllocator_s_alloc;

char* hkLifoAllocator_allocateFromNewSlab(StackBlock* block, int32_t byteCount);
void hkLifoAllocator_slowBlockFree(StackBlock* block, char* memory, int32_t byteCount);
void hclObjectSpaceDeformer_objectSpaceDeformCpu_3(void* target, void* argument, char* memory, Output* output);
void hclObjectSpaceDeformer_buildCompositeMatricesCpu(void* target, void* input, void* first, uint32_t count, char* memory);
void hclObjectSpaceDeformer_buildCompositeMatricesSubsetCpu(void* target, void* input, void* second, void* first, int32_t count, char* memory);

inline void RecordTimer(TimerBuffer* timers, const char* label)
{
    if (timers->cursor < timers->end) {
        TimerEntry* __restrict entry = timers->cursor;
        entry->label = label;
        entry->ticks = (uint32_t)__rdtsc();
        timers->cursor = entry + 1;
    }
}

inline char* AllocateStack(int32_t count)
{
    StackBlock* block = (StackBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t size = (count * 64 + 127) & 0xffffff80;
    char* start = block->cursor;
    char* next = start + size;
    if (size <= block->limit && next <= block->end) {
        block->cursor = next;
        return start;
    }
    return hkLifoAllocator_allocateFromNewSlab(block, size);
}

inline void ReleaseStack(char* memory, int32_t size)
{
    StackBlock* block = (StackBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t rounded = (size + 15) & 0xfffffff0;
    if (size > block->limit || memory + rounded != block->cursor || block->previous == memory)
        hkLifoAllocator_slowBlockFree(block, memory, rounded);
    else
        block->cursor = memory;
}
// Reserves scratch space on the thread's stack allocator, runs two stages over it and releases it.
void hclObjectSpaceSkinOperator_executeCpu_3(Worker* worker, void* argument, Source* source, Output* output)
{
    int32_t count = worker->count;
    bool useWorker = count > 0;
    if (!useWorker)
        count = source->count;

    char* memory;
    if (count != 0)
        memory = AllocateStack(count);
    else
        memory = 0;

    int32_t flags = count | (int32_t)0x80000000;
    TimerBuffer* timers = (TimerBuffer*)TlsGetValue(hkMonitorStream_m_instance);
    RecordTimer(timers, "TtPrepare Matrices");

    void* first = worker->field_20;
    void* input = source->field_10;
    if (useWorker)
        hclObjectSpaceDeformer_buildCompositeMatricesSubsetCpu(output->field_c0, input, worker->field_30, first, count, memory);
    else
        hclObjectSpaceDeformer_buildCompositeMatricesCpu(output->field_c0, input, first, count, memory);

    RecordTimer(timers, &DAT_142c630d0);
    hclObjectSpaceDeformer_objectSpaceDeformCpu_3(worker->field_48, argument, memory, output);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        hkContainerHeapAllocator_s_alloc.table->release(&hkContainerHeapAllocator_s_alloc, memory, (flags & 0x3fffffff) * 64);
}
}   // namespace f4m_141e89c10

// @f4 0x141e89dc0
// hclObjectSpaceSkinOperator::_executeCpu<hclObjectSpaceDeformer::LocalBlockUnpackedPN,hclNSObjectSpaceDeformer::UnpackedBlockData,hclNSObjectSpaceDeformer::FloatComponent,hclNSObjectSpaceDeformer::Floa   hclobjectspaceskinoperatorcpu.cxx:18
namespace f4m_141e89dd0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct StackBlock {
    uint64_t field_00;
    uint64_t field_08;
    int32_t limit;
    uint32_t field_14;
    char* cursor;
    char* end;
    char* previous;
};

struct TimerEntry {
    const char* label;
    uint32_t ticks;
    uint32_t field_0c;
};

struct TimerBuffer {
    uint64_t field_00;
    TimerEntry* cursor;
    uint64_t field_10;
    TimerEntry* end;
};

struct HeapTable;
struct Heap {
    HeapTable* table;
};
struct HeapTable {
    void* slot_00;
    void* slot_08;
    void* slot_10;
    void* slot_18;
    void (*release)(Heap* heap, void* memory, uint32_t size);
};

struct Source {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
    int32_t count;
};

struct Output {
    char field_00[0xc0];
    char field_c0[1];
};

struct Worker {
    char field_00[0x20];
    void* field_20;
    void* field_28;
    void* field_30;
    int32_t count;
    char field_3c[0xc];
    char field_48[1];
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint32_t hkMonitorStream_m_instance;
extern char DAT_142c630d0;
extern Heap hkContainerHeapAllocator_s_alloc;

char* hkLifoAllocator_allocateFromNewSlab(StackBlock* block, int32_t byteCount);
void hkLifoAllocator_slowBlockFree(StackBlock* block, char* memory, int32_t byteCount);
void hclObjectSpaceDeformer_objectSpaceDeformCpu_4(void* target, void* argument, char* memory, Output* output);
void hclObjectSpaceDeformer_buildCompositeMatricesCpu(void* target, void* input, void* first, uint32_t count, char* memory);
void hclObjectSpaceDeformer_buildCompositeMatricesSubsetCpu(void* target, void* input, void* second, void* first, int32_t count, char* memory);

inline void RecordTimer(TimerBuffer* timers, const char* label)
{
    if (timers->cursor < timers->end) {
        TimerEntry* __restrict entry = timers->cursor;
        entry->label = label;
        entry->ticks = (uint32_t)__rdtsc();
        timers->cursor = entry + 1;
    }
}

inline char* AllocateStack(int32_t count)
{
    StackBlock* block = (StackBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t size = (count * 64 + 127) & 0xffffff80;
    char* start = block->cursor;
    char* next = start + size;
    if (size <= block->limit && next <= block->end) {
        block->cursor = next;
        return start;
    }
    return hkLifoAllocator_allocateFromNewSlab(block, size);
}

inline void ReleaseStack(char* memory, int32_t size)
{
    StackBlock* block = (StackBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t rounded = (size + 15) & 0xfffffff0;
    if (size > block->limit || memory + rounded != block->cursor || block->previous == memory)
        hkLifoAllocator_slowBlockFree(block, memory, rounded);
    else
        block->cursor = memory;
}
// Reserves scratch space on the thread's stack allocator, runs two stages over it and releases it.
void hclObjectSpaceSkinOperator_executeCpu_4(Worker* worker, void* argument, Source* source, Output* output)
{
    int32_t count = worker->count;
    bool useWorker = count > 0;
    if (!useWorker)
        count = source->count;

    char* memory;
    if (count != 0)
        memory = AllocateStack(count);
    else
        memory = 0;

    int32_t flags = count | (int32_t)0x80000000;
    TimerBuffer* timers = (TimerBuffer*)TlsGetValue(hkMonitorStream_m_instance);
    RecordTimer(timers, "TtPrepare Matrices");

    void* first = worker->field_20;
    void* input = source->field_10;
    if (useWorker)
        hclObjectSpaceDeformer_buildCompositeMatricesSubsetCpu(output->field_c0, input, worker->field_30, first, count, memory);
    else
        hclObjectSpaceDeformer_buildCompositeMatricesCpu(output->field_c0, input, first, count, memory);

    RecordTimer(timers, &DAT_142c630d0);
    hclObjectSpaceDeformer_objectSpaceDeformCpu_4(worker->field_48, argument, memory, output);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        hkContainerHeapAllocator_s_alloc.table->release(&hkContainerHeapAllocator_s_alloc, memory, (flags & 0x3fffffff) * 64);
}
}   // namespace f4m_141e89dd0

// @f4 0x141e89f80
// hclObjectSpaceSkinOperator::_executeCpu<hclObjectSpaceDeformer::LocalBlockUnpackedPN,hclNSObjectSpaceDeformer::UnpackedBlockData,hclNSObjectSpaceDeformer::SIMDComponent,hclNSObjectSpaceDeformer::SIMDC   hclobjectspaceskinoperatorcpu.cxx:18
namespace f4m_141e89f90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct StackBlock {
    uint64_t field_00;
    uint64_t field_08;
    int32_t limit;
    uint32_t field_14;
    char* cursor;
    char* end;
    char* previous;
};

struct TimerEntry {
    const char* label;
    uint32_t ticks;
    uint32_t field_0c;
};

struct TimerBuffer {
    uint64_t field_00;
    TimerEntry* cursor;
    uint64_t field_10;
    TimerEntry* end;
};

struct HeapTable;
struct Heap {
    HeapTable* table;
};
struct HeapTable {
    void* slot_00;
    void* slot_08;
    void* slot_10;
    void* slot_18;
    void (*release)(Heap* heap, void* memory, uint32_t size);
};

struct Source {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
    int32_t count;
};

struct Output {
    char field_00[0xc0];
    char field_c0[1];
};

struct Worker {
    char field_00[0x20];
    void* field_20;
    void* field_28;
    void* field_30;
    int32_t count;
    char field_3c[0xc];
    char field_48[1];
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint32_t hkMonitorStream_m_instance;
extern char DAT_142c630d0;
extern Heap hkContainerHeapAllocator_s_alloc;

char* hkLifoAllocator_allocateFromNewSlab(StackBlock* block, int32_t byteCount);
void hkLifoAllocator_slowBlockFree(StackBlock* block, char* memory, int32_t byteCount);
void hclObjectSpaceDeformer_objectSpaceDeformCpu_5(void* target, void* argument, char* memory, Output* output);
void hclObjectSpaceDeformer_buildCompositeMatricesCpu(void* target, void* input, void* first, uint32_t count, char* memory);
void hclObjectSpaceDeformer_buildCompositeMatricesSubsetCpu(void* target, void* input, void* second, void* first, int32_t count, char* memory);

inline void RecordTimer(TimerBuffer* timers, const char* label)
{
    if (timers->cursor < timers->end) {
        TimerEntry* __restrict entry = timers->cursor;
        entry->label = label;
        entry->ticks = (uint32_t)__rdtsc();
        timers->cursor = entry + 1;
    }
}

inline char* AllocateStack(int32_t count)
{
    StackBlock* block = (StackBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t size = (count * 64 + 127) & 0xffffff80;
    char* start = block->cursor;
    char* next = start + size;
    if (size <= block->limit && next <= block->end) {
        block->cursor = next;
        return start;
    }
    return hkLifoAllocator_allocateFromNewSlab(block, size);
}

inline void ReleaseStack(char* memory, int32_t size)
{
    StackBlock* block = (StackBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t rounded = (size + 15) & 0xfffffff0;
    if (size > block->limit || memory + rounded != block->cursor || block->previous == memory)
        hkLifoAllocator_slowBlockFree(block, memory, rounded);
    else
        block->cursor = memory;
}
// Reserves scratch space on the thread's stack allocator, runs two stages over it and releases it.
void hclObjectSpaceSkinOperator_executeCpu_5(Worker* worker, void* argument, Source* source, Output* output)
{
    int32_t count = worker->count;
    bool useWorker = count > 0;
    if (!useWorker)
        count = source->count;

    char* memory;
    if (count != 0)
        memory = AllocateStack(count);
    else
        memory = 0;

    int32_t flags = count | (int32_t)0x80000000;
    TimerBuffer* timers = (TimerBuffer*)TlsGetValue(hkMonitorStream_m_instance);
    RecordTimer(timers, "TtPrepare Matrices");

    void* first = worker->field_20;
    void* input = source->field_10;
    if (useWorker)
        hclObjectSpaceDeformer_buildCompositeMatricesSubsetCpu(output->field_c0, input, worker->field_30, first, count, memory);
    else
        hclObjectSpaceDeformer_buildCompositeMatricesCpu(output->field_c0, input, first, count, memory);

    RecordTimer(timers, &DAT_142c630d0);
    hclObjectSpaceDeformer_objectSpaceDeformCpu_5(worker->field_48, argument, memory, output);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        hkContainerHeapAllocator_s_alloc.table->release(&hkContainerHeapAllocator_s_alloc, memory, (flags & 0x3fffffff) * 64);
}
}   // namespace f4m_141e89f90

// @f4 0x141e8a140
// hclObjectSpaceSkinOperator::_executeCpu<hclObjectSpaceDeformer::LocalBlockUnpackedPN,hclNSObjectSpaceDeformer::UnpackedBlockData,hclNSObjectSpaceDeformer::SIMDComponent,hclNSObjectSpaceDeformer::Float   hclobjectspaceskinoperatorcpu.cxx:18
namespace f4m_141e8a150 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct StackBlock {
    uint64_t field_00;
    uint64_t field_08;
    int32_t limit;
    uint32_t field_14;
    char* cursor;
    char* end;
    char* previous;
};

struct TimerEntry {
    const char* label;
    uint32_t ticks;
    uint32_t field_0c;
};

struct TimerBuffer {
    uint64_t field_00;
    TimerEntry* cursor;
    uint64_t field_10;
    TimerEntry* end;
};

struct HeapTable;
struct Heap {
    HeapTable* table;
};
struct HeapTable {
    void* slot_00;
    void* slot_08;
    void* slot_10;
    void* slot_18;
    void (*release)(Heap* heap, void* memory, uint32_t size);
};

struct Source {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
    int32_t count;
};

struct Output {
    char field_00[0xc0];
    char field_c0[1];
};

struct Worker {
    char field_00[0x20];
    void* field_20;
    void* field_28;
    void* field_30;
    int32_t count;
    char field_3c[0xc];
    char field_48[1];
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint32_t hkMonitorStream_m_instance;
extern char DAT_142c630d0;
extern Heap hkContainerHeapAllocator_s_alloc;

char* hkLifoAllocator_allocateFromNewSlab(StackBlock* block, int32_t byteCount);
void hkLifoAllocator_slowBlockFree(StackBlock* block, char* memory, int32_t byteCount);
void hclObjectSpaceDeformer_objectSpaceDeformCpu_6(void* target, void* argument, char* memory, Output* output);
void hclObjectSpaceDeformer_buildCompositeMatricesCpu(void* target, void* input, void* first, uint32_t count, char* memory);
void hclObjectSpaceDeformer_buildCompositeMatricesSubsetCpu(void* target, void* input, void* second, void* first, int32_t count, char* memory);

inline void RecordTimer(TimerBuffer* timers, const char* label)
{
    if (timers->cursor < timers->end) {
        TimerEntry* __restrict entry = timers->cursor;
        entry->label = label;
        entry->ticks = (uint32_t)__rdtsc();
        timers->cursor = entry + 1;
    }
}

inline char* AllocateStack(int32_t count)
{
    StackBlock* block = (StackBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t size = (count * 64 + 127) & 0xffffff80;
    char* start = block->cursor;
    char* next = start + size;
    if (size <= block->limit && next <= block->end) {
        block->cursor = next;
        return start;
    }
    return hkLifoAllocator_allocateFromNewSlab(block, size);
}

inline void ReleaseStack(char* memory, int32_t size)
{
    StackBlock* block = (StackBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t rounded = (size + 15) & 0xfffffff0;
    if (size > block->limit || memory + rounded != block->cursor || block->previous == memory)
        hkLifoAllocator_slowBlockFree(block, memory, rounded);
    else
        block->cursor = memory;
}
// Reserves scratch space on the thread's stack allocator, runs two stages over it and releases it.
void hclObjectSpaceSkinOperator_executeCpu_6(Worker* worker, void* argument, Source* source, Output* output)
{
    int32_t count = worker->count;
    bool useWorker = count > 0;
    if (!useWorker)
        count = source->count;

    char* memory;
    if (count != 0)
        memory = AllocateStack(count);
    else
        memory = 0;

    int32_t flags = count | (int32_t)0x80000000;
    TimerBuffer* timers = (TimerBuffer*)TlsGetValue(hkMonitorStream_m_instance);
    RecordTimer(timers, "TtPrepare Matrices");

    void* first = worker->field_20;
    void* input = source->field_10;
    if (useWorker)
        hclObjectSpaceDeformer_buildCompositeMatricesSubsetCpu(output->field_c0, input, worker->field_30, first, count, memory);
    else
        hclObjectSpaceDeformer_buildCompositeMatricesCpu(output->field_c0, input, first, count, memory);

    RecordTimer(timers, &DAT_142c630d0);
    hclObjectSpaceDeformer_objectSpaceDeformCpu_6(worker->field_48, argument, memory, output);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        hkContainerHeapAllocator_s_alloc.table->release(&hkContainerHeapAllocator_s_alloc, memory, (flags & 0x3fffffff) * 64);
}
}   // namespace f4m_141e8a150

// @f4 0x141e8a8f0
// hclObjectSpaceDeformer::_objectSpaceDeformBlock<hclObjectSpaceDeformer::LocalBlockPN,hclNSObjectSpaceDeformer::PackedBlockData,hclNSObjectSpaceDeformer::FloatComponent,hclNSObjectSpaceDeformer::FloatC   hclobjectspacedeformer.cxx:366
namespace f4m_141e8a900 {
extern "C" {
    extern __declspec(align(16)) const uint32_t DAT_142dbc410[4];
}

struct hclVectorBuffer {
    void* m_bufferStart;
    uint32_t m_numElements;
    uint8_t m_stride;
    uint32_t m_flags;
};

static __forceinline void Prefetch128(const void* p)
{
    _mm_prefetch(static_cast<const char*>(p), _MM_HINT_NTA);
}

class hclObjectSpaceDeformer {
public:
    struct FourBlendEntryBlock {
        uint16_t m_vertexIndices[16];
        uint16_t m_boneIndices[64];
        uint8_t m_boneWeights[64];
    };
    struct ThreeBlendEntryBlock {
        uint16_t m_vertexIndices[16];
        uint16_t m_boneIndices[48];
        uint8_t m_boneWeights[48];
    };
    struct TwoBlendEntryBlock {
        uint16_t m_vertexIndices[16];
        uint16_t m_boneIndices[32];
        uint8_t m_boneWeights[32];
    };
    struct OneBlendEntryBlock {
        uint16_t m_vertexIndices[16];
        uint16_t m_boneIndices[16];
    };
    struct LocalBlockP {
        hkPackedVector3 m_localPosition[16];
    };
    struct LocalBlockPN {
        hkPackedVector3 m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
    };
    struct LocalBlockPNT {
        hkPackedVector3 m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
        hkPackedVector3 m_localTangent[16];
    };
    struct LocalBlockPNTB {
        hkPackedVector3 m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
        hkPackedVector3 m_localTangent[16];
        hkPackedVector3 m_localBiTangent[16];
    };
    struct LocalBlockUnpackedP {
        hkVector4f m_localPosition[16];
    };
    struct LocalBlockUnpackedPN {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
    };
    struct LocalBlockUnpackedPNT {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
        hkVector4f m_localTangent[16];
    };
    struct LocalBlockUnpackedPNTB {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
        hkVector4f m_localTangent[16];
        hkVector4f m_localBiTangent[16];
    };

    template <class BLOCK, class DATA, class POS, class NRM, class TAN, class BIT, class ENTRY>
    static void _objectSpaceDeformBlock(
        const BLOCK* currentBlendValues,
        const ENTRY* currentBlendBlock,
        const hkMatrix4f* compositeMatrices,
        const POS& positionAccess,
        const NRM& normalAccess,
        const TAN& tangentAccess,
        const BIT& biTangentAccess);

    hkArray<FourBlendEntryBlock, hkContainerHeapAllocator> m_fourBlendEntries;
    hkArray<ThreeBlendEntryBlock, hkContainerHeapAllocator> m_threeBlendEntries;
    hkArray<TwoBlendEntryBlock, hkContainerHeapAllocator> m_twoBlendEntries;
    hkArray<OneBlendEntryBlock, hkContainerHeapAllocator> m_oneBlendEntries;
    hkArray<uint8_t, hkContainerHeapAllocator> m_controlBytes;
    uint16_t m_startVertexIndex;
    uint16_t m_endVertexIndex;
    uint16_t m_batchSizeSpu;
    hkBool m_partialWrite;
};

namespace hclNSObjectSpaceDeformer {
    struct IgnoreComponent {};
    struct BaseComponent {};

    struct PackedBlockData {
        const hkPackedVector3* m_currentPacked;
        __forceinline explicit PackedBlockData(const hkPackedVector3* p = nullptr)
        {
            m_currentPacked = p;
        }
        __forceinline void unpack(hkVector4f& vOut) const { m_currentPacked->unpack(vOut); }
        __forceinline void next() { m_currentPacked++; }
    };

    struct UnpackedBlockData {
        const hkVector4f* m_currentUnpacked;
        __forceinline explicit UnpackedBlockData(const hkVector4f* p = nullptr)
        {
            m_currentUnpacked = p;
        }
        __forceinline void unpack(hkVector4f& vOut) const { vOut = *m_currentUnpacked; }
        __forceinline void next() { m_currentUnpacked++; }
    };

    struct FloatComponent : public BaseComponent {
        const hclVectorBuffer& m_vectorBuffer;
        __forceinline void store(uint16_t vertexIndex, hkVector4fParameter v) const
        {
            hkFloat32* p = reinterpret_cast<hkFloat32*>(static_cast<uint8_t*>(m_vectorBuffer.m_bufferStart) +
                                                        m_vectorBuffer.m_stride * vertexIndex);
            v.store<3, HK_IO_BYTE_ALIGNED>(p);
        }
    };
}
// src: PC_PDB_2019 0x141e8a900
template <>
void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
    hclObjectSpaceDeformer::LocalBlockPN,
    hclNSObjectSpaceDeformer::PackedBlockData,
    hclNSObjectSpaceDeformer::FloatComponent,
    hclNSObjectSpaceDeformer::FloatComponent,
    hclNSObjectSpaceDeformer::IgnoreComponent,
    hclNSObjectSpaceDeformer::IgnoreComponent,
    hclObjectSpaceDeformer::TwoBlendEntryBlock>(
    const LocalBlockPN* currentBlendValues,
    const TwoBlendEntryBlock* currentBlendBlock,
    const hkMatrix4f* compositeMatrices,
    const hclNSObjectSpaceDeformer::FloatComponent& positionAccess,
    const hclNSObjectSpaceDeformer::FloatComponent& normalAccess,
    const hclNSObjectSpaceDeformer::IgnoreComponent&,
    const hclNSObjectSpaceDeformer::IgnoreComponent&)
{
    const char* pf = reinterpret_cast<const char*>(currentBlendBlock);
    Prefetch128(pf);
    Prefetch128(pf + 64);
    hclNSObjectSpaceDeformer::PackedBlockData posData(currentBlendValues->m_localPosition);
    hclNSObjectSpaceDeformer::PackedBlockData normalData(currentBlendValues->m_localNormal);
    const uint16_t* bones = currentBlendBlock->m_boneIndices;
    const uint8_t* weights = currentBlendBlock->m_boneWeights;
    hkSimdFloat32 inv255; inv255.m_real = _mm_set1_ps(1.0f / 255.0f);
    for (int v = 0; v < 16; v++) {
        uint16_t vertexIndex = currentBlendBlock->m_vertexIndices[v];
        hkVector4f pIn; posData.unpack(pIn);
        hkVector4f nIn; normalData.unpack(nIn);
        const hkMatrix4f& m0 = compositeMatrices[bones[0]];
        const hkMatrix4f& m1 = compositeMatrices[bones[1]];
        hkIntVector wInt;
        wInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(weights));
        wInt.setSplit8To32(wInt);
        hkVector4f wVec;
        hkQuadUint hi = _mm_srli_epi32(wInt.m_quad, 16);
        hkQuadUint lo = _mm_srli_epi32(_mm_slli_epi32(wInt.m_quad, 16), 16);
        wVec.m_quad = _mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(hi), *reinterpret_cast<const __m128*>(DAT_142dbc410)), _mm_cvtepi32_ps(lo));
        wVec.mul(inv255);
        hkMatrix4f mBlend;
        mBlend.setMul(wVec.getComponent<0>(), m0);
        hkMatrix4f t1; t1.setMul(wVec.getComponent<1>(), m1);
        mBlend._add(t1);
        hkVector4f pOut; mBlend.transformPosition(pIn, pOut);
        hkVector4f nOut; mBlend.transformDirection(nIn, nOut);
        bones += 2;
        weights += 2;
        posData.next();
        normalData.next();
        positionAccess.store(vertexIndex, pOut);
        normalAccess.store(vertexIndex, nOut);
    }
}
}   // namespace f4m_141e8a900

// @f4 0x141e8c550
// hclObjectSpaceDeformer::_objectSpaceDeformBlock<hclObjectSpaceDeformer::LocalBlockUnpackedPN,hclNSObjectSpaceDeformer::UnpackedBlockData,hclNSObjectSpaceDeformer::SIMDComponent,hclNSObjectSpaceDeforme   hclobjectspacedeformer.cxx:366
namespace f4m_141e8c560 {
struct hclVectorBuffer
{
    unsigned char* m_buffer;
    unsigned int m_numVectors;
    unsigned char m_stride;
};

namespace hclNSObjectSpaceDeformer
{
    struct SIMDComponent
    {
        const hclVectorBuffer& m_vectorBuffer;
        void store(unsigned int vertexIndex, const hkVector4f& value) const
        {
            const size_t offset = m_vectorBuffer.m_stride * size_t(vertexIndex);
            *reinterpret_cast<hkVector4f*>(offset + m_vectorBuffer.m_buffer) = value;
        }
    };
    struct IgnoreComponent;
    struct UnpackedBlockData;
}
class hclObjectSpaceDeformer
{
public:
    struct LocalBlockUnpackedPN
    {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
    };

    struct ThreeBlendEntryBlock
    {
        hkUint16 m_vertexIndices[16];
        hkUint16 m_boneIndices[48];
        hkUint8 m_boneWeights[48];
    };

    template<class Local, class Data, class Position, class Normal, class Tangent, class BiTangent, class Block>
    static void _objectSpaceDeformBlock(const Local*, const Block*, const hkMatrix4f*,
        const Position&, const Normal&, const Tangent&, const BiTangent&);
};

using namespace hclNSObjectSpaceDeformer;
extern const hkVector4f DAT_142e9bf00; // Four copies of 1/255 for byte weights.
// Walking reader over the block's unpacked local positions. Keeping the pointer inside a small struct gives the
// game's registers (the pointer stays in rcx and compositeMatrices moves to rsi); a plain pointer local does not.
struct LocalPositionReader
{
    const hkVector4f* m_position;
};

// src: PC_PDB_2019 0x141e8c560
// Position+normal port of the matched position-only three-blend sibling 0x141e86850 (which builds on earlier
// contributors' analysis of the two-blend version). The normal is rotated by the same blended matrix right after
// the position, through an out pointer like the position; the vertex index is read once as hkUint16 for both stores.
template<>
void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
    hclObjectSpaceDeformer::LocalBlockUnpackedPN, UnpackedBlockData, SIMDComponent, SIMDComponent,
    IgnoreComponent, IgnoreComponent, hclObjectSpaceDeformer::ThreeBlendEntryBlock>(
    const LocalBlockUnpackedPN* currentBlendValues, const ThreeBlendEntryBlock* currentBlendBlock,
    const hkMatrix4f* compositeMatrices, const SIMDComponent& positionAccess,
    const SIMDComponent& normalAccess, const IgnoreComponent& tangentAccess,
    const IgnoreComponent& biTangentAccess)
{
    const ThreeBlendEntryBlock* const& block = currentBlendBlock;
    hkMath::forcePrefetch<sizeof(ThreeBlendEntryBlock)>(block);
    const hkUint16* bones = currentBlendBlock->m_boneIndices;
    const hkUint16* vertexIndices = currentBlendBlock->m_vertexIndices;
    const hkUint8* boneWeights = currentBlendBlock->m_boneWeights;
    const hkVector4f weightScale = DAT_142e9bf00;
    LocalPositionReader reader;
    reader.m_position = currentBlendValues->m_localPosition;
    for (int i = 0; i < 16; ++i)
    {
        const hkMatrix4f& first = compositeMatrices[bones[0]];
        hkVector4f weights;
        const hkMatrix4f& second = compositeMatrices[bones[1]];
        const hkMatrix4f& third = compositeMatrices[bones[2]];
        const hkVector4f position = *reader.m_position;
        const hkVector4f normal = reader.m_position[16]; // m_localNormal follows the 16 positions
        const hkUint16 vertexIndex = vertexIndices[i];
        hkMatrix4f blend, contribution, contribution2;
        weights.set(hkFloat32(boneWeights[0]), hkFloat32(boneWeights[1]), hkFloat32(boneWeights[2]), 1.0f);
        weights.mul(weightScale);
        blend.setMul(weights.getComponent<0>(), first);
        contribution.setMul(weights.getComponent<1>(), second);
        contribution2.setMul(weights.getComponent<2>(), third);
        blend._add(contribution);
        blend._add(contribution2);
        hkVector4f result;
        hkVector4f* out = &result;
        bones += 3;
        blend.transformPosition(position, *out);
        boneWeights += 3;
        hkVector4f resultNormal;
        hkVector4f* outN = &resultNormal;
        blend.transformDirection(normal, *outN);
        ++reader.m_position;
        positionAccess.store(vertexIndex, result);
        normalAccess.store(vertexIndex, resultNormal);
    }
}
}   // namespace f4m_141e8c560

// @f4 0x141e8c7d0
// hclObjectSpaceDeformer::_objectSpaceDeformBlock<hclObjectSpaceDeformer::LocalBlockUnpackedPN,hclNSObjectSpaceDeformer::UnpackedBlockData,hclNSObjectSpaceDeformer::SIMDComponent,hclNSObjectSpaceDeforme   hclobjectspacedeformer.cxx:366
namespace f4m_141e8c7e0 {
struct hclVectorBuffer
{
    unsigned char* m_buffer;
    unsigned int m_numVectors;
    unsigned char m_stride;
};

namespace hclNSObjectSpaceDeformer
{
    struct SIMDComponent
    {
        const hclVectorBuffer& m_vectorBuffer;
        void store(unsigned int vertexIndex, const hkVector4f& value) const
        {
            const size_t offset = m_vectorBuffer.m_stride * size_t(vertexIndex);
            *reinterpret_cast<hkVector4f*>(offset + m_vectorBuffer.m_buffer) = value;
        }
    };
    struct IgnoreComponent;
    struct UnpackedBlockData;
}
class hclObjectSpaceDeformer
{
public:
    struct LocalBlockUnpackedPN
    {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
    };

    struct TwoBlendEntryBlock
    {
        hkUint16 m_vertexIndices[16];
        hkUint16 m_boneIndices[32];
        hkUint8 m_boneWeights[32];
    };

    template<class Local, class Data, class Position, class Normal, class Tangent, class BiTangent, class Block>
    static void _objectSpaceDeformBlock(const Local*, const Block*, const hkMatrix4f*,
        const Position&, const Normal&, const Tangent&, const BiTangent&);
};

using namespace hclNSObjectSpaceDeformer;
extern const hkVector4f DAT_142e9bf00; // Four copies of 1/255 for byte weights.
// Walking reader over the block's unpacked local positions. Keeping the pointer inside a small struct gives the
// game's registers (the pointer stays in rcx and compositeMatrices moves to rsi); a plain pointer local does not.
struct LocalPositionReader
{
    const hkVector4f* m_position;
};

// src: PC_PDB_2019 0x141e8c7e0
// Builds on the matched position-only TwoBlend version (earlier contributors' walking pointers, int counter and
// struct-wrapped position pointer). The normal is rotated by the same blended matrix right after the position,
// through an out pointer like the position, and the vertex index is read once per vertex for both stores.
template<>
void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
    hclObjectSpaceDeformer::LocalBlockUnpackedPN, UnpackedBlockData, SIMDComponent, SIMDComponent,
    IgnoreComponent, IgnoreComponent, hclObjectSpaceDeformer::TwoBlendEntryBlock>(
    const LocalBlockUnpackedPN* currentBlendValues, const TwoBlendEntryBlock* currentBlendBlock,
    const hkMatrix4f* compositeMatrices, const SIMDComponent& positionAccess,
    const SIMDComponent& normalAccess, const IgnoreComponent& tangentAccess,
    const IgnoreComponent& biTangentAccess)
{
    const TwoBlendEntryBlock* const& block = currentBlendBlock;
    hkMath::forcePrefetch<sizeof(TwoBlendEntryBlock)>(block);
    const hkUint16* bones = currentBlendBlock->m_boneIndices;
    const hkUint16* vertexIndices = currentBlendBlock->m_vertexIndices;
    const hkUint8* boneWeights = currentBlendBlock->m_boneWeights;
    const hkVector4f weightScale = DAT_142e9bf00;
    LocalPositionReader reader;
    reader.m_position = currentBlendValues->m_localPosition;
    for (int i = 0; i < 16; ++i)
    {
        hkVector4f weights;
        const hkMatrix4f& first = compositeMatrices[bones[0]];
        const hkMatrix4f& second = compositeMatrices[bones[1]];
        const hkVector4f position = *reader.m_position;
        const hkVector4f normal = reader.m_position[16]; // m_localNormal follows the 16 positions
        const unsigned int vertexIndex = vertexIndices[i];
        hkIntVector packed, unpacked;
        hkMatrix4f blend, contribution;
        packed.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
        unpacked.setSplit8To32(packed);
        unpacked.convertU32ToF32(weights);
        weights.mul(weightScale);
        blend.setMul(weights.getComponent<0>(), first);
        contribution.setMul(weights.getComponent<1>(), second);
        blend._add(contribution);
        hkVector4f result;
        hkVector4f* out = &result;
        bones += 2;
        blend.transformPosition(position, *out);
        boneWeights += 2;
        hkVector4f resultNormal;
        hkVector4f* outN = &resultNormal;
        blend.transformDirection(normal, *outN);
        ++reader.m_position;
        positionAccess.store(vertexIndex, result);
        normalAccess.store(vertexIndex, resultNormal);
    }
}
}   // namespace f4m_141e8c7e0

// @f4 0x141e8cf20
// hclObjectSpaceDeformer::_objectSpaceDeformBlock<hclObjectSpaceDeformer::LocalBlockUnpackedPN,hclNSObjectSpaceDeformer::UnpackedBlockData,hclNSObjectSpaceDeformer::SIMDComponent,hclNSObjectSpaceDeforme   hclobjectspacedeformer.cxx:366
namespace f4m_141e8cf30 {
struct hclVectorBuffer
{
    unsigned char* m_buffer;
    unsigned int m_numVectors;
    unsigned char m_stride;
};

namespace hclNSObjectSpaceDeformer
{
    struct SIMDComponent
    {
        const hclVectorBuffer& m_vectorBuffer;
        void store(unsigned int vertexIndex, const hkVector4f& value) const
        {
            const size_t offset = m_vectorBuffer.m_stride * size_t(vertexIndex);
            *reinterpret_cast<hkVector4f*>(offset + m_vectorBuffer.m_buffer) = value;
        }
    };
    struct FloatComponent
    {
        const hclVectorBuffer& m_vectorBuffer;
        void store(int vertexIndex, const hkVector4f& value) const
        {
            value.store<3>(reinterpret_cast<hkFloat32*>(m_vectorBuffer.m_buffer + m_vectorBuffer.m_stride * vertexIndex));
        }
    };
    struct IgnoreComponent;
    struct UnpackedBlockData;
}
class hclObjectSpaceDeformer
{
public:
    struct LocalBlockUnpackedPN
    {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
    };

    struct TwoBlendEntryBlock
    {
        hkUint16 m_vertexIndices[16];
        hkUint16 m_boneIndices[32];
        hkUint8 m_boneWeights[32];
    };

    template<class Local, class Data, class Position, class Normal, class Tangent, class BiTangent, class Block>
    static void _objectSpaceDeformBlock(const Local*, const Block*, const hkMatrix4f*,
        const Position&, const Normal&, const Tangent&, const BiTangent&);
};

using namespace hclNSObjectSpaceDeformer;
extern const hkVector4f DAT_142e9bf00; // Four copies of 1/255 for byte weights.
// Walking reader over the block's unpacked local positions. Keeping the pointer inside a small struct gives the
// game's registers (the pointer stays in rcx and compositeMatrices moves to rsi); a plain pointer local does not.
struct LocalPositionReader
{
    const hkVector4f* m_position;
};

// src: PC_PDB_2019 0x141e8cf30
// Position (SIMD store) + normal (three-float store) port of the matched position-only two-blend sibling
// 0x141e86a80 (which builds on earlier contributors' analysis). The normal is rotated by the same blended matrix
// right after the position, through an out pointer like the position; the vertex index is read once as hkUint16.
template<>
void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
    hclObjectSpaceDeformer::LocalBlockUnpackedPN, UnpackedBlockData, SIMDComponent, FloatComponent,
    IgnoreComponent, IgnoreComponent, hclObjectSpaceDeformer::TwoBlendEntryBlock>(
    const LocalBlockUnpackedPN* currentBlendValues, const TwoBlendEntryBlock* currentBlendBlock,
    const hkMatrix4f* compositeMatrices, const SIMDComponent& positionAccess,
    const FloatComponent& normalAccess, const IgnoreComponent& tangentAccess,
    const IgnoreComponent& biTangentAccess)
{
    const TwoBlendEntryBlock* const& block = currentBlendBlock;
    hkMath::forcePrefetch<sizeof(TwoBlendEntryBlock)>(block);
    const hkUint16* bones = currentBlendBlock->m_boneIndices;
    const hkUint16* vertexIndices = currentBlendBlock->m_vertexIndices;
    const hkUint8* boneWeights = currentBlendBlock->m_boneWeights;
    const hkVector4f weightScale = DAT_142e9bf00;
    LocalPositionReader reader;
    reader.m_position = currentBlendValues->m_localPosition;
    for (int i = 0; i < 16; ++i)
    {
        hkVector4f weights;
        const hkMatrix4f& first = compositeMatrices[bones[0]];
        const hkMatrix4f& second = compositeMatrices[bones[1]];
        const hkVector4f position = *reader.m_position;
        const hkVector4f normal = reader.m_position[16]; // m_localNormal follows the 16 positions
        const hkUint16 vertexIndex = vertexIndices[i];
        hkIntVector packed, unpacked;
        hkMatrix4f blend, contribution;
        packed.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
        unpacked.setSplit8To32(packed);
        unpacked.convertU32ToF32(weights);
        weights.mul(weightScale);
        blend.setMul(weights.getComponent<0>(), first);
        contribution.setMul(weights.getComponent<1>(), second);
        blend._add(contribution);
        hkVector4f result;
        hkVector4f* out = &result;
        bones += 2;
        blend.transformPosition(position, *out);
        boneWeights += 2;
        hkVector4f resultNormal;
        hkVector4f* outN = &resultNormal;
        blend.transformDirection(normal, *outN);
        ++reader.m_position;
        positionAccess.store(vertexIndex, result);
        normalAccess.store(vertexIndex, resultNormal);
    }
}
}   // namespace f4m_141e8cf30

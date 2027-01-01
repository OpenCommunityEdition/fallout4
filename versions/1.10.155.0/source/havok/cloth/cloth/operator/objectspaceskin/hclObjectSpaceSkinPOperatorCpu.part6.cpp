#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <windows.h>

// @f4 0x141e84760
// hclObjectSpaceSkinPOperator::hclObjectSpaceSkinPOperator   hclobjectspaceskinpoperatorcpu.cpp:22
namespace f4m_141e84770 {
extern "C" {
    extern void* DAT_142e8a2b8[];
    void __fastcall hclObjectSpaceSkinOperator_ctor(void* p, uint32_t id);
    void __fastcall hkStringPtr_op_assign(void* dst, const char* s);
}

struct _141e84770_Arr {
    void* data;
    uint32_t size;
    uint32_t cap;
    _141e84770_Arr() : data(0), size(0), cap(0x80000000u) {}
};

struct _141e84770_Base {
    void* vtbl;
    uint8_t pad08[8];
    uint8_t nameSlot[0x90];
    _141e84770_Base(uint32_t id) { hclObjectSpaceSkinOperator_ctor(this, id); }
};

struct _141e84770_Mid : public _141e84770_Base {
    _141e84770_Mid(uint32_t id) : _141e84770_Base(id) {
        vtbl = DAT_142e8a2b8;
    }
};

struct _141e84770_Op : public _141e84770_Mid {
    _141e84770_Arr a1;
    _141e84770_Arr a2;

    // Constructs mesh operator with identifier, empty arrays, and operator name.
    // src: reasoned name
    _141e84770_Op();
};

_141e84770_Op::_141e84770_Op() : _141e84770_Mid(0x16) {
    hkStringPtr_op_assign(nameSlot, "Object-Space Skin Operator (P)");
}
}   // namespace f4m_141e84770

// @f4 0x141e84890
// hclObjectSpaceSkinPOperator::spuElfsSupported   hclobjectspaceskinpoperatorcpu.cpp:32
namespace f4m_141e848a0 {
class hclObjectSpaceSkinPOperator;

unsigned int hclObjectSpaceSkinPOperator_spuElfsSupported(const hclObjectSpaceSkinPOperator*)
{
    return 0x1u;
}
}   // namespace f4m_141e848a0

// @f4 0x141e848a0
// hclObjectSpaceSkinPOperator::spuSupported   hclobjectspaceskinpoperatorcpu.cpp:37
namespace f4m_141e848b0 {
// A one-byte result returned through memory.
struct Result_141e848b0
{
    Result_141e848b0(uint8_t value) : value(value) {}

    uint8_t value;
};

struct Object_141e848b0
{
    Result_141e848b0 hclObjectSpaceSkinPOperator_spuSupported();
};

// Always returns 1.
Result_141e848b0 Object_141e848b0::hclObjectSpaceSkinPOperator_spuSupported()
{
    return Result_141e848b0(1);
}
}   // namespace f4m_141e848b0

// @f4 0x141e848b0
// hclObjectSpaceSkinPOperator::getBufferUsage   hclobjectspaceskinpoperatorcpu.cpp:80
namespace f4m_141e848c0 {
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

void hclObjectSpaceSkinPOperator_getBufferUsage(Object* apThis, unsigned __int64 auiArg1)
{
	hclObjectSpaceDeformer_flagVerticesWritten(&apThis->k48, auiArg1, apThis->u40, 0);
}
}   // namespace f4m_141e848c0

// @f4 0x141e848d0
// hclObjectSpaceSkinPOperator::executeCpu   hclobjectspaceskinpoperatorcpu.cpp:42
namespace f4m_141e848e0 {
struct MonitorEvent {
    const char* name;
    uint32_t timestamp;
};

struct MonitorStream {
    MonitorEvent* begin;
    MonitorEvent* head;
    MonitorEvent* limit;
    MonitorEvent* end;

    void Record(const char* name) {
        MonitorEvent* entry = head;
        if (entry < end) {
            entry->name = name;
            entry->timestamp = static_cast<uint32_t>(__rdtsc());
            head = entry + 1;
        }
    }
};

struct SkinItem {
    char pad00[0x20];
    uint32_t flags;         // 0x20
};

struct SkinJob {
    char pad00[0xa0];
    void* listA;            // 0xa0
    int countA;             // 0xa8
    char pad0ac[4];
    void* listB;            // 0xb0

    void hclObjectSpaceSkinPOperator_executeCpu(void* a, SkinItem* item);
};

extern uint32_t hkMonitorStream_m_instance;
extern const char DAT_142c630d0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

void hclObjectSpaceSkinOperator_executeCpu(SkinJob*, void*, void*, SkinItem*);
void hclObjectSpaceSkinOperator_executeCpu_2(SkinJob*, void*, void*, SkinItem*);
void hclObjectSpaceSkinOperator_executeCpu_3(SkinJob*, void*, void*, SkinItem*);
void hclObjectSpaceSkinOperator_executeCpu_4(SkinJob*, void*, void*, SkinItem*);

void SkinJob::hclObjectSpaceSkinPOperator_executeCpu(void* a, SkinItem* item) {
    MonitorStream* stream = static_cast<MonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    {
        MonitorEvent* entry = stream->head;
        if (entry < stream->end) {
            entry->name = "TtObject-Space Skin (P)";
            uint32_t t = static_cast<uint32_t>(__rdtsc());
            entry->timestamp = t;
            stream->head = entry + 1;
        }
    }
    if (countA > 0) {
        if (item->flags & 1)
            hclObjectSpaceSkinOperator_executeCpu_2(this, listA, a, item);
        else
            hclObjectSpaceSkinOperator_executeCpu(this, listA, a, item);
    } else {
        if (item->flags & 1)
            hclObjectSpaceSkinOperator_executeCpu_4(this, listB, a, item);
        else
            hclObjectSpaceSkinOperator_executeCpu_3(this, listB, a, item);
    }
    stream->Record(DAT_142c630d0);
}
}   // namespace f4m_141e848e0

// @f4 0x141e84b70
// hclObjectSpaceSkinOperator::_executeCpu<hclObjectSpaceDeformer::LocalBlockP,hclNSObjectSpaceDeformer::PackedBlockData,hclNSObjectSpaceDeformer::FloatComponent,hclNSObjectSpaceDeformer::IgnoreComponent   hclobjectspaceskinoperatorcpu.cxx:18
namespace f4m_141e84b80 {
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
}   // namespace f4m_141e84b80

// @f4 0x141e84d30
// hclObjectSpaceSkinOperator::_executeCpu<hclObjectSpaceDeformer::LocalBlockP,hclNSObjectSpaceDeformer::PackedBlockData,hclNSObjectSpaceDeformer::SIMDComponent,hclNSObjectSpaceDeformer::IgnoreComponent,   hclobjectspaceskinoperatorcpu.cxx:18
namespace f4m_141e84d40 {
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
}   // namespace f4m_141e84d40

// @f4 0x141e84ef0
// hclObjectSpaceSkinOperator::_executeCpu<hclObjectSpaceDeformer::LocalBlockUnpackedP,hclNSObjectSpaceDeformer::UnpackedBlockData,hclNSObjectSpaceDeformer::FloatComponent,hclNSObjectSpaceDeformer::Ignor   hclobjectspaceskinoperatorcpu.cxx:18
namespace f4m_141e84f00 {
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
}   // namespace f4m_141e84f00

// @f4 0x141e850b0
// hclObjectSpaceSkinOperator::_executeCpu<hclObjectSpaceDeformer::LocalBlockUnpackedP,hclNSObjectSpaceDeformer::UnpackedBlockData,hclNSObjectSpaceDeformer::SIMDComponent,hclNSObjectSpaceDeformer::Ignore   hclobjectspaceskinoperatorcpu.cxx:18
namespace f4m_141e850c0 {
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
}   // namespace f4m_141e850c0

// @f4 0x141e85270
// hclObjectSpaceDeformer::_objectSpaceDeformBlock<hclObjectSpaceDeformer::LocalBlockP,hclNSObjectSpaceDeformer::PackedBlockData,hclNSObjectSpaceDeformer::FloatComponent,hclNSObjectSpaceDeformer::IgnoreC   hclobjectspacedeformer.cxx:366
namespace f4m_141e85280 {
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
// src: PC_PDB_2019 0x141e85280
template <>
void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
    hclObjectSpaceDeformer::LocalBlockP,
    hclNSObjectSpaceDeformer::PackedBlockData,
    hclNSObjectSpaceDeformer::FloatComponent,
    hclNSObjectSpaceDeformer::IgnoreComponent,
    hclNSObjectSpaceDeformer::IgnoreComponent,
    hclNSObjectSpaceDeformer::IgnoreComponent,
    hclObjectSpaceDeformer::FourBlendEntryBlock>(
    const LocalBlockP* currentBlendValues,
    const FourBlendEntryBlock* currentBlendBlock,
    const hkMatrix4f* compositeMatrices,
    const hclNSObjectSpaceDeformer::FloatComponent& positionAccess,
    const hclNSObjectSpaceDeformer::IgnoreComponent&,
    const hclNSObjectSpaceDeformer::IgnoreComponent&,
    const hclNSObjectSpaceDeformer::IgnoreComponent&)
{
    const char* pf = reinterpret_cast<const char*>(currentBlendBlock);
    Prefetch128(pf);
    Prefetch128(pf + 64);
    Prefetch128(pf + 128);
    Prefetch128(pf + 192);
    hclNSObjectSpaceDeformer::PackedBlockData posData(currentBlendValues->m_localPosition);
    const uint16_t* bones = currentBlendBlock->m_boneIndices;
    const uint8_t* weights = currentBlendBlock->m_boneWeights;
    hkSimdFloat32 inv255; inv255.m_real = _mm_set1_ps(1.0f / 255.0f);
    for (int v = 0; v < 16; v++) {
        uint16_t vertexIndex = currentBlendBlock->m_vertexIndices[v];
        hkVector4f pIn; posData.unpack(pIn);
        const hkMatrix4f& m0 = compositeMatrices[bones[0]];
        const hkMatrix4f& m1 = compositeMatrices[bones[1]];
        const hkMatrix4f& m2 = compositeMatrices[bones[2]];
        const hkMatrix4f& m3 = compositeMatrices[bones[3]];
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
        hkMatrix4f t2; t2.setMul(wVec.getComponent<2>(), m2);
        hkMatrix4f t3; t3.setMul(wVec.getComponent<3>(), m3);
        mBlend._add(t1);
        mBlend._add(t2);
        mBlend._add(t3);
        hkVector4f pOut; mBlend.transformPosition(pIn, pOut);
        bones += 4;
        weights += 4;
        posData.next();
        positionAccess.store(vertexIndex, pOut);
    }
}
}   // namespace f4m_141e85280

// @f4 0x141e85760
// hclObjectSpaceDeformer::_objectSpaceDeformBlock<hclObjectSpaceDeformer::LocalBlockP,hclNSObjectSpaceDeformer::PackedBlockData,hclNSObjectSpaceDeformer::FloatComponent,hclNSObjectSpaceDeformer::IgnoreC   hclobjectspacedeformer.cxx:366
namespace f4m_141e85770 {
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
// src: PC_PDB_2019 0x141e85770
template <>
void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
    hclObjectSpaceDeformer::LocalBlockP,
    hclNSObjectSpaceDeformer::PackedBlockData,
    hclNSObjectSpaceDeformer::FloatComponent,
    hclNSObjectSpaceDeformer::IgnoreComponent,
    hclNSObjectSpaceDeformer::IgnoreComponent,
    hclNSObjectSpaceDeformer::IgnoreComponent,
    hclObjectSpaceDeformer::TwoBlendEntryBlock>(
    const LocalBlockP* currentBlendValues,
    const TwoBlendEntryBlock* currentBlendBlock,
    const hkMatrix4f* compositeMatrices,
    const hclNSObjectSpaceDeformer::FloatComponent& positionAccess,
    const hclNSObjectSpaceDeformer::IgnoreComponent&,
    const hclNSObjectSpaceDeformer::IgnoreComponent&,
    const hclNSObjectSpaceDeformer::IgnoreComponent&)
{
    const char* pf = reinterpret_cast<const char*>(currentBlendBlock);
    Prefetch128(pf);
    Prefetch128(pf + 64);
    hclNSObjectSpaceDeformer::PackedBlockData posData(currentBlendValues->m_localPosition);
    const uint16_t* bones = currentBlendBlock->m_boneIndices;
    const uint8_t* weights = currentBlendBlock->m_boneWeights;
    hkSimdFloat32 inv255; inv255.m_real = _mm_set1_ps(1.0f / 255.0f);
    for (int v = 0; v < 16; v++) {
        uint16_t vertexIndex = currentBlendBlock->m_vertexIndices[v];
        hkVector4f pIn; posData.unpack(pIn);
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
        bones += 2;
        weights += 2;
        posData.next();
        positionAccess.store(vertexIndex, pOut);
    }
}
}   // namespace f4m_141e85770

// @f4 0x141e86430
// hclObjectSpaceDeformer::_objectSpaceDeformBlock<hclObjectSpaceDeformer::LocalBlockUnpackedP,hclNSObjectSpaceDeformer::UnpackedBlockData,hclNSObjectSpaceDeformer::FloatComponent,hclNSObjectSpaceDeforme   hclobjectspacedeformer.cxx:366
namespace f4m_141e86440 {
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
// src: PC_PDB_2019 0x141e86440
template <>
void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
    hclObjectSpaceDeformer::LocalBlockUnpackedP,
    hclNSObjectSpaceDeformer::UnpackedBlockData,
    hclNSObjectSpaceDeformer::FloatComponent,
    hclNSObjectSpaceDeformer::IgnoreComponent,
    hclNSObjectSpaceDeformer::IgnoreComponent,
    hclNSObjectSpaceDeformer::IgnoreComponent,
    hclObjectSpaceDeformer::TwoBlendEntryBlock>(
    const LocalBlockUnpackedP* currentBlendValues,
    const TwoBlendEntryBlock* currentBlendBlock,
    const hkMatrix4f* compositeMatrices,
    const hclNSObjectSpaceDeformer::FloatComponent& positionAccess,
    const hclNSObjectSpaceDeformer::IgnoreComponent&,
    const hclNSObjectSpaceDeformer::IgnoreComponent&,
    const hclNSObjectSpaceDeformer::IgnoreComponent&)
{
    const char* pf = reinterpret_cast<const char*>(currentBlendBlock);
    Prefetch128(pf);
    Prefetch128(pf + 64);
    hclNSObjectSpaceDeformer::UnpackedBlockData posData(currentBlendValues->m_localPosition);
    const uint16_t* bones = currentBlendBlock->m_boneIndices;
    const uint8_t* weights = currentBlendBlock->m_boneWeights;
    hkSimdFloat32 inv255; inv255.m_real = _mm_set1_ps(1.0f / 255.0f);
    for (int v = 0; v < 16; v++) {
        uint16_t vertexIndex = currentBlendBlock->m_vertexIndices[v];
        hkVector4f pIn; posData.unpack(pIn);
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
        bones += 2;
        weights += 2;
        posData.next();
        positionAccess.store(vertexIndex, pOut);
    }
}
}   // namespace f4m_141e86440

// @f4 0x141e865c0
// hclObjectSpaceDeformer::_objectSpaceDeformBlock<hclObjectSpaceDeformer::LocalBlockUnpackedP,hclNSObjectSpaceDeformer::UnpackedBlockData,hclNSObjectSpaceDeformer::SIMDComponent,hclNSObjectSpaceDeformer   hclobjectspacedeformer.cxx:366
namespace f4m_141e865d0 {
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
            const unsigned int* index = &vertexIndex;
            const size_t offset = m_vectorBuffer.m_stride * size_t(*index);
            *reinterpret_cast<hkVector4f*>(offset + m_vectorBuffer.m_buffer) = value;
        }
    };
    struct IgnoreComponent;
    struct UnpackedBlockData;
}
class hclObjectSpaceDeformer
{
public:
    struct LocalBlockUnpackedP
    {
        hkVector4f m_localPosition[16];
    };

    struct FourBlendEntryBlock
    {
        hkUint16 m_vertexIndices[16];
        hkUint16 m_boneIndices[64];
        hkUint8 m_boneWeights[64];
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

// src: PC_PDB_2019 0x141e865d0
// Four-blend port of the matched two-blend sibling 0x141e86a80 (which builds on earlier contributors' analysis):
// one scaled-matrix temporary per bone, the 1/255 scale read inside the loop, and both walking pointers stepped
// before the transform.
template<>
void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
    hclObjectSpaceDeformer::LocalBlockUnpackedP, UnpackedBlockData, SIMDComponent, IgnoreComponent,
    IgnoreComponent, IgnoreComponent, hclObjectSpaceDeformer::FourBlendEntryBlock>(
    const LocalBlockUnpackedP* currentBlendValues, const FourBlendEntryBlock* currentBlendBlock,
    const hkMatrix4f* compositeMatrices, const SIMDComponent& positionAccess,
    const IgnoreComponent& normalAccess, const IgnoreComponent& tangentAccess,
    const IgnoreComponent& biTangentAccess)
{
    const FourBlendEntryBlock* const& block = currentBlendBlock;
    hkMath::forcePrefetch<sizeof(FourBlendEntryBlock)>(block);
    const hkUint16* bones = currentBlendBlock->m_boneIndices;
    const hkUint16* vertexIndices = currentBlendBlock->m_vertexIndices;
    const hkUint8* boneWeights = currentBlendBlock->m_boneWeights;
    LocalPositionReader reader;
    reader.m_position = currentBlendValues->m_localPosition;
    for (int i = 0; i < 16; ++i)
    {
        const hkMatrix4f& first = compositeMatrices[bones[0]];
        hkVector4f weights;
        const hkMatrix4f& second = compositeMatrices[bones[1]];
        const hkMatrix4f& third = compositeMatrices[bones[2]];
        const hkMatrix4f& fourth = compositeMatrices[bones[3]];
        const hkVector4f position = *reader.m_position;
        hkIntVector packed, unpacked;
        hkMatrix4f blend, contribution, contribution2, contribution3;
        packed.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
        unpacked.setSplit8To32(packed);
        unpacked.convertU32ToF32(weights);
        weights.mul(DAT_142e9bf00);
        blend.setMul(weights.getComponent<0>(), first);
        contribution.setMul(weights.getComponent<1>(), second);
        contribution2.setMul(weights.getComponent<2>(), third);
        contribution3.setMul(weights.getComponent<3>(), fourth);
        blend._add(contribution);
        blend._add(contribution2);
        blend._add(contribution3);
        bones += 4;
        boneWeights += 4;
        hkVector4f result;
        hkVector4f* out = &result;
        blend.transformPosition(position, *out);
        ++reader.m_position;
        positionAccess.store(vertexIndices[i], result);
    }
}
}   // namespace f4m_141e865d0

// @f4 0x141e86840
// hclObjectSpaceDeformer::_objectSpaceDeformBlock<hclObjectSpaceDeformer::LocalBlockUnpackedP,hclNSObjectSpaceDeformer::UnpackedBlockData,hclNSObjectSpaceDeformer::SIMDComponent,hclNSObjectSpaceDeformer   hclobjectspacedeformer.cxx:366
namespace f4m_141e86850 {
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
            const unsigned int* index = &vertexIndex;
            const size_t offset = m_vectorBuffer.m_stride * size_t(*index);
            *reinterpret_cast<hkVector4f*>(offset + m_vectorBuffer.m_buffer) = value;
        }
    };
    struct IgnoreComponent;
    struct UnpackedBlockData;
}
class hclObjectSpaceDeformer
{
public:
    struct LocalBlockUnpackedP
    {
        hkVector4f m_localPosition[16];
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

// src: PC_PDB_2019 0x141e86850
// Three-blend port of the matched two-blend sibling 0x141e86a80 (which builds on earlier contributors' analysis).
// Weights are three bytes converted one by one into (w0, w1, w2, 1) and scaled by 1/255; each extra bone gets its
// own scaled-matrix temporary. Declaring `weights` after the first matrix reference was found by the offline permuter.
template<>
void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
    hclObjectSpaceDeformer::LocalBlockUnpackedP, UnpackedBlockData, SIMDComponent, IgnoreComponent,
    IgnoreComponent, IgnoreComponent, hclObjectSpaceDeformer::ThreeBlendEntryBlock>(
    const LocalBlockUnpackedP* currentBlendValues, const ThreeBlendEntryBlock* currentBlendBlock,
    const hkMatrix4f* compositeMatrices, const SIMDComponent& positionAccess,
    const IgnoreComponent& normalAccess, const IgnoreComponent& tangentAccess,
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
        ++reader.m_position;
        positionAccess.store(vertexIndices[i], result);
    }
}
}   // namespace f4m_141e86850

// @f4 0x141e86a70
// hclObjectSpaceDeformer::_objectSpaceDeformBlock<hclObjectSpaceDeformer::LocalBlockUnpackedP,hclNSObjectSpaceDeformer::UnpackedBlockData,hclNSObjectSpaceDeformer::SIMDComponent,hclNSObjectSpaceDeformer   hclobjectspacedeformer.cxx:366
namespace f4m_141e86a80 {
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
            const unsigned int* index = &vertexIndex;
            const size_t offset = m_vectorBuffer.m_stride * size_t(*index);
            *reinterpret_cast<hkVector4f*>(offset + m_vectorBuffer.m_buffer) = value;
        }
    };
    struct IgnoreComponent;
    struct UnpackedBlockData;
}
class hclObjectSpaceDeformer
{
public:
    struct LocalBlockUnpackedP
    {
        hkVector4f m_localPosition[16];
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

// src: PC_PDB_2019 0x141e86a80
// Builds on earlier contributors' analysis (walking bone/weight pointers, int counter for m_vertexIndices) and the
// offline permuter's 17-row base; the struct-wrapped position pointer closed the register-allocation gap.
template<>
void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
    hclObjectSpaceDeformer::LocalBlockUnpackedP, UnpackedBlockData, SIMDComponent, IgnoreComponent,
    IgnoreComponent, IgnoreComponent, hclObjectSpaceDeformer::TwoBlendEntryBlock>(
    const LocalBlockUnpackedP* currentBlendValues, const TwoBlendEntryBlock* currentBlendBlock,
    const hkMatrix4f* compositeMatrices, const SIMDComponent& positionAccess,
    const IgnoreComponent& normalAccess, const IgnoreComponent& tangentAccess,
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
        ++reader.m_position;
        positionAccess.store(vertexIndices[i], result);
    }
}
}   // namespace f4m_141e86a80

// @f4 0x141e88f10
// hclObjectSpaceDeformer::_objectSpaceDeformOneBlendBlock<hclObjectSpaceDeformer::LocalBlockP,hclNSObjectSpaceDeformer::PackedBlockData,hclNSObjectSpaceDeformer::FloatComponent,hclNSObjectSpaceDeformer:   hclobjectspacedeformer.cxx:494
namespace f4m_141e88f20 {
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

    template <class BLOCK, class DATA, class POS, class NRM, class TAN, class BIT>
    static void _objectSpaceDeformOneBlendBlock(
        const BLOCK* currentBlendValues,
        const OneBlendEntryBlock* current1BlendBlock,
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
// src: PC_PDB_2019 0x141e88f20
template <>
void hclObjectSpaceDeformer::_objectSpaceDeformOneBlendBlock<
    hclObjectSpaceDeformer::LocalBlockP,
    hclNSObjectSpaceDeformer::PackedBlockData,
    hclNSObjectSpaceDeformer::FloatComponent,
    hclNSObjectSpaceDeformer::IgnoreComponent,
    hclNSObjectSpaceDeformer::IgnoreComponent,
    hclNSObjectSpaceDeformer::IgnoreComponent>(
    const LocalBlockP* currentBlendValues,
    const OneBlendEntryBlock* current1BlendBlock,
    const hkMatrix4f* compositeMatrices,
    const hclNSObjectSpaceDeformer::FloatComponent& positionAccess,
    const hclNSObjectSpaceDeformer::IgnoreComponent&,
    const hclNSObjectSpaceDeformer::IgnoreComponent&,
    const hclNSObjectSpaceDeformer::IgnoreComponent&)
{
    Prefetch128(current1BlendBlock);
    hclNSObjectSpaceDeformer::PackedBlockData posData(currentBlendValues->m_localPosition);
    const uint16_t* bones = current1BlendBlock->m_boneIndices;
    for (int v = 0; v < 16; v++) {
        uint16_t vertexIndex = current1BlendBlock->m_vertexIndices[v];
        const hkMatrix4f& m = compositeMatrices[*bones];
        hkVector4f pIn; posData.unpack(pIn);
        hkVector4f pOut; m.transformPosition(pIn, pOut);
        posData.next();
        bones++;
        positionAccess.store(vertexIndex, pOut);
    }
}
}   // namespace f4m_141e88f20

// @f4 0x141e89060
// hclObjectSpaceDeformer::_objectSpaceDeformOneBlendBlock<hclObjectSpaceDeformer::LocalBlockUnpackedP,hclNSObjectSpaceDeformer::UnpackedBlockData,hclNSObjectSpaceDeformer::FloatComponent,hclNSObjectSpac   hclobjectspacedeformer.cxx:494
namespace f4m_141e89070 {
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

    template <class BLOCK, class DATA, class POS, class NRM, class TAN, class BIT>
    static void _objectSpaceDeformOneBlendBlock(
        const BLOCK* currentBlendValues,
        const OneBlendEntryBlock* current1BlendBlock,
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
// src: PC_PDB_2019 0x141e89070
template <>
void hclObjectSpaceDeformer::_objectSpaceDeformOneBlendBlock<
    hclObjectSpaceDeformer::LocalBlockUnpackedP,
    hclNSObjectSpaceDeformer::UnpackedBlockData,
    hclNSObjectSpaceDeformer::FloatComponent,
    hclNSObjectSpaceDeformer::IgnoreComponent,
    hclNSObjectSpaceDeformer::IgnoreComponent,
    hclNSObjectSpaceDeformer::IgnoreComponent>(
    const LocalBlockUnpackedP* currentBlendValues,
    const OneBlendEntryBlock* current1BlendBlock,
    const hkMatrix4f* compositeMatrices,
    const hclNSObjectSpaceDeformer::FloatComponent& positionAccess,
    const hclNSObjectSpaceDeformer::IgnoreComponent&,
    const hclNSObjectSpaceDeformer::IgnoreComponent&,
    const hclNSObjectSpaceDeformer::IgnoreComponent&)
{
    Prefetch128(current1BlendBlock);
    hclNSObjectSpaceDeformer::UnpackedBlockData posData(currentBlendValues->m_localPosition);
    const uint16_t* bones = current1BlendBlock->m_boneIndices;
    for (int v = 0; v < 16; v++) {
        uint16_t vertexIndex = current1BlendBlock->m_vertexIndices[v];
        const hkMatrix4f& m = compositeMatrices[*bones];
        hkVector4f pIn; posData.unpack(pIn);
        hkVector4f pOut; m.transformPosition(pIn, pOut);
        posData.next();
        bones++;
        positionAccess.store(vertexIndex, pOut);
    }
}
}   // namespace f4m_141e89070

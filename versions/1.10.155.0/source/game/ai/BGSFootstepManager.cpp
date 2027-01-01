#include "f4_common.h"
#include <float.h>
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140e8f470
// BGSFootstepManager::ProcessEvent   bgsfootstepmanager.cpp:85
namespace f4m_140e8f480 {
// The engine's thread-local state word at .tls offset 0x9c0.  src: data in the executable
extern "C" { extern __declspec(thread) uint32_t etMemContextS; }

// The footstep reset.  src: traced callee
extern "C" void InitCachedFormData();

// The saved thread-local state.  src: reasoned name
struct TlsState {
    uint32_t m_uSaved;   // +0x00
};

// Runs the reset under a temporary thread-local state.  src: reasoned name
int BGSFootstepManager_ProcessEvent(void* self, uint32_t* a2)
{
    TlsState state;
    state.m_uSaved = etMemContextS;
    etMemContextS = 0x2e;

    if (*a2 == 2)
        InitCachedFormData();

    etMemContextS = state.m_uSaved;
    return 0;
}
}   // namespace f4m_140e8f480

// @f4 0x140e8f4c0
// BGSFootstepManager::IsFootstepEvent   bgsfootstepmanager.cpp:99
namespace f4m_140e8f4d0 {
extern char DAT_143795268[];
void BSTSetBase_GetIsElement(void*, unsigned __int64);

void BGSFootstepManager_IsFootstepEvent(void*, unsigned __int64 auiArg1)
{
	BSTSetBase_GetIsElement(DAT_143795268, auiArg1 + 8);
}
}   // namespace f4m_140e8f4d0

// @f4 0x140e8f4e0
// BGSFootstepManager::IsValidMidairFootstep   bgsfootstepmanager.cpp:107
namespace f4m_140e8f4f0 {
extern uint8_t DAT_143795298;
void* BSTSetBase_GetIsElement(void*);

void* BGSFootstepManager_IsValidMidairFootstep(void) {
    return BSTSetBase_GetIsElement(&DAT_143795298);
}
}   // namespace f4m_140e8f4f0

// @f4 0x140e8f940
// <lambda_c1bcd173dcbcd77def9afa440c2e39a4>::operator()   bgsfootstepmanager.cpp:31
namespace f4m_140e8f950 {
uint64_t BSFixedString_QLength(uint64_t);
uint64_t BSTScatterTableBase_SetAtImpl(uint64_t, uint64_t, uint64_t);

extern unsigned char DAT_143795270[];

uint32_t lambda_c1bcd173_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value41 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    if (!((static_cast<uint8_t>((value41 >> 5)) & 1) != 0)) {
        const uint64_t callResult261 = BSFixedString_QLength(arg2 + 0x20);
        if (!(static_cast<uint32_t>(callResult261) == 0)) {
            BSTScatterTableBase_SetAtImpl(reinterpret_cast<uintptr_t>(DAT_143795270), arg2 + 0x20, arg2 + 0x20);
        }
    }
    return 1;
}
}   // namespace f4m_140e8f950

// @f4 0x140e8f9a0
// <lambda_c1bcd173dcbcd77def9afa440c2e39a4>::<helper_func_cdecl>   bgsfootstepmanager.cpp:38
namespace f4m_140e8f9b0 {
uint64_t BSFixedString_QLength(uint64_t);
uint64_t BSTScatterTableBase_SetAtImpl(uint64_t, uint64_t, uint64_t);

extern unsigned char DAT_143795270[];

uint32_t lambda_c1bcd173(uint64_t arg1)
{
    const uint32_t value41 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if (!((static_cast<uint8_t>((value41 >> 5)) & 1) != 0)) {
        const uint64_t callResult261 = BSFixedString_QLength(arg1 + 0x20);
        if (!(static_cast<uint32_t>(callResult261) == 0)) {
            BSTScatterTableBase_SetAtImpl(reinterpret_cast<uintptr_t>(DAT_143795270), arg1 + 0x20, arg1 + 0x20);
        }
    }
    return 1;
}
}   // namespace f4m_140e8f9b0

// @f4 0x140e8fa20
// <lambda_53c48bf4ad6ee00103be9d377218b8a4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140e8fa30 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_53c48bf4_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e8fa30

// @f4 0x140e8fab0
// <lambda_e3e417693981250ab0cc18f6ad563056>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140e8fac0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_e3e41769_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140e8fac0

// @f4 0x140e8fad0
// <lambda_e3e417693981250ab0cc18f6ad563056>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140e8fae0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_e3e41769(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140e8fae0

// @f4 0x140e8fb00
// TESDataHandler::ForEachFormOfType<<lambda_c1bcd173dcbcd77def9afa440c2e39a4> >   tesdatahandler.h:413
namespace f4m_140e8fb10 {
struct TESForm {
    bool IsDeleted() const { return ((flags >> 5) & 1) != 0; }

    uint8_t unk00[0x10];
    uint32_t flags;
    uint8_t unk14[0xc];
    uint8_t extra[0x10];
};

struct ExtraList;
int32_t BSFixedString_QLength(ExtraList* list);
extern uint8_t DAT_143795270;
void BSTScatterTableBase_SetAtImpl(uint8_t* registry, ExtraList* first, ExtraList* second);

struct FormArray {
    struct iterator {
        explicit iterator(TESForm** p) : current(p) {}
        bool operator!=(const iterator& other) const { return current != other.current; }
        iterator& operator++() { ++current; return *this; }
        TESForm* operator*() const { return *current; }
        TESForm** current;
    };
    iterator begin() { return iterator(size == 0 ? 0 : data); }
    iterator end() { return iterator(size == 0 ? 0 : data + size); }

    TESForm** data;
    uint32_t capacity;
    uint32_t unk0c;
    uint32_t size;
    uint32_t unk14;
};

struct FormGroups {
    void TESDataHandler_ForEachFormOfType(int32_t group);

    uint8_t unk00[0x68];
    FormArray groups[1];
};

// Registers the extra data of every live form in the group.
void FormGroups::TESDataHandler_ForEachFormOfType(int32_t group) {
    FormArray& forms = groups[group];
    for (FormArray::iterator it = forms.begin(), last = forms.end(); it != last; ++it) {
        TESForm* form = *it;
        if (form && !form->IsDeleted()) {
            ExtraList* extra = reinterpret_cast<ExtraList*>(form->extra);
            if (BSFixedString_QLength(extra)) {
                BSTScatterTableBase_SetAtImpl(&DAT_143795270, extra, extra);
            }
        }
    }
}
}   // namespace f4m_140e8fb10

// @f4 0x140e8fb90
// BSTArray<BSTEventSink<BGSFootstepEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BGSFootstepEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140e8fba0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140e8fba0

// @f4 0x140e8fbb0
// BSTEventSource<BGSFootstepEvent>::BSTEventSource<BGSFootstepEvent>   bstevent.h:126
namespace f4m_140e8fbc0 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140E8FBC0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140E8FBC0();
};

// Starts unlocked with empty lists.
LockedLists140E8FBC0::LockedLists140E8FBC0() : flag(false)
{
}
}   // namespace f4m_140e8fbc0

// @f4 0x140e8fc90
// BSTArray<BSTEventSink<BGSFootstepEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BGSFootstepEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140e8fca0 {
struct BSTEventSinkBGSFootstepEvent;  // BSTEventSink<BGSFootstepEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BGSFootstepEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSFootstepEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBGSFootstepEventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140e8fca0

// @f4 0x140e8fcd0
// BSTEventSource<BGSFootstepEvent>::~BSTEventSource<BGSFootstepEvent>
namespace f4m_140e8fce0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140e8fce0

// @f4 0x140e8fda0
// BGSFootstepManager::`scalar deleting destructor'
namespace f4m_140e8fdb0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BGSFootstepManager;

void BGSFootstepManager_dtor(BGSFootstepManager* object);  // BGSFootstepManager's destructor

// src: RTTI (slot 0 of BGSFootstepManager's vtable, .?AVBGSFootstepManager@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BGSFootstepManager* object, unsigned int flags)
{
    BGSFootstepManager_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140e8fdb0

// @f4 0x142aa91f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142aa9200 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142aa9200

// @f4 0x142aa9200
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142aa9210 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142aa9210

// @f4 0x142aa9210
// `anonymous namespace'::`dynamic initializer for 'ValidFootstepTags''   bgsfootstepmanager.cpp:20
namespace f4m_142aa9220 {
void destroy_ValidFootstepTags();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_ValidFootstepTags()
{
    atexit_f(destroy_ValidFootstepTags);
}
}   // namespace f4m_142aa9220

// @f4 0x142aa9220
// `anonymous namespace'::`dynamic initializer for 'ValidMidairTags''   bgsfootstepmanager.cpp:21
namespace f4m_142aa9230 {
void destroy_ValidMidairTags();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_ValidMidairTags()
{
    atexit_f(destroy_ValidMidairTags);
}
}   // namespace f4m_142aa9230

// @f4 0x142bdfea0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bdfeb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bdfeb0

// @f4 0x142bdfeb0
// `anonymous namespace'::`dynamic atexit destructor for 'ValidFootstepTags''
namespace f4m_142bdfec0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143795270;
void BSTScatterTableBase_dtor(void *object);

void destroy_ValidFootstepTags() { BSTScatterTableBase_dtor(&DAT_143795270); }
}   // namespace f4m_142bdfec0

// @f4 0x142bdfec0
// `anonymous namespace'::`dynamic atexit destructor for 'ValidMidairTags''
namespace f4m_142bdfed0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437952a0;
void BSTScatterTableBase_dtor(void *object);

void destroy_ValidMidairTags() { BSTScatterTableBase_dtor(&DAT_1437952a0); }
}   // namespace f4m_142bdfed0

#include "f4_common.h"
#include <intrin.h>

// @f4 0x1406598d0
// Sun::GetSunOcclusionPercent   sun.cpp:576
namespace f4m_1406598e0 {
struct Object_1406598e0;
struct Object2_1406598e0;

struct Object_1406598e0
{
    uint8_t pad0[0x50];
    Object2_1406598e0* m50; // +0x50
};

struct Object2_1406598e0
{
    uint8_t pad0[0x60];
    float m60; // +0x60
};

extern __declspec(thread) int etMemContextS;

float Sun_GetSunOcclusionPercent(Object_1406598e0* apArg1)
{
    int value = etMemContextS;
    etMemContextS = 0x5a;
    if (apArg1->m50 != 0)
    {
        float value3 = apArg1->m50->m60;
        etMemContextS = value;
        return value3;
    }
    etMemContextS = value;
    return 0.0f;
}
}   // namespace f4m_1406598e0

// @f4 0x140659920
// Sun::CalcDirectionalAmbient   sun.cpp:636
namespace f4m_140659930 {
struct Color32_140659930 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t value;             
};

struct Float3_140659930 {
    float x;
    float y;
    float z;
};

void Sun_CalcDirectionalAmbient(Float3_140659930* out, const Float3_140659930* scale, const Color32_140659930* color)
{
    uint32_t packed = color->value;
    const float inv255 = 0.0078125f;

    out->x = (float)(packed >> 24) * scale->x * inv255;
    out->y = (float)((packed >> 16) & 0xFF) * scale->y * inv255;
    out->z = (float)((packed >> 8) & 0xFF) * scale->z * inv255;
}
}   // namespace f4m_140659930

// @f4 0x140659ac0
// Sun::~Sun   sun.cpp:87
namespace f4m_140659ad0 {
struct Sun;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;

struct Sun
{
    void* m0; // +0x0
    Object2* m8; // +0x8
    Object3* m10; // +0x10
    Object4* m18; // +0x18
    Object5* m20; // +0x20
    Object6* m28; // +0x28
    Object7* m30; // +0x30
    Object8* m38; // +0x38
    Object9* m40; // +0x40
    uint8_t pad48[0x8];
    Object10* m50; // +0x50
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object7
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object8
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object9
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object10
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern unsigned char DAT_142cc02f0[];
void SkyObject_dtor(void*);

void Sun_dtor(Sun* apThis)
{
    apThis->m0 = DAT_142cc02f0;
    if (apThis->m8 != 0)
    {
        Object2* value = apThis->m8;
        apThis->m8 = 0;
        long count0 = _InterlockedDecrement((long*)&value->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    if (apThis->m10 != 0)
    {
        Object3* value3 = apThis->m10;
        apThis->m10 = 0;
        if (_InterlockedDecrement((long*)&value3->m8) == 0)
        {
            value3->vf1();
        }
    }
    if (apThis->m18 != 0)
    {
        Object4* value5 = apThis->m18;
        apThis->m18 = 0;
        if (_InterlockedDecrement((long*)&value5->m8) == 0)
        {
            value5->vf1();
        }
    }
    if (apThis->m20 != 0)
    {
        Object5* value7 = apThis->m20;
        apThis->m20 = 0;
        if (_InterlockedDecrement((long*)&value7->m8) == 0)
        {
            value7->vf1();
        }
    }
    if (apThis->m28 != 0)
    {
        Object6* value9 = apThis->m28;
        apThis->m28 = 0;
        if (_InterlockedDecrement((long*)&value9->m8) == 0)
        {
            value9->vf1();
        }
    }
    if (apThis->m30 != 0)
    {
        Object7* value11 = apThis->m30;
        apThis->m30 = 0;
        if (_InterlockedDecrement((long*)&value11->m8) == 0)
        {
            value11->vf1();
        }
    }
    if (apThis->m38 != 0)
    {
        Object8* value13 = apThis->m38;
        apThis->m38 = 0;
        if (_InterlockedDecrement((long*)&value13->m8) == 0)
        {
            value13->vf1();
        }
    }
    if (apThis->m40 != 0)
    {
        Object9* value15 = apThis->m40;
        apThis->m40 = 0;
        if (_InterlockedDecrement((long*)&value15->m8) == 0)
        {
            value15->vf1();
        }
    }
    if (apThis->m50 != 0)
    {
        Object10* value17 = apThis->m50;
        apThis->m50 = 0;
        if (_InterlockedDecrement((long*)&value17->m8) == 0)
        {
            value17->vf1();
        }
    }
    if (apThis->m50 != 0)
    {
        Object10* value19 = apThis->m50;
        if (_InterlockedDecrement((long*)&apThis->m50->m8) == 0)
        {
            value19->vf1();
        }
    }
    if (apThis->m40 != 0)
    {
        Object9* value21 = apThis->m40;
        if (_InterlockedDecrement((long*)&apThis->m40->m8) == 0)
        {
            value21->vf1();
        }
    }
    if (apThis->m38 != 0)
    {
        Object8* value23 = apThis->m38;
        if (_InterlockedDecrement((long*)&apThis->m38->m8) == 0)
        {
            value23->vf1();
        }
    }
    if (apThis->m30 != 0)
    {
        Object7* value25 = apThis->m30;
        if (_InterlockedDecrement((long*)&apThis->m30->m8) == 0)
        {
            value25->vf1();
        }
    }
    if (apThis->m28 != 0)
    {
        Object6* value27 = apThis->m28;
        if (_InterlockedDecrement((long*)&apThis->m28->m8) == 0)
        {
            value27->vf1();
        }
    }
    if (apThis->m20 != 0)
    {
        Object5* value29 = apThis->m20;
        if (_InterlockedDecrement((long*)&apThis->m20->m8) == 0)
        {
            value29->vf1();
        }
    }
    if (apThis->m18 != 0)
    {
        Object4* value31 = apThis->m18;
        if (_InterlockedDecrement((long*)&apThis->m18->m8) == 0)
        {
            value31->vf1();
        }
    }
    if (apThis->m10 != 0)
    {
        Object3* value33 = apThis->m10;
        if (_InterlockedDecrement((long*)&apThis->m10->m8) == 0)
        {
            value33->vf1();
        }
    }
    SkyObject_dtor(apThis);
}
}   // namespace f4m_140659ad0

// @f4 0x140659c90
// Sun::GetIntensity   sun.cpp:602
namespace f4m_140659ca0 {
// Opaque descriptor object identified by address.
struct TypeDescriptor {
    char opaque;
};

extern TypeDescriptor BSSkyShaderProperty_ms_RTTI;

// Interface whose third virtual slot answers the type query.
struct IQueryable {
    virtual void slotZero() = 0;
    virtual void slotOne() = 0;
    virtual TypeDescriptor* getType() = 0;
};

// Object with the interface vtable at offset zero and a float payload.
struct QueryObject : IQueryable {
    char padding[0x74];
    float value;
};

// Intermediate object holding the queryable pointer.
struct Holder {
    char padding[0x138];
    QueryObject* queryable;
};

// Owning object holding the intermediate pointer.
struct Owner {
    char padding[0x30];
    Holder* holder;
};

float Sun_GetIntensity(Owner* self) {
    if (self->holder->queryable != nullptr &&
        self->holder->queryable->getType() == &BSSkyShaderProperty_ms_RTTI &&
        self->holder->queryable != nullptr)
        return self->holder->queryable->value;
    return 0.0f;
}
}   // namespace f4m_140659ca0

// @f4 0x14065b9c0
// Sun::RemoveTextures   sun.cpp:611
namespace f4m_14065b9d0 {
struct TypeNode_14065b9d0 {
    uint64_t unk00;                             
    TypeNode_14065b9d0* next;                   
};

extern TypeNode_14065b9d0 BSSkyShaderProperty_ms_RTTI;

struct FixedString_14065b9d0 {
    uint64_t unk00;
};

extern FixedString_14065b9d0 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern char DAT_142c4bb83;
extern uint64_t QEmptyString_2_destroy_empty;

void BSFixedString_ctor(FixedString_14065b9d0* destination, const char* text);
void atexit_f(void* target);
void BSFixedString_op_assign(void* destination, const FixedString_14065b9d0* string);

struct RefObject_14065b9d0 {
    virtual void unk00_14065b9d0() = 0;
    virtual void release_14065b9d0() = 0;
    long refCount;                              

    __forceinline void DecRef()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            release_14065b9d0();
    }
};

struct Holder_14065b9d0 {
    virtual void unk00_14065b9d0() = 0;
    virtual void unk08_14065b9d0() = 0;
    virtual TypeNode_14065b9d0* unk10_14065b9d0() = 0;
    uint8_t unk08Data[0x78];                    
    RefObject_14065b9d0* ref;                   
    uint8_t unk88[0x10];                        
    uint64_t unk98;                             
};

struct Intermediate_14065b9d0 {
    uint8_t unk00[0x138];
    Holder_14065b9d0* target;
};

struct Object_14065b9d0 {
    uint8_t unk00[0x20];
    Intermediate_14065b9d0* primary;
    uint8_t pad28[0x8];
    Intermediate_14065b9d0* secondary;
};

static __forceinline bool IsMatchingType_14065b9d0(Holder_14065b9d0* holder)
{
    TypeNode_14065b9d0* node = holder->unk10_14065b9d0();
    while (node != 0) {
        if (node == &BSSkyShaderProperty_ms_RTTI)
            return true;
        node = node->next;
    }
    return false;
}

static __forceinline void EnsureMarkerString_14065b9d0()
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(&QEmptyString_2_destroy_empty);
    }
}

static __forceinline void ProcessHolder_14065b9d0(Holder_14065b9d0* holder)
{
    if (holder != 0) {
        Holder_14065b9d0* selected = IsMatchingType_14065b9d0(holder) ? holder : 0;
        if (selected != 0) {
            RefObject_14065b9d0* ref = selected->ref;
            if (ref != 0) {
                selected->ref = 0;
                ref->DecRef();
            }
            EnsureMarkerString_14065b9d0();
            BSFixedString_op_assign((FixedString_14065b9d0*)&selected->unk98, &DAT_1458d4170);
        }
    }
}

void Sun_RemoveTextures(Object_14065b9d0* object)
{
    ProcessHolder_14065b9d0(object->primary->target);
    ProcessHolder_14065b9d0(object->secondary->target);
}
}   // namespace f4m_14065b9d0

// @f4 0x14065bb60
// Sun::SetAccumulator   sun.cpp:645
namespace f4m_14065bb70 {
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x50.  src: reasoned name
struct Holder {
    char unknown000[0x50];
    RefObject* object;

    void Sun_SetAccumulator(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
void Holder::Sun_SetAccumulator(RefObject* other)
{
    RefObject* old = object;
    if (old != other) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_14065bb70

// @f4 0x14065bba0
// <lambda_0588c63f850719324a0bca8d7218544b>::<lambda_0588c63f850719324a0bca8d7218544b>   bsqueuedresourcecollection.h:216
namespace f4m_14065bbb0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_0588c63f_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14065bbb0

// @f4 0x14065bbb0
// <lambda_0588c63f850719324a0bca8d7218544b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14065bbc0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_0588c63f_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14065bbc0

// @f4 0x14065bc30
// <lambda_03a2ea4f51639600247d253a83614ad4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14065bc40 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_03a2ea4f_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14065bc40

// @f4 0x14065bcc0
// <lambda_43c268cffd89d43fcb264e48798ac9b4>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14065bcd0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_43c268cf_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14065bcd0

// @f4 0x14065bd10
// <lambda_43c268cffd89d43fcb264e48798ac9b4>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14065bd20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_43c268cf(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14065bd20

// @f4 0x14065bd90
// <lambda_109c0dd0f5366910e1fc8b7103ed02d1>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14065bda0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_109c0dd0_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14065bda0

// @f4 0x14065bdb0
// <lambda_109c0dd0f5366910e1fc8b7103ed02d1>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14065bdc0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_109c0dd0(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14065bdc0

// @f4 0x14065bee0
// Sun::`scalar deleting destructor'
namespace f4m_14065bef0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void Sun_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* Sun_scalar_deleting_destructor(void* object, uint32_t flags)
{
    Sun_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14065bef0

// @f4 0x1429dbae0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429dbaf0 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_1429dbaf0

// @f4 0x1429dbb10
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429dbb20 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429dbb20

// @f4 0x1429dbb20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429dbb30 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429dbb30

// @f4 0x1429dbb30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_1429dbb40 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429dbb40

// @f4 0x1429dbb40
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429dbb50 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429dbb50

// @f4 0x1429dbb50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429dbb60 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429dbb60

// @f4 0x1429dbfc0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429dbfd0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429dbfd0

// @f4 0x142b71720
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b71730 {
struct ObjectReference
{
    virtual ~ObjectReference();
    virtual void DeleteThis();

    volatile long handleAndReferences;
};

struct HandleEntry
{
    ObjectReference* reference;
    uint32_t generation;
};

extern HandleEntry DAT_1438cd038[0x200000];

void destroy_HandleEntries()
{
    int32_t index = 0x1fffff;
    HandleEntry* cursor = DAT_1438cd038 + (index + 1);
    do
    {
        ObjectReference* reference = (--cursor)->reference;
        if (reference)
        {
            const long count = _InterlockedExchangeAdd(&reference->handleAndReferences, -1) - 1;
            if (!(count & 0x3ff))
                reference->DeleteThis();
        }
    }
    while (--index >= 0);
}
}   // namespace f4m_142b71730

// @f4 0x142b71780
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b71790 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b71790

// @f4 0x142b71790
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142b717a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b717a0

// @f4 0x142b717a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b717b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b717b0

// @f4 0x142b717b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b717c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b717c0

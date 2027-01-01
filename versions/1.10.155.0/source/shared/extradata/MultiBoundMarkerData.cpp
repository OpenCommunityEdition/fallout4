#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1400ded90
// MultiBoundMarkerData::MultiBoundMarkerData   multiboundmarkerdata.cpp:45
namespace f4m_1400ded90 {
extern float MultiBoundMarkerData_DefHalfExtents;
extern float DAT_1436d3fbc;
extern float DAT_1436d3fc0;

uint64_t MultiBoundMarkerData_ctor(uint64_t arg1)
{
    const float value1 = MultiBoundMarkerData_DefHalfExtents;
    *reinterpret_cast<float*>(arg1) = value1;
    const float value3 = DAT_1436d3fbc;
    *reinterpret_cast<float*>(arg1 + 0x4) = value3;
    const float value5 = DAT_1436d3fc0;
    *reinterpret_cast<float*>(arg1 + 0x8) = value5;
    return arg1;
}
}   // namespace f4m_1400ded90

// @f4 0x1400dedc0
// MultiBoundMarkerData::Load   multiboundmarkerdata.cpp:65
namespace f4m_1400dedc0 {
uint32_t TESFile_GetTESChunk(void*);
void TESFile_GetChunkData(void*, void*, uint32_t);

bool MultiBoundMarkerData_Load(void* object, void* object2)
{
    if (object2 != 0) {
        if (TESFile_GetTESChunk(object2) == 0x4f424d58) {
            TESFile_GetChunkData(object2, object, 12);
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1400dedc0

// @f4 0x1400dee50
// MultiBoundMarkerData::Copy   multiboundmarkerdata.cpp:104
namespace f4m_1400dee50 {
struct Point1400dee50 {
    float x;
    float y;
    float z;
};

// Copies the point when there is one.
void MultiBoundMarkerData_Copy(Point1400dee50* destination, const Point1400dee50* source)
{
    if (source) {
        destination->x = source->x;
        destination->y = source->y;
        destination->z = source->z;
    }
}
}   // namespace f4m_1400dee50

// @f4 0x1400deeb0
// MultiBoundMarkerData::DrawMultiBound   multiboundmarkerdata.cpp:123
namespace f4m_1400deeb0 {
// Returns zero.
int MultiBoundMarkerData_DrawMultiBound()
{
    return 0;
}
}   // namespace f4m_1400deeb0

// @f4 0x1400df9f0
// <lambda_16439753e3db587b32d33f81e2512a13>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1400df9f0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_16439753_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400df9f0

// @f4 0x1400dfa70
// <lambda_86adb0f9bfc40322969026a47fa79467>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1400dfa70 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_86adb0f9_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400dfa70

// @f4 0x1400dfb00
// <lambda_de4ff7ce17f1f1157fb70cdabc7c1fd3>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1400dfb00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_de4ff7ce_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1400dfb00

// @f4 0x1400dfb50
// <lambda_de4ff7ce17f1f1157fb70cdabc7c1fd3>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1400dfb50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_de4ff7ce(ManagedObject* const& object)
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
}   // namespace f4m_1400dfb50

// @f4 0x1400dfbd0
// <lambda_9a1aba189b796706f5d77f0b72863c83>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1400dfbd0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_9a1aba18_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1400dfbd0

// @f4 0x1400dfbf0
// <lambda_9a1aba189b796706f5d77f0b72863c83>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1400dfbf0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_9a1aba18(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1400dfbf0

// @f4 0x1400dfc20
// BSMultiBoundAABB::operator new   bsmultiboundaabb.h:49
namespace f4m_1400dfc20 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSMultiBoundAABB_op_new(uint64_t size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, size, 16, true);
}
}   // namespace f4m_1400dfc20

// @f4 0x1400dfc70
// NiPointer<BSMultiBoundShape>::operator=   nismartpointer.h:155
namespace f4m_1400dfc70 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1400dfc70

// @f4 0x1400dfdc0
// BSMultiBoundNode::SetMultiBound   bsmultiboundnode.h:63
namespace f4m_1400dfdc0 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

struct RefHolder140 {
    NiRefObject*& GetObject() { return *reinterpret_cast<NiRefObject**>(reinterpret_cast<uint8_t*>(this) + 0x140); }

    void BSMultiBoundNode_SetMultiBound(NiRefObject* object);
};

// Replaces the held object pointer, adjusting both reference counts.
void RefHolder140::BSMultiBoundNode_SetMultiBound(NiRefObject* object)
{
    NiRefObject*& slot = GetObject();
    NiRefObject* old = slot;
    if (old != object) {
        if (object)
            _InterlockedIncrement(&object->refCount);
        slot = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_1400dfdc0

// @f4 0x1400dfe00
// BSMultiBound::SetShape   bsmultibound.h:63
namespace f4m_1400dfe00 {
struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct Holder
{
    uint8_t unknown000[0x18];
    RefCounted* current;
};

void BSMultiBound_SetShape(Holder* holder, RefCounted* object)
{
    RefCounted* previous = holder->current;
    if (previous != object)
    {
        if (object != NULL)
            _InterlockedIncrement(&object->refCount);
        holder->current = object;
        if (previous != NULL)
        {
            if (_InterlockedDecrement(&previous->refCount) == 0)
                previous->unknown008();
        }
    }
}
}   // namespace f4m_1400dfe00

// @f4 0x1429a7700
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429a7710 {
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
}   // namespace f4m_1429a7710

// @f4 0x1429a7730
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429a7740 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429a7740

// @f4 0x1429a7740
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429a7750 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429a7750

// @f4 0x1429a7750
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429a7760 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429a7760

// @f4 0x142b551a0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b551b0 {
class BSHandleRefObject142b551b0 {
public:
    virtual ~BSHandleRefObject142b551b0();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b551b0 {
    BSHandleRefObject142b551b0* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b551b0 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b551b0()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b551b0* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b551b0* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b551b0

// @f4 0x142b55200
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b55210 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b55210

// @f4 0x142b55210
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b55220 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b55220

#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x140645910
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_140645920 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140645920

// @f4 0x140645970
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_140645980 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int lambda_8070c6ed_op_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_140645980

// @f4 0x1406465f0
// Clouds::ClearTransTextures   clouds.cpp:236
namespace f4m_140646600 {
// addr: 0x140646600
// src: PC_PDB_2019 0x140646600
// src: reasoned layout
// Clouds::ClearTransTextures
//
// Give back the transparency texture of every active cloud layer: drop the
// texture database handle, release the layer's texture pointer and reset the
// transparency slot of the shader property of the layer's geometry.

struct EntryBase_140646600
{
    char unknown000[1];
};

// One recycle queue of the texture entry database.
struct EntryQueue_140646600
{
    void* pFirst;    // 0x00
    void* pLast;     // 0x08
    void* pEnd;      // 0x10
};

// The texture entry database: its ring of recycle queues and the index of the
// current queue.
struct EntryDB_140646600
{
    uint8_t aucUnk00[0x22700];
    EntryQueue_140646600 aQueues[64];   // 0x22700
    uint32_t uiQueueIndex;              // 0x22d00
};

bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryBase_140646600* apEntry);
void BSResource_EntryQueue_Push(EntryQueue_140646600* apQueue, EntryBase_140646600* apEntry);

extern EntryDB_140646600* DAT_1458d0800;

// A reference-counted engine object.
class NiRefObject_140646600
{
public:
    virtual void Unused00();     // 0x00
    virtual void DeleteThis();   // 0x08

    void DecRef()
    {
        uint32_t uiNewCount = _InterlockedDecrement(&m_uiRefCount);
        if (uiNewCount == 0)
            DeleteThis();
    }

    long m_uiRefCount;           // 0x08
};

// A counted texture pointer.
struct TexturePointer_140646600
{
    void SetNull()
    {
        if (m_pObject != 0)
        {
            NiRefObject_140646600* pObject = m_pObject;
            m_pObject = 0;
            pObject->DecRef();
        }
    }

    NiRefObject_140646600* m_pObject;
};

// A texture database handle: the entry it holds and the release path that
// hands the entry back to the previous recycle queue of the database.
struct TransTextureHandle_140646600
{
    void Release()
    {
        EntryBase_140646600* pEntry = m_pEntry;
        if (pEntry != 0)
        {
            m_pEntry = 0;
            EntryDB_140646600* pDB = DAT_1458d0800;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pEntry))
            {
                uint32_t uiPrev = pDB->uiQueueIndex + 63;
                uiPrev = ((uiPrev & 63) ? uiPrev : uiPrev) & 63;
                BSResource_EntryQueue_Push(&pDB->aQueues[uiPrev], pEntry);
            }
        }
    }

    EntryBase_140646600* m_pEntry;    // 0x00
};

// The shader property of a cloud layer: the transparency texture it shows and
// the slot that texture was bound to.
struct ShaderProperty_140646600
{
    uint8_t aucUnk00[0x88];
    TexturePointer_140646600 spTexture;     // 0x88
    uint8_t aucUnk90[0x10];
    uint32_t uiTextureSlot;                 // 0xa0
};

// A cloud layer's geometry.
struct Geometry_140646600
{
    uint8_t aucUnk00[0x138];
    ShaderProperty_140646600* pShaderProperty;  // 0x138
};

class Clouds_140646600
{
public:
    void Clouds_ClearTransTextures();

    uint8_t aucUnk00[0x10];                             // 0x000
    Geometry_140646600* spClouds[32];                   // 0x010
    TransTextureHandle_140646600 hTransTexture[32];     // 0x110
    TexturePointer_140646600 spTransTexture[32];        // 0x210
    float pColors[32][3];                               // 0x310
    float fAlpha[32];                                   // 0x490
    uint16_t usNumLayers;                               // 0x510
    bool bForceUpdate;                                  // 0x512
};

void Clouds_140646600::Clouds_ClearTransTextures()
{
    for (int i = 0; i < usNumLayers; i++)
    {
        hTransTexture[i].Release();
        spTransTexture[i].SetNull();

        Geometry_140646600* pGeometry = spClouds[i];
        if (pGeometry != 0)
        {
            ShaderProperty_140646600* pShaderProperty = pGeometry->pShaderProperty;
            pShaderProperty->spTexture.SetNull();
            pShaderProperty->uiTextureSlot = 0;
        }
    }
}
}   // namespace f4m_140646600

// @f4 0x140646940
// <lambda_ffe0791ac08b8f44ca3f7fb929342b1e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140646950 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_ffe0791a_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140646950

// @f4 0x1406469c0
// <lambda_0fb60b51985f0c414a7a50c181e59d05>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406469d0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_0fb60b51_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1406469d0

// @f4 0x140646a50
// <lambda_4fa8d12b3a6a9a6ccee2e3c4b85d7045>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140646a60 {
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

bool lambda_4fa8d12b_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140646a60

// @f4 0x140646aa0
// <lambda_4fa8d12b3a6a9a6ccee2e3c4b85d7045>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140646ab0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4fa8d12b(ManagedObject* const& object)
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
}   // namespace f4m_140646ab0

// @f4 0x140646b20
// <lambda_c973a2c33758a5bc6141853a018753c4>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140646b30 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_c973a2c3_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140646b30

// @f4 0x140646b40
// <lambda_c973a2c33758a5bc6141853a018753c4>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140646b50 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_c973a2c3(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140646b50

// @f4 0x140646bb0
// Clouds::`scalar deleting destructor'
namespace f4m_140646bc0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void Clouds_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* Clouds_scalar_deleting_destructor(void* object, uint32_t flags)
{
    Clouds_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140646bc0

// @f4 0x140646da0
// BSSkyShaderProperty::SetTexture   bsskyshaderproperty.h:71
namespace f4m_140646db0 {
extern "C" void BSSkyShaderProperty_SetTexture(void* self, uint32_t index, void* value)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    void** slot = reinterpret_cast<void**>(base + 0x80 + static_cast<uint64_t>(index) * 8);
    void* old = *slot;
    if (old == value) {
        return;
    }
    if (value != nullptr) {
        _InterlockedIncrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(value) + 8));
    }
    *slot = value;
    if (old != nullptr) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(old) + 8)) == 0) {
            void** vtable = *reinterpret_cast<void***>(old);
            reinterpret_cast<void(*)(void*)>(vtable[1])(old);
        }
    }
}
}   // namespace f4m_140646db0

// @f4 0x140646de0
// BSSkyShaderProperty::SetTextureFile   bsskyshaderproperty.h:63
namespace f4m_140646df0 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void BSFixedString_op_assign(void*);

void BSSkyShaderProperty_SetTextureFile(Object* apArg1)
{
    BSFixedString_op_assign(&apArg1->m98);
}
}   // namespace f4m_140646df0

// @f4 0x140646df0
// Clouds::ZeroGeo   clouds.h:56
namespace f4m_140646e00 {
struct RefCountedObject
{
    virtual void Unk00();
    virtual void Release();

    long refCount;
};

struct SlotTable
{
    uint8_t unk00[0x10];
    RefCountedObject* slots[0x20];
};

void Clouds_ZeroGeo(SlotTable* table)
{
    for (int i = 0; i < 0x20; ++i)
    {
        RefCountedObject* object = table->slots[i];
        if (object != 0)
        {
            table->slots[i] = 0;
            long count0 = _InterlockedDecrement(&object->refCount);
            if (count0 == 0)
                object->Release();
        }
    }
}
}   // namespace f4m_140646e00

// @f4 0x1429da220
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429da230 {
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
}   // namespace f4m_1429da230

// @f4 0x1429da250
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429da260 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429da260

// @f4 0x1429da260
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429da270 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429da270

// @f4 0x1429da270
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429da280 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429da280

// @f4 0x1429da280
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429da290 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429da290

// @f4 0x142b70880
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b70890 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142b70890() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142b70890

// @f4 0x142b708e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b708f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b708f0

// @f4 0x142b708f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b70900 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b70900

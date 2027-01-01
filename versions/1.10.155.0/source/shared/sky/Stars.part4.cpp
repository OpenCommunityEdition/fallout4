#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x140658e10
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_140658e20 {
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
}   // namespace f4m_140658e20

// @f4 0x140658e70
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_140658e80 {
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
}   // namespace f4m_140658e80

// @f4 0x140658eb0
// Stars::Stars   stars.cpp:54
namespace f4m_140658ec0 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 u10;
	unsigned int u18;
};
extern void* DAT_142cc0260[];
void SkyObject_ctor(Object* apThis);

Object* Stars_ctor(Object* apThis)
{
	SkyObject_ctor(apThis);
	apThis->pVtable = DAT_142cc0260;
	apThis->u10 = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_140658ec0

// @f4 0x140658fb0
// Stars::Init   stars.cpp:76
namespace f4m_140658fc0 {
void SkyObject_InitSkyObj();

void Stars_Init(void)
{
    SkyObject_InitSkyObj();
    return;
}
}   // namespace f4m_140658fc0

// @f4 0x1406593d0
// Stars::LoadGeometry   stars.cpp:90
namespace f4m_1406593e0 {
// Stars geometry handle shared with the model database.
extern unsigned char DAT_1459dba38[];

// Releases the model handle before a new request. // src: PDB 1.10.155
extern void BSResource_RHandleType_op_assign(void* aHandle, void* aValue);

// BSModelDB::Request: filename, destination handle, arguments, full path flag. // src: PDB 1.10.155
extern void BSModelDB_Request(const char* aFilename, void* aHandle, void* aArgs, unsigned int aFullPath);

struct NiNode;

// SkyObject layout up to the root node pointer. // src: PDB 1.10.155
struct SkyObject
{
    void* VTable;
    NiNode* spRoot;
};

// Stars layout: the stars node follows the inherited root node. // src: PDB 1.10.155
struct Stars : SkyObject
{
    NiNode* spStars;
    float fAlpha;
};

// NiNode layout up to the object flags and the detach virtual. // src: PDB 1.10.155
struct NiNode
{
    void* VTable;
    char Reserved[0x100];
    unsigned __int64 Flags;
};

// Vtable slots used by NiNode for detaching a child. // src: PDB 1.10.155
struct NiNodeVTable
{
    char Slots[0x1E8];
    void (*DetachChild_2)(NiNode* aParent, NiNode* aChild);
};

// Arguments passed to the model database request. // src: PDB 1.10.155
// The request header zeroes one 64-bit word; the following flag byte is
// updated in place by the database request.
struct ModelRequestArgs
{
    unsigned __int64 eLODFadeMult;
};

struct ModelRequestFlags
{
    unsigned __int64 eLODFadeMult;
    unsigned char Flags;
};

// Stars::LoadGeometry // src: PDB 1.10.155
void Stars_LoadGeometry(Stars* aStars, const char* apFilename)
{
    if (apFilename != nullptr && *apFilename != 0)
    {
        BSResource_RHandleType_op_assign(DAT_1459dba38, nullptr);

        ModelRequestArgs args = {};
        ModelRequestFlags* request = (ModelRequestFlags*)&args;
        request->Flags = (request->Flags & 0xED) | 0x2D;

        BSModelDB_Request(apFilename, DAT_1459dba38, &args, 1);

        aStars->spRoot->Flags |= 0x20;

        NiNode* root = aStars->spRoot;
        NiNode* stars = aStars->spStars;
        ((NiNodeVTable*)root->VTable)->DetachChild_2(root, stars);
    }
    else
    {
        aStars->spRoot->Flags &= ~0x20ull;
    }
}
}   // namespace f4m_1406593e0

// @f4 0x140659470
// Stars::UnloadGeometry   stars.cpp:68
namespace f4m_140659480 {
class FUN_140659480_Node {
public:
    virtual void Slot00();
    virtual void DeleteThis();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void DetachChild(FUN_140659480_Node* child);

    uint32_t refCount;
};

struct FUN_140659480_Holder {
    void* vtable;
    FUN_140659480_Node* root;
    FUN_140659480_Node* child;

    void Stars_UnloadGeometry();
};

// Detaches the held child from the root node, then drops the holder's reference to it.
void FUN_140659480_Holder::Stars_UnloadGeometry()
{
    if (root) {
        root->DetachChild(child);
    }
    FUN_140659480_Node* held = child;
    if (held) {
        child = 0;
        if (_InterlockedDecrement((long*)&held->refCount) == 0) {
            held->DeleteThis();
        }
    }
}
}   // namespace f4m_140659480

// @f4 0x1406594d0
// <lambda_7b0f98a43b9aae8d9acf429cececece7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406594e0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_7b0f98a4_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406594e0

// @f4 0x140659550
// <lambda_68c345a7a5b42f6955e45eadc4a08a68>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140659560 {
extern unsigned __int64 DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(__int64, __int64, int);

// <lambda_68c345a7a5b42f6955e45eadc4a08a68>::operator()  // src: PDB 1.10.155
bool lambda_68c345a7_op_call(unsigned int* aHandle, __int64* aEntry)
{
    __int64 entry = *aEntry;
    if (entry)
        BSResource_Streamer_RescheduleEntry_2((__int64)DAT_1438ccfd8 + 0x200, entry, *aHandle);
    return false;
}
}   // namespace f4m_140659560

// @f4 0x1406595e0
// <lambda_20250c259124170d0047d9e2c3046fd8>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406595f0 {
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

bool lambda_20250c25_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406595f0

// @f4 0x140659630
// <lambda_20250c259124170d0047d9e2c3046fd8>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140659640 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_20250c25(ManagedObject* const& object)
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
}   // namespace f4m_140659640

// @f4 0x1406596b0
// <lambda_bb4f09b5755f70477c56893a1faa682d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1406596c0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_bb4f09b5_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1406596c0

// @f4 0x1406596d0
// <lambda_bb4f09b5755f70477c56893a1faa682d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406596e0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_bb4f09b5(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406596e0

// @f4 0x140659730
// Stars::`scalar deleting destructor'
namespace f4m_140659740 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void Stars_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* Stars_scalar_deleting_destructor(void* object, uint32_t flags)
{
    Stars_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140659740

// @f4 0x1429db8a0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429db8b0 {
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
}   // namespace f4m_1429db8b0

// @f4 0x1429db8d0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429db8e0 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429db8e0

// @f4 0x1429db8e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429db8f0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429db8f0

// @f4 0x1429db8f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429db900 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429db900

// @f4 0x1429db900
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429db910 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429db910

// @f4 0x1429dbad0
// `anonymous namespace'::`dynamic initializer for 'hStars''   stars.cpp:49
namespace f4m_1429dbae0 {
void destroy_hStars();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_hStars()
{
    atexit_f(destroy_hStars);
}
}   // namespace f4m_1429dbae0

// @f4 0x142b71540
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b71550 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142b71550

// @f4 0x142b715a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b715b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b715b0

// @f4 0x142b715b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b715c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b715c0

// @f4 0x142b716c0
// `anonymous namespace'::`dynamic atexit destructor for 'hStars''
namespace f4m_142b716d0 {
struct EntryQueue_142bfc610 {
    void BSResource_EntryQueue_Push(void* apEntry);
};

struct EntryDB_142bfc610 {
    uint8_t pad0[0x8b700];
    uint32_t uiQueueIndex;
};

extern EntryDB_142bfc610* DAT_1458cd0a0;
extern void* DAT_1459dba38;

bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* apEntry);

void destroy_hStars()
{
    void* pEntry = DAT_1459dba38;
    if (pEntry) {
        EntryDB_142bfc610* pDB = DAT_1458cd0a0;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pEntry)) {
            uint32_t uiPrev = pDB->uiQueueIndex + 511;
            uint64_t uiSlot = uiPrev ^ (uiPrev & ~511u);
            ((EntryQueue_142bfc610*)&((void**)pDB)[uiSlot + uiSlot * 2 + 69856])[0].BSResource_EntryQueue_Push(pEntry);
        }
    }
}
}   // namespace f4m_142b716d0

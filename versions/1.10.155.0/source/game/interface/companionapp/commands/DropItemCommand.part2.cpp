#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1409f7e30
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409f7e40 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409f7e40

// @f4 0x1409f7e80
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409f7e90 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1409f7e90 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1409f7e90 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1409f7e90* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry1409f7e90* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry1409f7e90** item)
{
    EntryManager1409f7e90* manager = DAT_1458cd0a0;
    Entry1409f7e90* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1409f7e90

// @f4 0x1409f7ed0
// DropItemCommand::DropItemCommand   dropitemcommand.cpp:32
namespace f4m_1409f7ee0 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T>
class BSTArray_1409f7ee0 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_1409f7ee0() throw() {}
};

class CommandBase_FUN_1409f9510
{
public:
    CommandBase_FUN_1409f9510();
    virtual void Dummy0();
    char pad[0x20];
};

class DropItemCommand : public CommandBase_FUN_1409f9510
{
public:
    DropItemCommand();
    virtual void Dummy0();
    void* target;                   // 0x28
    uint32_t slot;                  // 0x30
    BSTArray_1409f7ee0<void*> a;    // 0x38
};

DropItemCommand::DropItemCommand() : target(0), slot(0)
{
}
}   // namespace f4m_1409f7ee0

// @f4 0x1409f7f20
// DropItemCommand::Init   dropitemcommand.cpp:38
namespace f4m_1409f7f30 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1409f7f30Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

namespace Json {
// src: f4decomp_symbols.json (Json::Value)
class Value {
public:
    Value& operator[](uint32_t index);
    uint32_t asUInt() const;
    uint32_t size() const;
};
}

class PipboyCommandResult;

// A BSTArray of 32-bit values on the heap allocator.
class Unknown1409f7f30Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const uint32_t& item)
    {
        Unknown1409f7f30Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(uint32_t));
        functor.vtable = DAT_142c496c8;
        uint32_t* slot = static_cast<uint32_t*>(data) + index;
        if (slot) {
            *slot = item;
        }
    }
};

// src: PC_PDB_2019 PipboyCommand
class PipboyCommand {
public:
    virtual ~PipboyCommand();
    virtual void Init(Json::Value& arParams) = 0;

    uint32_t uiId;
    const PipboyCommandResult* pValidationResult;
    const PipboyCommandResult* pExecutionResult;
    bool IsReadOnly;
};

// src: PC_PDB_2019 DropItemCommand
class DropItemCommand : public PipboyCommand {
public:
    virtual void Init(Json::Value& arParams);

    uint32_t uiItemHandleId;
    uint32_t uiInventoryVersion;
    uint32_t uiCount;
    Unknown1409f7f30Array StackIds;
};

// src: PC_PDB_2019 0x1409f7f30
void DropItemCommand::Init(Json::Value& arParams)
{
    uiItemHandleId = arParams[0u].asUInt();
    uiCount = arParams[1u].asUInt();
    uiInventoryVersion = arParams[2u].asUInt();
    uint32_t i = 0;
    for (; i < arParams[3u].size(); ++i) {
        Json::Value& item = arParams[3u][i];
        StackIds.Add(item.asUInt());
    }
}
}   // namespace f4m_1409f7f30

// @f4 0x1409f8060
// DropItemCommand::DoValidate   dropitemcommand.cpp:53
namespace f4m_1409f8070 {
struct MemoryManager_1409f8070;
extern MemoryManager_1409f8070 DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager_1409f8070* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager_1409f8070* manager, size_t size, uint32_t alignment, bool aligned);

struct CountTable_1409f8070;
struct Registry_1409f8070;
struct Entry_1409f8070;

struct Request_1409f8070 {
    uint8_t unk00[8];
    uint32_t id;               // 08
    uint8_t unk0c[0x1c];
    uint32_t formId;           // 28
    uint32_t expected;         // 2c
    uint8_t unk30[0x18];
    uint32_t required;         // 48
};

extern uint8_t* DAT_1458d0af0;
extern CountTable_1409f8070* DAT_1458d4980;

uint32_t PipboyInventoryData_QInventoryVersion(void* source);
bool BGSInventoryInterface_IsValidHandle(uint32_t* formId);
Entry_1409f8070* BGSInventoryInterface_RequestInventoryItem(CountTable_1409f8070* table, uint32_t* formId);
uint32_t BGSInventoryItem_GetStackCount(Entry_1409f8070* entry);
void* PipboyCommandResult_ctor(void* object, uint32_t id, bool satisfied, uint32_t flags);

static __forceinline bool IsSatisfied_1409f8070(Request_1409f8070* request)
{
    if (request->expected == PipboyInventoryData_QInventoryVersion(DAT_1458d0af0 + 0x358) && BGSInventoryInterface_IsValidHandle(&request->formId)) {
        uint32_t required = request->required;
        Entry_1409f8070* entry = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, &request->formId);
        if (BGSInventoryItem_GetStackCount(entry) >= required)
            return true;
    }
    return false;
}

void* DropItemCommand_DoValidate(Request_1409f8070* request)
{
    bool satisfied = IsSatisfied_1409f8070(request);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x10, 0, false);
    if (memory)
        return PipboyCommandResult_ctor(memory, request->id, satisfied, 0);
    return 0;
}
}   // namespace f4m_1409f8070

// @f4 0x1409f8130
// DropItemCommand::DoExecute   dropitemcommand.cpp:63
namespace f4m_1409f8140 {
struct Object;

struct Member38_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	char pad0c[0x1c];
	unsigned int u28;
	char pad2c[0x4];
	unsigned int u30;
	char pad34[0x4];
	Member38_Object k38;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void PipboyInventoryMenu_DropItem(unsigned int, void*, unsigned int);
void MemoryManager_UpdateInitState(void*, void*);
void PipboyCommandResult_ctor(unsigned __int64, unsigned int, unsigned char, unsigned int);

void DropItemCommand_DoExecute(Object* apThis)
{
	PipboyInventoryMenu_DropItem(apThis->u28, &apThis->k38, apThis->u30);
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r2 = (unsigned __int64)DAT_1438cc980.Allocate(0x10, 0, false);
	if (r2)
	{
	PipboyCommandResult_ctor(r2, apThis->u8, 1, 0);
	return;
	}
}
}   // namespace f4m_1409f8140

// @f4 0x1409f81c0
// <lambda_8ab6087320778d7ca5bdfecd7d7e0ebb>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409f81d0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void BSResource_Streamer_RescheduleEntry_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_8ab60873_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409f81d0

// @f4 0x1409f8240
// <lambda_fc25a7d90b6b25db6331358f30b12283>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409f8250 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void BSResource_Streamer_RescheduleEntry_3(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_fc25a7d9_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409f8250

// @f4 0x1409f82d0
// <lambda_2a03b3ae9b0834d4d652c5097b4969c5>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409f82e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_2a03b3ae_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1409f82e0

// @f4 0x1409f82f0
// <lambda_2a03b3ae9b0834d4d652c5097b4969c5>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1409f8300 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_2a03b3ae(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1409f8300

// @f4 0x1409f8340
// <lambda_686f5cde60166d91b7cfb436a7b68b0f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409f8350 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1409f8350 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1409f8350 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1409f8350* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry1409f8350* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_686f5cde_op_call(void* context, Entry1409f8350** item)
{
    EntryManager1409f8350* manager = DAT_1438ccfd0;
    Entry1409f8350* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1409f8350

// @f4 0x1409f8390
// <lambda_686f5cde60166d91b7cfb436a7b68b0f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1409f83a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_686f5cde(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1409f83a0

// @f4 0x1409f83f0
// DropItemCommand::~DropItemCommand
namespace f4m_1409f8400 {
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A BSTArray: the heap block, then the count.  src: modding community (BSTArray layout)
struct HeapArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    // Frees the block and tears both halves down.
    void Destroy()
    {
        if (heap.data) {
            heap.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&heap);
    }
};

// An object whose array sits at +0x38.  src: reasoned name
struct ArrayOwner {
    char unknown000[0x38];
    HeapArray array;

    void DropItemCommand_dtor();
};

void PipboyCommand_dtor(ArrayOwner* owner);

// Tears the array down, then runs the base teardown.
void ArrayOwner::DropItemCommand_dtor()
{
    array.Destroy();
    PipboyCommand_dtor(this);
}
}   // namespace f4m_1409f8400

// @f4 0x1409f8440
// DropItemCommand::`scalar deleting destructor'
namespace f4m_1409f8450 {
struct Object;

struct Object
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
    uint8_t pad40[0x8];
    int m48; // +0x48
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* PipboyCommand_dtor(Object*);
void* MemoryManager_Deallocate(void*, Object*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*, int);
void* BSTArrayHeapAllocator_dtor(void*);

Object* DropItemCommand_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m38 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m38, apArg2);
        apArg1->m48 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m48);
    BSTArrayHeapAllocator_dtor(&apArg1->m38);
    PipboyCommand_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1409f8450

// @f4 0x142a75d80
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a75d90 {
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
}   // namespace f4m_142a75d90

// @f4 0x142a75db0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a75dc0 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a75dc0

// @f4 0x142a75dc0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a75dd0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a75dd0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a75dd0

// @f4 0x142a75e10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a75e20 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a75e20

// @f4 0x142a75e20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a75e30 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a75e30

// @f4 0x142a75e30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a75e40 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_3;

void init_MaxKeyValue_3()
{
    atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a75e40

// @f4 0x142a75e40
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a75e50 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a75e50

// @f4 0x142a75e60
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a75e70 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a75e70

// @f4 0x142a75e80
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a75e90 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a75e90

// @f4 0x142a75e90
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a75ea0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a75ea0

// @f4 0x142a75eb0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a75ec0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a75ec0

// @f4 0x142a75ed0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a75ee0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a75ee0

// @f4 0x142a75ef0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a75f00 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a75f00

// @f4 0x142a75f10
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a75f20 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a5fae4;
extern float DAT_145a5fae8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a5fae4 = fBS2HkScaleSC_f;
	DAT_145a5fae8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a75f20

// @f4 0x142a75f40
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a75f50 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a5fad4;
extern float DAT_145a5fad8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a5fad4 = fHk2BSScaleSC;
	DAT_145a5fad8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a75f50

// @f4 0x142bc7270
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc7280 {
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
void DestroyNiPtrArray_142bc7280() {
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
}   // namespace f4m_142bc7280

// @f4 0x142bc72d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc72e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc72e0

// @f4 0x142bc72e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc72f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bc72f0

// @f4 0x142bc72f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc7300 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc7300

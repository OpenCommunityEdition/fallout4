#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1409fac60
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409fac70 {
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
}   // namespace f4m_1409fac70

// @f4 0x1409facb0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409facc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1409facc0

// @f4 0x1409fad00
// SortInventoryCommand::SortInventoryCommand   sortinventorycommand.cpp:30
namespace f4m_1409fad10 {
struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned int uiValue;
};
extern void* DAT_142d12a08[];
void PipboyCommand_ctor(Object* apThis);

Object* SortInventoryCommand_ctor(Object* apThis)
{
	PipboyCommand_ctor(apThis);
	apThis->pVtable = DAT_142d12a08;
	apThis->uiValue = 0x7fffffff;
	return apThis;
}
}   // namespace f4m_1409fad10

// @f4 0x1409fad30
// SortInventoryCommand::Init   sortinventorycommand.cpp:36
namespace f4m_1409fad40 {
uint64_t Json_Value_size(uint64_t);
uint64_t Json_Value_op_at(uint64_t, uint32_t);
uint64_t Json_Value_isInt(uint64_t);
uint64_t Json_Value_asInt(uint64_t);

uint64_t SortInventoryCommand_Init(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = Json_Value_size(arg2);
    if (static_cast<uint32_t>(callResult1) != 1) {
        return callResult1;
    }
    const uint64_t callResult2 = Json_Value_op_at(arg2, 0);
    const uint64_t callResult3 = Json_Value_isInt(callResult2);
    if (static_cast<uint8_t>(callResult3) == 0) {
        return callResult3;
    }
    const uint64_t callResult4 = Json_Value_op_at(arg2, 0);
    const uint64_t callResult5 = Json_Value_asInt(callResult4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x28) = static_cast<uint32_t>(callResult5);
    return callResult5;
}
}   // namespace f4m_1409fad40

// @f4 0x1409fad90
// SortInventoryCommand::DoValidate   sortinventorycommand.cpp:50
namespace f4m_1409fada0 {
extern uint8_t DAT_1438cc980[];
extern int32_t DAT_1438cce00;

extern "C" void MemoryManager_UpdateInitState(void* __restrict manager, int32_t* __restrict state);
extern "C" void* MemoryManager_Allocate(void* manager, size_t size, uint64_t alignment, bool aligned);

class PipboyCommandResult {
public:
    PipboyCommandResult(uint32_t commandId, bool succeeded, bool shouldReply);
};

class PipboyCommand {
public:
    virtual ~PipboyCommand();
    virtual void Unk08();
    uint32_t CommandId;
    uint32_t field0c;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
};

class SortInventoryCommand : public PipboyCommand {
public:
    virtual PipboyCommandResult const* DoValidate() const;
    int32_t CurrentFilterIndex;
};

extern "C" PipboyCommandResult* PipboyCommandResult_ctor(PipboyCommandResult* __restrict result, uint32_t commandId, bool succeeded, bool shouldReply);

// src: PC_PDB_2019 0x1409fada0
PipboyCommandResult const* SortInventoryCommand::DoValidate() const
{
    if (2 != DAT_1438cce00)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    PipboyCommandResult* result = static_cast<PipboyCommandResult*>(MemoryManager_Allocate(&DAT_1438cc980, 0x10, 0, false));
    if (result) {
        return 0 <= CurrentFilterIndex && static_cast<unsigned int>(CurrentFilterIndex) < 7 ? PipboyCommandResult_ctor(result, CommandId, true, 0) : PipboyCommandResult_ctor(result, CommandId, false, 0);
    }
    return nullptr;
}
}   // namespace f4m_1409fada0

// @f4 0x1409fae20
// SortInventoryCommand::DoExecute   sortinventorycommand.cpp:56
namespace f4m_1409fae30 {
struct MemoryManager;
struct InventoryCommand;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// Takes memory from the game heap, setting the heap up first if needed.
inline void* GameHeapAllocate(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

// Command that re-sorts an inventory menu.
struct SortInventoryCommand
{
    void* vtable;
    uint32_t menuMode;   // 0x08
    uint8_t pad0c[0x1c];
    uint32_t sortType;   // 0x28

    InventoryCommand* SortInventoryCommand_DoExecute();
};

void PipboyInventoryMenu_SortItems(uint32_t sortType);
InventoryCommand* PipboyCommandResult_ctor(void* memory, uint32_t menuMode, bool refresh, void* item);

// Applies the sort, then creates the follow-up refresh command.
InventoryCommand* SortInventoryCommand::SortInventoryCommand_DoExecute()
{
    PipboyInventoryMenu_SortItems(sortType);
    void* memory = GameHeapAllocate(0x10);
    return memory ? PipboyCommandResult_ctor(memory, menuMode, true, 0) : 0;
}
}   // namespace f4m_1409fae30

// @f4 0x1409faea0
// <lambda_cb42747caa3fcf7e509c527e6f87dd07>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409faeb0 {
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
bool lambda_cb42747c_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409faeb0

// @f4 0x1409faf20
// <lambda_fe057d82db6c94c93b0d76bbdaa9fc2a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409faf30 {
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
bool lambda_fe057d82_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409faf30

// @f4 0x1409fafb0
// <lambda_762dbd031104250430345fe8aa4e808b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409fafc0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_762dbd03_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1409fafc0

// @f4 0x1409fafd0
// <lambda_762dbd031104250430345fe8aa4e808b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1409fafe0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_762dbd03(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1409fafe0

// @f4 0x1409fb020
// <lambda_de0a3106495c530c6d406c52a3112131>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409fb030 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_de0a3106_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1409fb030

// @f4 0x1409fb070
// <lambda_de0a3106495c530c6d406c52a3112131>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1409fb080 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_de0a3106(ManagedObject* const& object)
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
}   // namespace f4m_1409fb080

// @f4 0x1409fb0e0
// SortInventoryCommand::`scalar deleting destructor'
namespace f4m_1409fb0f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void PipboyCommand_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* SortInventoryCommand_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    PipboyCommand_dtor(apArg1, apArg2);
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
}   // namespace f4m_1409fb0f0

// @f4 0x142a76a60
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a76a70 {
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
}   // namespace f4m_142a76a70

// @f4 0x142a76a90
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a76aa0 {
extern char BSPointerHandleManager_HandleManagerLock;
extern void BSReadWriteLock_ctor(void* object);

void init_HandleManagerLock() {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a76aa0

// @f4 0x142a76aa0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a76ab0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a76ab0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a76ab0

// @f4 0x142a76af0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a76b00 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a76b00

// @f4 0x142a76b00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a76b10 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a76b10

// @f4 0x142a76b10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a76b20 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_3;

void init_MaxKeyValue_3()
{
    atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a76b20

// @f4 0x142a76b20
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a76b30 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a76b30

// @f4 0x142a76b40
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a76b50 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a76b50

// @f4 0x142a76b60
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a76b70 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a76b70

// @f4 0x142a76b70
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a76b80 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a76b80

// @f4 0x142a76b90
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a76ba0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a76ba0

// @f4 0x142a76bb0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a76bc0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a76bc0

// @f4 0x142a76bd0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a76be0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a76be0

// @f4 0x142a76bf0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a76c00 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a5fcd4;
extern float DAT_145a5fcd8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a5fcd4 = fBS2HkScaleSC_f;
	DAT_145a5fcd8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a76c00

// @f4 0x142a76c20
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a76c30 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a5fcc4;
extern float DAT_145a5fcc8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a5fcc4 = fHk2BSScaleSC;
	DAT_145a5fcc8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a76c30

// @f4 0x142bc76c0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc76d0 {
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
void DestroyNiPtrArray_142bc76d0() {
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
}   // namespace f4m_142bc76d0

// @f4 0x142bc7720
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc7730 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc7730

// @f4 0x142bc7730
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc7740 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bc7740

// @f4 0x142bc7740
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc7750 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc7750

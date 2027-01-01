#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1409fa4e0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409fa4f0 {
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
}   // namespace f4m_1409fa4f0

// @f4 0x1409fa530
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409fa540 {
// lambda_4b841932_op_call: the real name of this routine is not known from the available symbols.
// The argument is a handle to an object whose 32-bit state word starts at offset 0x0c.

struct FlagsObject {
    uint8_t unknown[12];
    volatile uint32_t flags;
};

extern "C" {
extern void *DAT_1458cd0a0;
void BSResource_EntryDBBase_ForceLoadEntry(void *manager, FlagsObject *object);
}

bool lambda_4b841932_op_call(void *self, FlagsObject **objectHandle)
{
    FlagsObject *object = *objectHandle;
    void *manager = DAT_1458cd0a0;
    uint32_t group = object->flags & 0x70000000u;
    if (group == 0x10000000u || group == 0x20000000u) {
        BSResource_EntryDBBase_ForceLoadEntry((uint8_t *)manager + 0x100, object);
        (void)object->flags;
    }
    return true;
}
}   // namespace f4m_1409fa540

// @f4 0x1409fa580
// SetQuickkeyCommand::SetQuickkeyCommand   setquickkeycommand.cpp:32
namespace f4m_1409fa590 {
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
class BSTArray_1409fa590 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_1409fa590() throw() {}
};

class CommandBase_FUN_1409f9510
{
public:
    CommandBase_FUN_1409f9510();
    virtual void Dummy0();
    char pad[0x20];
};

class SetQuickkeyCommand : public CommandBase_FUN_1409f9510
{
public:
    SetQuickkeyCommand();
    virtual void Dummy0();
    void* target;                   // 0x28
    uint32_t slot;                  // 0x30
    BSTArray_1409fa590<void*> a;    // 0x38
};

SetQuickkeyCommand::SetQuickkeyCommand() : target(0), slot(0)
{
}
}   // namespace f4m_1409fa590

// @f4 0x1409fa5d0
// SetQuickkeyCommand::Init   setquickkeycommand.cpp:38
namespace f4m_1409fa5e0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1409fa5e0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

namespace Json {
// A JSON value.  src: symbol map (Json::Value)
class Value {
public:
    Value& operator[](unsigned int index);
    unsigned int asUInt() const;
    int asInt() const;
    unsigned int size() const;
};
}

// A BSTArray of 32-bit ids on the heap allocator.  src: PC_PDB_2019 BSTArray<unsigned int,BSTArrayHeapAllocator>
class Unknown1409fa5e0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const uint32_t& item)
    {
        Unknown1409fa5e0Functor functor;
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

// A command sent from the Pip-Boy app.  src: PC_PDB_2019 PipboyCommand
class PipboyCommand {
public:
    virtual ~PipboyCommand();
    virtual void Init(Json::Value& arParams) = 0;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

// The Pip-Boy app's command that assigns an item to a quick key.  src: PC_PDB_2019 SetQuickkeyCommand
class SetQuickkeyCommand : public PipboyCommand {
public:
    virtual void Init(Json::Value& arParams);

    uint32_t uiItemHandleId;
    uint32_t uiInventoryVersion;
    uint32_t iQuickkeySlot;
    Unknown1409fa5e0Array StackIds;
};

// src: PC_PDB_2019 0x1409fa5e0
// Reads the item handle, its stack ids, the quick key slot and the inventory version from the parameters.
void SetQuickkeyCommand::Init(Json::Value& arParams)
{
    uiItemHandleId = arParams[0u].asUInt();
    for (uint32_t i = 0; i < arParams[1u].size(); ++i) {
        StackIds.Add(arParams[1u][i].asUInt());
    }
    iQuickkeySlot = arParams[2u].asInt();
    uiInventoryVersion = arParams[3u].asUInt();
}
}   // namespace f4m_1409fa5e0

// @f4 0x1409fa710
// SetQuickkeyCommand::DoValidate   setquickkeycommand.cpp:54
namespace f4m_1409fa720 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();

struct Config_1409fa720
{
    char pad00[0x358];
    char key[8];                        // 0x358
};

struct Lookup_1409fa720;

extern Config_1409fa720* DAT_1458d0af0;
extern Lookup_1409fa720* DAT_1458d4980;

struct Subject_1409fa720
{
    char pad00[0x28];
};

struct Command_1409fa720
{
    char pad00[8];
    uint32_t id;                        // 0x08
    char pad0c[0x28 - 0x0c];
    char subject[4];                    // 0x28
    uint32_t type;                      // 0x2c
    char pad30[8];
    uint32_t* thresholds;               // 0x38
    char pad40[8];
    uint32_t thresholdCount;            // 0x48
};

uint32_t PipboyInventoryData_QInventoryVersion(void* table) throw();
bool BGSInventoryInterface_IsValidHandle(void* subject) throw();
void* BGSInventoryInterface_RequestInventoryItem(Lookup_1409fa720* lookup, void* subject) throw();
uint32_t BGSInventoryItem_GetStackCount(void* item) throw();
void* PipboyCommandResult_ctor(void* memory, uint32_t id, bool ok, uint32_t extra) throw();

void* SetQuickkeyCommand_DoValidate(Command_1409fa720* self)
{
    bool ok = self->type == PipboyInventoryData_QInventoryVersion(DAT_1458d0af0->key);
    if (ok)
    {
        if (BGSInventoryInterface_IsValidHandle(self->subject))
        {
            void* item = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, self->subject);
            for (uint32_t i = 0; i < self->thresholdCount && ok; ++i)
            {
                uint32_t* thresholds = self->thresholds;
                ok = BGSInventoryItem_GetStackCount(item) > thresholds[i];
            }
        }
        else
        {
            ok = false;
        }
    }
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = DAT_1438cc980.Allocate(0x10, 0, false);
    if (memory)
        return PipboyCommandResult_ctor(memory, self->id, ok, 0);
    return memory;
}
}   // namespace f4m_1409fa720

// @f4 0x1409fa800
// SetQuickkeyCommand::DoExecute   setquickkeycommand.cpp:80
namespace f4m_1409fa810 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x1c];
    unsigned char m28; // +0x28
    uint8_t pad29[0x7];
    int m30; // +0x30
    uint8_t pad34[0x4];
    unsigned char m38; // +0x38
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145a5fc90;
void* InventoryInterface_Handle_ctor(void*, void*);
void* InventoryInterface_Handle_dtor(void*);
void* PipboyCommandResult_ctor(void*, int, unsigned char, int);
void* FavoritesManager_SetQuickkeyItem(void*, void*, void*, int);
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* SetQuickkeyCommand_DoExecute(Object* apArg1)
{
    {
        __int64 tmp;
        InventoryInterface_Handle_ctor(&tmp, &apArg1->m28);
        FavoritesManager_SetQuickkeyItem(DAT_145a5fc90, &tmp, &apArg1->m38, apArg1->m30);
        InventoryInterface_Handle_dtor(&tmp);
    }
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result5 = MemoryManager_Allocate(DAT_1438cc980, 0 + 0x10, 0, 0);
    if (result5 != 0)
    {
        return PipboyCommandResult_ctor(result5, apArg1->m8, 1, 0);
    }
    return result5;
}
}   // namespace f4m_1409fa810

// @f4 0x1409fa8b0
// <lambda_4c55a8f8f5721da79b27ac0ae1d7e03b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409fa8c0 {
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
bool lambda_4c55a8f8_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409fa8c0

// @f4 0x1409fa930
// <lambda_d135afa6f026631e65fd25a922ce9350>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409fa940 {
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
bool lambda_d135afa6_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409fa940

// @f4 0x1409fa9c0
// <lambda_80394c502c0071b3c4ac2990ba0c1bcc>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409fa9d0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_80394c50_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1409fa9d0

// @f4 0x1409fa9e0
// <lambda_80394c502c0071b3c4ac2990ba0c1bcc>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1409fa9f0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// src: reasoned name (hands the object to the global manager and reports success)
bool lambda_80394c50(void* object)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1409fa9f0

// @f4 0x1409faa30
// <lambda_add53deee1cb3cf961601d172b0aaf18>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409faa40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_add53dee_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1409faa40

// @f4 0x1409faa80
// <lambda_add53deee1cb3cf961601d172b0aaf18>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1409faa90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_add53dee(ManagedObject* const& object)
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
}   // namespace f4m_1409faa90

// @f4 0x1409faae0
// SetQuickkeyCommand::~SetQuickkeyCommand
namespace f4m_1409faaf0 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

class PipboyCommand
{
public:
    const void* const* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;

    // Destructor body (restores the PipboyCommand vtable, releases its two handlers).
    void PipboyCommand_dtor();
};

// BSTArray of plain elements.
struct PlainArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Destroy()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

struct PipboyArrayCommand : PipboyCommand
{
    PlainArray items;

    void SetQuickkeyCommand_dtor();
};

// Destructor body: frees the array storage, then runs the PipboyCommand destructor.
void PipboyArrayCommand::SetQuickkeyCommand_dtor()
{
    items.Destroy();
    PipboyCommand_dtor();
}
}   // namespace f4m_1409faaf0

// @f4 0x1409fab30
// SetQuickkeyCommand::`scalar deleting destructor'
namespace f4m_1409fab40 {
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

Object* SetQuickkeyCommand_scalar_deleting_destructor(Object* apArg1, int apArg2)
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
}   // namespace f4m_1409fab40

// @f4 0x142a76870
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a76880 {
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
}   // namespace f4m_142a76880

// @f4 0x142a768a0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a768b0 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a768b0

// @f4 0x142a768b0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a768c0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a768c0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a768c0

// @f4 0x142a76900
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a76910 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a76910

// @f4 0x142a76910
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a76920 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a76920

// @f4 0x142a76920
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a76930 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_3;

void init_MaxKeyValue_3()
{
    atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a76930

// @f4 0x142a76930
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a76940 {
extern float DEG_1_f;
extern float DEG_15_f;

void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a76940

// @f4 0x142a76950
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a76960 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a76960

// @f4 0x142a76970
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a76980 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a76980

// @f4 0x142a76980
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a76990 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a76990

// @f4 0x142a769a0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a769b0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a769b0

// @f4 0x142a769c0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a769d0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a769d0

// @f4 0x142a769e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a769f0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a769f0

// @f4 0x142a76a00
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a76a10 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a5fc84;
extern float DAT_145a5fc88;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a5fc84 = fBS2HkScaleSC_f;
	DAT_145a5fc88 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a76a10

// @f4 0x142a76a30
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a76a40 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a5fc74;
extern float DAT_145a5fc78;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a5fc74 = fHk2BSScaleSC;
	DAT_145a5fc78 = fHk2BSScaleSC;
}
}   // namespace f4m_142a76a40

// @f4 0x142bc7630
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc7640 {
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
}   // namespace f4m_142bc7640

// @f4 0x142bc7690
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc76a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc76a0

// @f4 0x142bc76a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc76b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bc76b0

// @f4 0x142bc76b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc76c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc76c0

#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>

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

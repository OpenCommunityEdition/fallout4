#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>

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

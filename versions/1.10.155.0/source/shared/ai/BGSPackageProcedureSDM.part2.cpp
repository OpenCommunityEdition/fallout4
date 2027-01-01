#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x1406b8710
// BGSProcedureTreeRandomExecState::BGSProcedureTreeRandomExecState   bgsproceduretree.h:526
namespace f4m_1406b8720 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<unsigned int, BSTArrayHeapAllocator> with an initial reservation.
struct PermutationArray
{
    PermutationArray(uint32_t reserve)
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        BSTArrayBase_InitialReserve(&base, functor, reserve, sizeof(uint32_t));
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
};

class BGSProcedureTreeOneChildExecState : public IProcedureTreeExecState
{
public:
    BGSProcedureTreeOneChildExecState() : pChildState(0) {}
    virtual ~BGSProcedureTreeOneChildExecState();

    IProcedureTreeExecState* pChildState;  // +0x08
};

template <class T, class Base>
class BGSTypedItem : public Base
{
};

class BGSProcedureTreeRandomExecState : public BGSTypedItem<BGSProcedureTreeRandomExecState, BGSProcedureTreeOneChildExecState>
{
public:
    BGSProcedureTreeRandomExecState();
    virtual ~BGSProcedureTreeRandomExecState();

    unsigned int iPermutationArrayIndex;  // +0x10
    PermutationArray iPermutationA;       // +0x18
};

// src: PC_PDB_2019 0x1406b8720
BGSProcedureTreeRandomExecState::BGSProcedureTreeRandomExecState() : iPermutationArrayIndex(0), iPermutationA(4)
{
}
}   // namespace f4m_1406b8720

// @f4 0x1406b8810
// BGSProcedureTreeSimultaneous::BGSProcedureTreeSimultaneous   bgsproceduretree.h:350
namespace f4m_1406b8820 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

template <class T>
class BSTArray
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class TESCondition
{
public:
    TESCondition();

    void* pHead;
};

class IProcedureTreeItem
{
public:
    virtual ~IProcedureTreeItem();
};

class BGSProcedureTreeConditionalItem : public IProcedureTreeItem
{
public:
    virtual ~BGSProcedureTreeConditionalItem();

    TESCondition Conditions;
};

class BGSProcedureTreeBranch : public BGSProcedureTreeConditionalItem
{
public:
    BGSProcedureTreeBranch() : uiFlags(0) {}
    virtual ~BGSProcedureTreeBranch();

    BSTArray<IProcedureTreeItem*> ChildrenA;
    unsigned int uiFlags;
};

template <class T, class Base>
class BGSTypedItem : public Base
{
};

class BGSPackageFlagOverrides;

class BGSProcedureTreeSimultaneous : public BGSTypedItem<BGSProcedureTreeSimultaneous, BGSProcedureTreeBranch>
{
public:
    BGSProcedureTreeSimultaneous();
    virtual ~BGSProcedureTreeSimultaneous();

    BGSPackageFlagOverrides* pFlagOverrides;
    bool bRequireAllChildrenToComplete;
};

// src: PC_PDB_2019 0x1406b8820
BGSProcedureTreeSimultaneous::BGSProcedureTreeSimultaneous() : pFlagOverrides(0), bRequireAllChildrenToComplete(false)
{
}
}   // namespace f4m_1406b8820

// @f4 0x1406b9750
// BGSProcedureTreeSimultaneousExecState::~BGSProcedureTreeSimultaneousExecState   bgsproceduretree.h:394
namespace f4m_1406b9760 {
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState() {}
};

extern void BSTArrayBase_dtor(BSTArrayBase* elements);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct ChildArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
    ~ChildArray() {
        if (allocator.data) {
            allocator.Deallocate();
            elements.size = 0;
        }
        BSTArrayBase_dtor(&elements);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

class BGSProcedureTreeSimultaneousExecState : public IProcedureTreeExecState {
public:
    virtual ~BGSProcedureTreeSimultaneousExecState();
    virtual void RecycleChildren();

    ChildArray children;
};

// src: PC_PDB_2019 0x1406b9760
BGSProcedureTreeSimultaneousExecState::~BGSProcedureTreeSimultaneousExecState()
{
    RecycleChildren();
}
}   // namespace f4m_1406b9760

// @f4 0x1406bd600
// BSTDerivedCreator<BGSProcedureDialogueExecState,IProcedureTreeExecState>::Create   bstcreatefactory.h:110
namespace f4m_1406bd610 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// The handle value that points at nothing.  src: reasoned (.data)
extern uint32_t BSUntypedPointerHandle_hNull;

// A handle to a reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct ObjectRefHandle {
    ObjectRefHandle() : handle(BSUntypedPointerHandle_hNull) {}

    uint32_t handle;
};

// Two values cleared by a helper.  src: reasoned
struct Record_1405a0e50 {
    uint32_t first;
    uint32_t second;
};

// Clears a record.  src: reasoned
Record_1405a0e50* ClearRecordFields_1405a0e50(Record_1405a0e50* record);

// The interface the creator returns.  src: modding community (Buffout 4 PDB, name)
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};

// What the dialogue procedure keeps while it runs.  src: RTTI (vtable name); layout src: reasoned
class BGSProcedureDialogueExecState : public IProcedureTreeExecState {
public:
    BGSProcedureDialogueExecState() : state(0)
    {
        ClearRecordFields_1405a0e50(&topic);
        done = false;
    }
    ~BGSProcedureDialogueExecState();

    uint32_t state;
    ObjectRefHandle speaker;
    ObjectRefHandle target;
    Record_1405a0e50 topic;
    bool done;
};

// Allocates and constructs a new BGSProcedureDialogueExecState.  src: modding community (Buffout 4 PDB)
template <>
IProcedureTreeExecState* BSTDerivedCreator<BGSProcedureDialogueExecState, IProcedureTreeExecState>::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x20, 0, false);  // sizeof(BGSProcedureDialogueExecState)
    return memory ? new (memory) BGSProcedureDialogueExecState : 0;
}
}   // namespace f4m_1406bd610

// @f4 0x1406bdfd0
// BSTDerivedCreator<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::Create   bstcreatefactory.h:110
namespace f4m_1406bdfe0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// The interface the creator returns.  src: modding community (Buffout 4 PDB, name)
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};

// Runs the procedures of a group at the same time.  src: RTTI (vtable name); layout src: reasoned
class BGSProcedureTreeSimultaneousExecState : public IProcedureTreeExecState {
public:
    BGSProcedureTreeSimultaneousExecState()
    {
    }
    ~BGSProcedureTreeSimultaneousExecState();

    BSTArray states;
};

// Allocates and constructs a new BGSProcedureTreeSimultaneousExecState.  src: modding community (Buffout 4 PDB)
template <>
IProcedureTreeExecState* BSTDerivedCreator<BGSProcedureTreeSimultaneousExecState, IProcedureTreeExecState>::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x20, 0, false);  // sizeof(BGSProcedureTreeSimultaneousExecState)
    return memory ? new (memory) BGSProcedureTreeSimultaneousExecState : 0;
}
}   // namespace f4m_1406bdfe0

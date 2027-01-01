#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <new>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdlib.h>
#include <stddef.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x1406bd220
// BGSProcedureTreeSimultaneousExecState::CleanUp   bgsproceduretree.h:438
namespace f4m_1406bd230 {
class Object
{
public:
    virtual void unknown000();
    virtual void unknown008(void* handler);
};

struct Item
{
    uint8_t unknown000[8];
    Object* object;
};

struct Collection
{
    uint8_t unknown000[8];
    Item* data;
    uint8_t unknown010[8];
    uint32_t count;
};

void BGSProcedureTreeSimultaneousExecState_CleanUp(Collection* collection, void* handler)
{
    uint32_t count = collection->count;
    Item* end = 0;
    Item* begin = 0;
    if (count != 0)
    {
        begin = collection->data;
        end = begin + count;
    }
    for (Item* item = begin; item != end; ++item)
        item->object->unknown008(handler);
}
}   // namespace f4m_1406bd230

// @f4 0x1406bea70
// BGSProcedureTreeSimultaneousExecState::GetDialogueTopicSelection   bgsproceduretree.h:457
namespace f4m_1406bea80 {
class BGSTopicSubtypeUnion;

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual const BGSTopicSubtypeUnion* GetDialogueTopicSelection() const;
};

struct ChildInfo
{
    void* pUnknown00;
    IProcedureTreeExecState* spState;
};

// src: PC_PDB_2019 0x1406bea80
// children array: pointer, capacity, size
class BGSProcedureTreeSimultaneousExecState : public IProcedureTreeExecState
{
public:
    ChildInfo* pChildren;
    unsigned int uiCapacity;
    unsigned int uiUnknown14;
    unsigned int uiSize;
    bool empty() const { return uiSize == 0; }
    ChildInfo* begin() const { return empty() ? 0 : pChildren; }
    ChildInfo* end() const { return empty() ? 0 : pChildren + uiSize; }
    virtual const BGSTopicSubtypeUnion* GetDialogueTopicSelection() const;
};

const BGSTopicSubtypeUnion* BGSProcedureTreeSimultaneousExecState::GetDialogueTopicSelection() const
{
    const BGSTopicSubtypeUnion* r = 0;
    for (ChildInfo* it = begin(), *e = end(); it != e; ++it) {
        if (it->spState) {
            r = it->spState->GetDialogueTopicSelection();
            if (r) break;
        }
    }
    return r;
}
}   // namespace f4m_1406bea80

// @f4 0x1406bebb0
// BGSProcedureTreeSimultaneousExecState::GetHoldPositionLocation   bgsproceduretree.h:473
namespace f4m_1406bebc0 {
class IProcedureTreeExecState  // src: RTTI
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual IProcedureTreeExecState* Unk04();
};

struct ChildState
{
    void* unk00;
    IProcedureTreeExecState* state;
};

struct ChildStateArray : BSTArrayHeapAllocator, BSTArrayBase
{
    ChildState* begin() { return size == 0 ? 0 : static_cast<ChildState*>(data); }
    ChildState* end() { return size == 0 ? 0 : static_cast<ChildState*>(data) + size; }

};

class BGSProcedureTreeSimultaneousExecState  // src: RTTI
{
public:
    virtual ~BGSProcedureTreeSimultaneousExecState();

    ChildStateArray children;

    IProcedureTreeExecState* BGSProcedureTreeSimultaneousExecState_GetHoldPositionLocation();
};

IProcedureTreeExecState* BGSProcedureTreeSimultaneousExecState::BGSProcedureTreeSimultaneousExecState_GetHoldPositionLocation()
{
    IProcedureTreeExecState* result = 0;
    for (ChildState& child : children)
    {
        if (child.state)
        {
            result = child.state->Unk04();
            if (result)
                break;
        }
    }
    return result;
}
}   // namespace f4m_1406bebc0

// @f4 0x1406bf800
// BGSProcedureTreeSimultaneousExecState::RecycleChildren   bgsproceduretree.h:446
namespace f4m_1406bf810 {
class BSFixedString {
public:
    const char* data;
};

class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
    virtual void CopyFrom(const IProcedureTreeExecState* other);
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Clear();
    virtual const BSFixedString& GetName() const;
};

struct IBSTCreator_IProcedureTreeExecState {
    virtual ~IBSTCreator_IProcedureTreeExecState();
    virtual IProcedureTreeExecState* Create() const;
    virtual void Destroy(const IProcedureTreeExecState* object) const;
};

struct FactoryManager;

extern FactoryManager& BSTSingletonImplicit_QInstance_3();
extern IBSTCreator_IProcedureTreeExecState* BSTFactoryManager_GetFactory(FactoryManager* manager, const BSFixedString& key);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* ptr) : ptr(ptr) {}
        T& operator*() const { return *ptr; }
        iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const iterator& rhs) const { return ptr != rhs.ptr; }
        T* ptr;
    };

    iterator begin() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data) + this->size); }
    void Release() {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
};

class BGSProcedureTreeSimultaneousExecState : public IProcedureTreeExecState {
public:
    struct ChildInfo {
        uint64_t unk00;
        IProcedureTreeExecState* execState;
    };

    // src: PC_PDB_2019 0x1406bf810
    virtual void RecycleChildren();

    BSTArray<ChildInfo, BSTArrayHeapAllocator> ChildInfoA;
};

// src: PC_PDB_2019 0x1406bf810
void BGSProcedureTreeSimultaneousExecState::RecycleChildren()
{
    for (ChildInfo& child : ChildInfoA) {
        IProcedureTreeExecState* state = child.execState;
        if (state) {
            const BSFixedString& name = state->GetName();
            IBSTCreator_IProcedureTreeExecState* creator = BSTFactoryManager_GetFactory(&BSTSingletonImplicit_QInstance_3(), name);
            if (creator) {
                creator->Destroy(state);
            }
        }
        child.execState = 0;
    }
    ChildInfoA.Release();
}
}   // namespace f4m_1406bf810

// @f4 0x142a56e10
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a56e20 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a56e20

#include "f4_common.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x14014e440
// ContainerObject::Copy   tescontainer.cpp:296
namespace f4m_14014e450 {
// src: PC_PDB_2019 0x14014e450
// Shared/FormComponents/TESContainer.cpp

// The memory context a container entry copy runs in.
const uint32_t kContextContainerCopy = 0x62;

class TESBoundObject;

class ContainerItemExtra
{
public:
    ContainerItemExtra();
    void Copy(const ContainerItemExtra* apCopy);
    bool IsDefault() const;

    uint64_t unk00; // 0x00
    uint64_t unk08; // 0x08
    uint64_t unk10; // 0x10
};

class ContainerObject
{
public:
    void Copy(ContainerObject* apCopy);

    int i_count;                    // 0x00
    TESBoundObject* pObj;           // 0x08
    ContainerItemExtra* pItemExtra; // 0x10
};

// Runs the enclosed code in a memory context and restores the thread's previous
// context on the way out.
class BSMemoryContext
{
public:
    BSMemoryContext(uint32_t auiContext) : m_uiPrevious(etMemContextS)
    {
        etMemContextS = auiContext;
    }

    ~BSMemoryContext()
    {
        etMemContextS = m_uiPrevious;
    }

private:
    uint32_t m_uiPrevious;
};

extern "C"
{
    void MemoryManager_UpdateInitState(char* cbuffer, unsigned int* fence);
    void* MemoryManager_Allocate(char* cbuffer, unsigned long long size, unsigned int align, bool unk);
    extern uint32_t DAT_1438cce00;
    extern char DAT_1438cc980[];
}

inline void* operator new(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(DAT_1438cc980, size, 0, false);
}

void ContainerObject::Copy(ContainerObject* apCopy)
{
    BSMemoryContext context(kContextContainerCopy);

    if (!apCopy)
        return;

    pObj = apCopy->pObj;
    i_count = apCopy->i_count;

    if (!apCopy->pItemExtra)
        return;

    if (apCopy->pItemExtra->IsDefault())
        return;

    pItemExtra = new ContainerItemExtra();
    pItemExtra->Copy(apCopy->pItemExtra);
}
}   // namespace f4m_14014e450

// @f4 0x14014e880
// TESContainer::FreeObjectList   tescontainer.cpp:804
namespace f4m_14014e890 {
class MemoryManager;
class TESContainer;
class MemoryManager {
    friend class TESContainer;
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};
class TESContainer {
public:
    void FreeObjectList();
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) uint32_t etMemContextS;
void ContainerItemExtra_dtor(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x14014e890
void TESContainer::FreeObjectList()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v2;
    uint8_t *this_00;
    uint32_t v3;

    MemoryContextScope ctx0(0x62);
    for (v3 = 0; v3 < *(uint32_t *)(self + 0x10); v3 = v3 + 1) {
        v2 = *(uint8_t **)(*(int64_t *)(self + 8) + (uint64_t)v3 * 8);
        if (v2 != (uint8_t *)0x0) {
            this_00 = *(uint8_t **)((int64_t)v2 + 0x10);
            if (this_00 != (uint8_t *)0x0) {
                ContainerItemExtra_dtor(this_00);
                if (DAT_1438cce00 != 2) {
                    MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
                }
                ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(this_00), false);
            }
            if (DAT_1438cce00 != 2) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(v2), false);
        }
    }
    v2 = *(uint8_t **)(self + 8);
    if (DAT_1438cce00 != 2) {
        MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(v2), false);
    *(uint64_t *)(self + 8) = 0;
    *(uint32_t *)(self + 0x10) = 0;
    return;
}
}   // namespace f4m_14014e890

// @f4 0x14014e9c0
// TESContainer::AddObject   tescontainer.cpp:905
namespace f4m_14014e9d0 {
extern __declspec(thread) uint32_t etMemContextS;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

inline void* AllocateFromHeap(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

struct MemoryContextScope {
    uint32_t saved;

    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
};

struct ExtraData {
    void* unk00;
    void* unk08;
    float unk10;

    ExtraData* ContainerItemExtra_ctor();
    bool ContainerItemExtra_Compare(const ExtraData* other) const;
    void ContainerItemExtra_Copy(const ExtraData* other);
    bool ContainerItemExtra_IsEmpty() const;
};

struct CountedEntry {
    uint32_t count;     // +0x00
    const void* key;    // +0x08
    ExtraData* extra;   // +0x10

    CountedEntry() : count(1), key(0), extra(0) {}
};

struct CountedList {
    void* unk00;
    CountedEntry** entries;  // +0x08
    uint32_t size;           // +0x10

    void TESContainer_AddToHead(CountedEntry* entry);
    CountedEntry* TESContainer_AddObject(const void* key, uint32_t amount, ExtraData* extra);
};

CountedEntry* CountedList::TESContainer_AddObject(const void* key, uint32_t amount, ExtraData* extra)
{
    MemoryContextScope scope(0x62);
    if (!key || !amount)
        return 0;
    if (extra && extra->ContainerItemExtra_IsEmpty())
        extra = 0;
    CountedEntry* entry = 0;
    bool found = false;
    for (uint32_t i = 0; i < size; ++i) {
        entry = entries[i];
        if (entry && entry->key == key) {
            if (entry->extra) {
                if (extra && !entry->extra->ContainerItemExtra_Compare(extra)) {
                    found = true;
                    break;
                }
            } else if (!extra) {
                found = true;
                break;
            }
        }
    }
    if (!found) {
        void* memory = AllocateFromHeap(sizeof(CountedEntry));
        entry = memory ? new (memory) CountedEntry() : 0;
        entry->count = amount;
        entry->key = key;
        if (extra) {
            void* data = AllocateFromHeap(sizeof(ExtraData));
            ExtraData* copy = data ? static_cast<ExtraData*>(data)->ContainerItemExtra_ctor() : 0;
            entry->extra = copy;
            copy->ContainerItemExtra_Copy(extra);
        }
        TESContainer_AddToHead(entry);
    } else {
        entry->count += amount;
    }
    return entry;
}
}   // namespace f4m_14014e9d0

// @f4 0x14014ed60
// TESContainer::AddDuplicateObject   tescontainer.cpp:970
namespace f4m_14014ed70 {
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int DAT_1438cce00;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
// src: PC_PDB_2019 0x14014ed70
class TESBoundObject;class ContainerItemExtra;class ContainerObject{public:int i_count;TESBoundObject*pObj;ContainerItemExtra*pItemExtra;ContainerObject():i_count(1),pObj(0),pItemExtra(0){}void Copy(ContainerObject*);};class TESContainer{public:virtual ~TESContainer();ContainerObject**pContainerObjectsA;unsigned uiNumContainerObjects;void AddDuplicateObject(ContainerObject*);protected:void AddToHead(ContainerObject*);};
void TESContainer::AddDuplicateObject(ContainerObject*pCObj){if(pCObj){Tag tag(0x62);if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);void*memory=DAT_1438cc980.MemoryManager_Allocate(sizeof(ContainerObject),0,false);ContainerObject*copy=memory?new(memory)ContainerObject:0;copy->Copy(pCObj);AddToHead(copy);}}
}   // namespace f4m_14014ed70

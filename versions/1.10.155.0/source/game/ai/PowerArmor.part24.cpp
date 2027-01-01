#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include <new>
#include "Actor.h"
#include "BSSpinLock.h"
#include <emmintrin.h>
#include "BaseFormComponent.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <cstdint>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"

// @f4 0x1409d1120
// <lambda_24d552ec28b89d37f140c5c7dce6084c>::operator()   powerarmor.cpp:392
namespace f4m_1409d1130 {
typedef unsigned char (*Callback)(__int64, __int64, int);
__int64 PowerArmor_GetArmorKeyword(__int64, __int64, int);
void BSTArray_Add_3(__int64, __int64, int);

int lambda_24d552ec_op_call(__int64 obj, __int64 obj2)
{
    __int64 ptr;
    unsigned int value;
    __int64 ptr2;
    unsigned int index;
    unsigned char flag;
    ptr = *(__int64*)obj2;
    if (*(unsigned char*)((char*)ptr + 0x1a) == 29) {
        value = *(int*)((char*)*(__int64*)obj + 0x14);
        if (*(int*)((char*)ptr + 0x14) != (int)value) {
            if (((Callback)*(__int64*)((char*)*(__int64*)((char*)ptr + 0x210) + 8))(ptr + 528, PowerArmor_GetArmorKeyword(obj, obj2, value), 0) != 0) {
                ptr2 = *(__int64*)((char*)obj2 + 8);
                index = 0;
                again:
                if (ptr2 != 0) {
                    flag = (*(unsigned char*)((char*)ptr2 + 0x24) & 7) != 0;
                    if (flag == 0) {
                        ++index;
                    }
                    ptr2 = *(__int64*)((char*)ptr2 + 0x10);
                    if (flag == 0) goto again;
                }
                BSTArray_Add_3(*(__int64*)((char*)obj + 8), *(__int64*)obj2, index);
            }
        }
    }
    return 1;
}
}   // namespace f4m_1409d1130

// @f4 0x1409d54d0
// <lambda_9b45627d313426539d5fe5fa7caef8fd>::operator()   powerarmor.cpp:3309
namespace f4m_1409d54e0 {
struct Actor;
struct Form
{
    void* dispatch;
    void* sources;
    uint32_t flags;
    uint32_t id;
    uint16_t state;
    uint8_t type;
};

struct ExtraDataList
{
    void* records;
    void* types;
    void* metadata;
};

struct InventoryLock
{
    uint32_t threadId;
    uint32_t depth;
};

struct StackData
{
    void* next;
    ExtraDataList extras;
    InventoryLock lock;
};

struct StackReference
{
    void* inventory;
    void* entry;
    void* metadata;
    StackData* stack;
};

struct InventoryEntry
{
    Form* form;
    StackReference* reference;
};

struct ActorReference
{
    Actor* actor;
};

struct Collection;
struct InventoryVisitor
{
    ActorReference* owner;
    Collection* collection;
    Form** selected;
};

extern const void* DAT_142c5c928[];
extern const void* DAT_142d11288[];
extern char CompareObjects_2;

struct CheckStackId
{
    const void* dispatch;
    uint32_t stackId;
};

struct RemoveLeveledExtra
{
    const void* dispatch;
    bool remove;
    bool preserve;
};

void BSReadWriteLock_LockForRead(InventoryLock* lock);
void BSReadWriteLock_UnlockRead(InventoryLock* lock);
bool BaseExtraList_HasExtra(const ExtraDataList* extras, uint8_t type);
void TESObjectREFR_FindAndWriteStackDataForInventoryItem(Actor* owner, Form* form, CheckStackId* check, RemoveLeveledExtra* action,
                  const void* filter, bool update);
void BSTArray_Add_5(Collection* collection, Form* form, StackReference* reference);
bool PowerArmor_IsPowerArmorBattery(Form* form);

struct ExtraDataGuard
{
    InventoryLock* lock;

    void Enter(InventoryLock* target)
    {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

uint32_t lambda_9b45627d_op_call(InventoryVisitor* visitor, const InventoryEntry& entry)
{
    Form* form = entry.form;
    if (form && form->type == 0x1d)
    {
        StackData* stack = entry.reference->stack;
        ExtraDataGuard guard;
        guard.Enter(&stack->lock);
        const bool hasLeveledExtra = BaseExtraList_HasExtra(&stack->extras, 0x2e);
        guard.Leave();

        if (hasLeveledExtra)
        {
            ActorReference* owner = visitor->owner;
            Form* baseForm = entry.form;
            CheckStackId check = { DAT_142c5c928, 0 };
            RemoveLeveledExtra remove = { DAT_142d11288, true, false };
            TESObjectREFR_FindAndWriteStackDataForInventoryItem(owner->actor, baseForm, &check, &remove, &CompareObjects_2, true);
        }
        BSTArray_Add_5(visitor->collection, form, entry.reference);
    }
    else if (PowerArmor_IsPowerArmorBattery(form))
    {
        *visitor->selected = form;
    }
    return 1;
}
}   // namespace f4m_1409d54e0

// @f4 0x1409d5600
// <lambda_53e9ad9373d83ffc909bc9e4a83a700d>::operator()   powerarmor.cpp:3334
namespace f4m_1409d5610 {
struct ActorData;
struct Inventory;
struct InstanceData;
struct EquipSlot;
struct RefCounted;
struct ObjB;
struct VTableBig;
struct TESForm;

struct Actor
{
    ActorData* m0;
    void* m8;
};

struct ActorData
{
    uint8_t pad0[0xf8];
    Inventory* mf8;
};

struct Inventory
{
    uint8_t pad0[0x78];
    uint8_t lock78;
};

struct InstanceData
{
    void* m0;
};

struct EquipSlot
{
    void* m0;
};

struct RefCounted
{
    virtual void destroy(int);
    int refCount;
};

struct ObjB
{
    void* m0;
};

struct VTableBig
{
    virtual void v0() {} virtual void v1() {} virtual void v2() {} virtual void v3() {}
    virtual void v4() {} virtual void v5() {} virtual void v6() {} virtual void v7() {}
    virtual void v8() {} virtual void v9() {} virtual void v10() {} virtual void v11() {}
    virtual void v12() {} virtual void v13() {} virtual void v14() {} virtual void v15() {}
    virtual void v16() {} virtual void v17() {} virtual void v18() {} virtual void v19() {}
    virtual void v20() {} virtual void v21() {} virtual void v22() {} virtual void v23() {}
    virtual void v24() {} virtual void v25() {} virtual void v26() {} virtual void v27() {}
    virtual void v28() {} virtual void v29() {} virtual void v30() {} virtual void v31() {}
    virtual void v32() {} virtual void v33() {} virtual void v34() {} virtual void v35() {}
    virtual void v36() {} virtual void v37() {} virtual void v38() {} virtual void v39() {}
    virtual void v40() {} virtual void v41() {} virtual void v42() {} virtual void v43() {}
    virtual void v44() {} virtual void v45() {} virtual void v46() {} virtual void v47() {}
    virtual void v48() {} virtual void v49() {} virtual void v50() {} virtual void v51() {}
    virtual void v52() {} virtual void v53() {} virtual void v54() {} virtual void v55() {}
    virtual void v56() {} virtual void v57() {} virtual void v58() {} virtual void v59() {}
    virtual void v60() {} virtual void v61() {} virtual void v62() {} virtual void v63() {}
    virtual void v64() {} virtual void v65() {} virtual void v66() {} virtual void v67() {}
    virtual void v68() {} virtual void v69() {} virtual void v70() {} virtual void v71() {}
    virtual void v72() {} virtual void v73() {} virtual void v74() {} virtual void v75() {}
    virtual void v76() {} virtual void v77() {} virtual void v78() {} virtual void v79() {}
    virtual void v80() {} virtual void v81() {} virtual void v82() {} virtual void v83() {}
    virtual void v84() {} virtual void v85() {} virtual void v86() {} virtual void v87() {}
    virtual void v88() {} virtual void v89() {} virtual void v90() {} virtual void v91() {}
    virtual void v92() {} virtual void v93() {} virtual void v94() {} virtual void v95() {}
    virtual void v96() {} virtual void v97() {} virtual void v98() {} virtual void v99() {}
    virtual void v100() {} virtual void v101() {} virtual void v102() {} virtual void v103() {}
    virtual void v104() {} virtual void v105() {} virtual void v106() {} virtual void v107() {}
    virtual void v108() {}
    virtual void call368(void*, void*);
};

struct Functor
{
    void* vt;
    void* alloc;
};

struct ObjInst
{
    void* form;
    void* ref;
};

struct Lambda2
{
    void* pc;
    void* pd;
};

struct Lambda1
{
    void* pa;
    void* pb;
};

struct Low
{
    volatile uint32_t flags;
    uint32_t pad04;
    void* data;
    uint32_t cap;
    uint32_t pad14;
    uint32_t size;
    uint32_t pad1c;
    void* f0;
    uint32_t f8;
    uint32_t fc;
    void* g0;
    uint64_t g8;
    uint64_t h0;
    uint64_t spare48;
    Low() {}
};

extern void* DAT_1459d75c8;
extern unsigned char DAT_142c52e70[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_dtor(void*);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void*);
int BSTArrayBase_AddUninitialized(void*, void*, int, int);
void BSReadWriteLock_UnlockRead(void*);
void BSReadWriteLock_LockForRead(void*);
void* TESObjectREFR_HasContainer(void*) throw();
void* BGSInventoryItem_GetScratchItem() throw();
void BSTArray_ForEach_2(void*, void*);
void TESContainer_ForEachContainerObject(void*, void*);
void BGSObjectInstance_ctor(void*, TESForm*, InstanceData*);
bool ActorEquipManager_EquipObject(void*, void*, void*, int, int, EquipSlot*, unsigned char, unsigned char, unsigned char, unsigned char, unsigned char);

uint32_t lambda_53e9ad93_op_call(Actor* apArg1, TESForm** apArg2)
{
    Functor functor;
    ObjInst inst;
    Lambda2 l2;
    Lambda1 l1;
    Low low;
    uint32_t uistackcount;
    void* outparam;
    uint32_t f = low.flags & 0x80000000;
    void* first = apArg1->m0;
    void* form = *apArg2;
    f |= 0x80000000;
    low.flags = f;
    uistackcount = 0;
    BSTArrayBase_ctor(&low.size);
    uint32_t count = low.flags;
    count &= 0x7fffffff;
    functor.vt = DAT_142c52e70;
    functor.alloc = &low;
    low.f0 = form;
    low.f8 = 1;
    low.fc = 4;
    low.g0 = first;
    low.g8 = 0;
    low.h0 = 0;
    uint32_t index = BSTArrayBase_AddUninitialized(&low.size, &functor, count, 4);
    if (index != 0xffffffff)
    {
        uint32_t* slot = (*(uint32_t*)&low.flags & 0x80000000) == 0 ? (uint32_t*)low.data : (uint32_t*)&low.data;
        uint32_t* elem = slot + index;
        if (elem != 0)
        {
            *elem = 0;
        }
    }
    VTableBig* root = *(VTableBig**)apArg1->m8;
    root->call368(&outparam, &low);
    ActorData* actor = apArg1->m0;
    l1.pa = apArg2;
    l1.pb = &uistackcount;
    void* inventory = actor->mf8;
    if (inventory != 0)
    {
        void* lock = (uint8_t*)inventory + 0x78;
        BSReadWriteLock_LockForRead(lock);
        BSTArray_ForEach_2((uint8_t*)inventory + 0x58, &l1);
        if (lock != 0)
        {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
    else
    {
        ObjB* scratch = (ObjB*)TESObjectREFR_HasContainer(actor);
        if (scratch != 0)
        {
            void* scratchItem = BGSInventoryItem_GetScratchItem();
            l2.pc = scratchItem;
            l2.pd = &l1;
            TESContainer_ForEachContainerObject(scratch, &l2);
        }
    }
    InstanceData* instanceData = 0;
    BGSObjectInstance_ctor(&inst, *apArg2, instanceData);
    EquipSlot* slot = 0;
    ActorEquipManager_EquipObject(DAT_1459d75c8, apArg1->m0, &inst, uistackcount, 1, slot, 0, 0, 0, 0, 0);
    RefCounted* ref = (RefCounted*)inst.ref;
    if (ref != 0)
    {
        if (_InterlockedDecrement((long*)&ref->refCount) == 0)
        {
            ref->destroy(1);
        }
    }
    if ((*(uint32_t*)&low.flags & 0x80000000) != 0 || low.data != 0)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(&low);
        low.size = 0;
    }
    BSTArrayBase_dtor(&low.size);
    return 1;
}
}   // namespace f4m_1409d5610

// @f4 0x1409d6170
// <lambda_74592beae2826dd855a2ad141d2bac55>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409d6180 {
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
bool lambda_74592bea_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409d6180

// @f4 0x1409d6340
// <lambda_79fd7b9c7c7de2a1bf0f78f7b1d3ad8c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409d6350 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1409d6350 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1409d6350 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1409d6350* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry1409d6350* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_79fd7b9c_op_call(void* context, Entry1409d6350** item)
{
    EntryManager1409d6350* manager = DAT_1458cd0a0;
    Entry1409d6350* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1409d6350

// @f4 0x1409d7130
// <lambda_ae2713e47b8f378d156f999d039746bb>::operator()   bgsobjectinstanceextra.h:164
namespace f4m_1409d7140 {
// addr: 0x1403546d0
// src: reasoned

struct LookupForm_1403546d0
{
    char unknown000[0x10];
    uint32_t flags;

    bool IsFlag7() const { return (flags >> 7) & 1; }
};

LookupForm_1403546d0* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

struct Entry_1403546d0
{
    uint32_t formID;
    bool unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target_1403546d0;

int32_t lambda_1574ab7f_op_call(Target_1403546d0* target, LookupForm_1403546d0* form, bool option);

struct VisitContext_1403546d0
{
    bool* filtered;
    Target_1403546d0* target;

    int32_t Visit(LookupForm_1403546d0* form, const Entry_1403546d0* entry)
    {
        int32_t result = 1;
        if (!entry->unk06 && (!*filtered || !form->IsFlag7()))
            result = lambda_1574ab7f_op_call(target, form, entry->unk04);
        return result;
    }
};

struct EntryVisitor_1403546d0
{
    VisitContext_1403546d0* context;

    int32_t lambda_ae2713e4_op_call(const Entry_1403546d0* entry);
};

int32_t EntryVisitor_1403546d0::lambda_ae2713e4_op_call(const Entry_1403546d0* entry)
{
    int32_t result = 1;
    LookupForm_1403546d0* form = BGSObjectInstanceExtra_GetModFromID(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace f4m_1409d7140

// @f4 0x1409d77f0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_037cda4001602e94609d4fb6ad97afc8> >   bstarray.h:712
namespace f4m_1409d7800 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* ptr) : current(ptr) {}
        const T& operator*() const { return *current; }
        const_iterator& operator++()
        {
            ++current;
            return *this;
        }
        bool operator!=(const const_iterator& other) const { return current != other.current; }

        const T* current;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : (const T*)data); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : (const T*)data + size); }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor) const;
};

class TESBoundObject;

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        unsigned char pad00[0x10];
        Stack* pNextStack;
    };

    unsigned int GetStackCount() const;

    template <class Functor>
    __forceinline BSContainer::ForEachResult ForEachStack(const Functor& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        Stack* pStack = pStackData;
        while (pStack)
        {
            arFunctor(*pStack, eResult);
            pStack = pStack->pNextStack;
            if (eResult == BSContainer::kContinue)
                continue;
            break;
        }
        return eResult;
    }

    TESBoundObject* pObject;
    Stack* pStackData;
};

// BGSInventoryItem::Stack::IsUIEqual
bool BGSInventoryItem_Stack_op_equals(const BGSInventoryItem::Stack* apStack, const BGSInventoryItem::Stack* apOther);

// Counts the stacks before the first one that looks the same in the UI as the reference item's stack.
struct CountStacksBeforeFunctor
{
    __forceinline void operator()(const BGSInventoryItem::Stack& arStack, BSContainer::ForEachResult& arResult) const
    {
        if (BGSInventoryItem_Stack_op_equals(rItem.pStackData, &arStack))
            arResult = BSContainer::kStop;
        else
            ++ruiCount;
    }

    const BGSInventoryItem& rItem;
    unsigned int& ruiCount;
};

// The lambda in PowerArmor.cpp: finds the stack index of the reference item among the inventory's items of the same form.
struct FindStackIndexFunctor
{
    __forceinline BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        if (arItem.pObject == rItem.pObject)
        {
            CountStacksBeforeFunctor kCounter = { rItem, ruiCount };
            eResult = arItem.ForEachStack(kCounter);
            if (ruiCount >= arItem.GetStackCount())
                ruiCount = 0;
        }
        return eResult;
    }

    const BGSInventoryItem& rItem;
    unsigned int& ruiCount;
};

// src: PC_PDB_2019 0x1409d7800
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<FindStackIndexFunctor>(const FindStackIndexFunctor& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_1409d7800

// @f4 0x1409d8bf0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_fdcdf72a6163c4eb4356d1af411aac53> >   bstarray.h:712
namespace f4m_1409d8c00 {
struct Item16_FUN_1409d8c00 { void* a; void* b; };

bool BGSInventoryItem_IsEquipped(Item16_FUN_1409d8c00* item, void* arg);
int lambda_8a9b1853_op_call(void* context, Item16_FUN_1409d8c00* item);

struct Visitor_FUN_1409d8c00
{
    void* context;

    int operator()(Item16_FUN_1409d8c00* item)
    {
        if (BGSInventoryItem_IsEquipped(item, 0))
            return lambda_8a9b1853_op_call(context, item);
        return 1;
    }
};

struct ItemArray_FUN_1409d8c00
{
    Item16_FUN_1409d8c00* data;     // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0C;
    uint32_t size;                  // 0x10

    Item16_FUN_1409d8c00* begin() { return size == 0 ? 0 : data; }
    Item16_FUN_1409d8c00* end() { return size == 0 ? 0 : data + size; }

    int BSTArray_ForEach_9(Visitor_FUN_1409d8c00& visit);
};

int ItemArray_FUN_1409d8c00::BSTArray_ForEach_9(Visitor_FUN_1409d8c00& visit)
{
    Item16_FUN_1409d8c00* it = begin();
    Item16_FUN_1409d8c00* last = end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = visit(it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1409d8c00

// @f4 0x1409d8c80
// BGSInventoryList::ForEach<<lambda_fdcdf72a6163c4eb4356d1af411aac53> >   bgsinventorylist.h:151
namespace f4m_1409d8c90 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void BSReadWriteLock_LockForRead();  // LockForRead
    void BSReadWriteLock_UnlockRead();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void BSTArray_ForEach_9(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct LockedContainerOwner {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void BGSInventoryList_ForEach_4(LockedContainerOwner* owner, LockedVisitor& visitor)
{
    BSAutoReadLock locker(&owner->lock);
    BSTArray_ForEach_9(reinterpret_cast<LockedContainer*>(owner->container), visitor);
}
}   // namespace f4m_1409d8c90

// @f4 0x1409d8d40
// BGSInventoryList::ForEach<<lambda_fde4714dd9868beeeac228be915a043a> >   bgsinventorylist.h:151
namespace f4m_1409d8d50 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void BSReadWriteLock_LockForRead();  // LockForRead
    void BSReadWriteLock_UnlockRead();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void BSTArray_ForEach_10(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct LockedContainerOwner {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void BGSInventoryList_ForEach_5(LockedContainerOwner* owner, LockedVisitor& visitor)
{
    BSAutoReadLock locker(&owner->lock);
    BSTArray_ForEach_10(reinterpret_cast<LockedContainer*>(owner->container), visitor);
}
}   // namespace f4m_1409d8d50

// @f4 0x1409d9180
// BGSObjectInstanceExtra::ForEachAttachmentAndIndex<<lambda_b13e0143e9b63f930d20df032f94bda3> >   bgsobjectinstanceextra.h:175
namespace f4m_1409d9190 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_3(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentAndIndex_3(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_3(object, &holderPtr);
}
}   // namespace f4m_1409d9190

// @f4 0x1409d91b0
// BGSObjectInstanceExtra::ForEachAttachmentAndIndex<<lambda_ce0f86c7af4c298660dc1373472b6b35> >   bgsobjectinstanceextra.h:175
namespace f4m_1409d91c0 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_4(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentAndIndex_4(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_4(object, &holderPtr);
}
}   // namespace f4m_1409d91c0

// @f4 0x1409d99b0
// TESContainer::ForEachContainerObject<<lambda_c3f739a547425ec10693978b8282ce76> >   tescontainer.h:183
namespace f4m_1409d99c0 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t lambda_9b45627d_op_call(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = lambda_9b45627d_op_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_10(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_1409d99c0

// @f4 0x1409d9f60
// TESObjectREFR::ForEachEquippedItem<<lambda_e1854635be5744bf6b16bf55cd4f0800> >   tesobjectrefr.h:1068
namespace f4m_1409d9f70 {
// Read lock taken around the walk.  src: reasoned (lock/unlock pair on +0x78)
struct EntryLock1409d9f70 {
    uint32_t words[2];
};

void BSReadWriteLock_LockForRead(EntryLock1409d9f70* lock) throw();
void BSReadWriteLock_UnlockRead(EntryLock1409d9f70* lock) throw();

struct ReadLockGuard1409d9f70 {
    EntryLock1409d9f70* lock;
    ReadLockGuard1409d9f70(EntryLock1409d9f70* target) : lock(target) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard1409d9f70()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

// 16-byte entry.  src: reasoned layout
struct Entry1409d9f70 {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList1409d9f70 {
    uint8_t unk00[0x58];
    Entry1409d9f70* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock1409d9f70 lock;

    inline Entry1409d9f70* Begin() { return !count ? 0 : entries; }
    inline Entry1409d9f70* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner1409d9f70 {
    uint8_t unk00[0xf8];
    EntryList1409d9f70* list;
};

struct EntryVisitor1409d9f70;

bool BGSInventoryItem_IsEquipped(Entry1409d9f70* entry, void* filter) throw();
uint32_t lambda_e1854635_op_call(EntryVisitor1409d9f70* visitor, Entry1409d9f70* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries_1409d9f70(EntryOwner1409d9f70* owner, EntryVisitor1409d9f70* visitor)
{
    EntryList1409d9f70* list = owner->list;
    if (!list)
        return;
    ReadLockGuard1409d9f70 guard(&list->lock);
    struct { Entry1409d9f70* p; } it;
    it.p = list->Begin();
    Entry1409d9f70* end = list->End();
    for (; it.p != end; ++it.p) {
        if (BGSInventoryItem_IsEquipped(it.p, 0)) {
            if (lambda_e1854635_op_call(visitor, it.p) != 1)
                break;
        }
    }
}
}   // namespace f4m_1409d9f70

// @f4 0x1409dafd0
// BGSObjectInstanceExtra::ForEachMod<<lambda_1f7c5a07d6bbfc037b6407cd62c446ae> >   bgsobjectinstanceextra.h:162
namespace f4m_1409dafe0 {
struct MaterialData;
struct MaterialVisitor;

void BGSObjectInstanceExtra_ForEachModIndexData_2(MaterialData* data, MaterialVisitor* const& visitor);

void BGSObjectInstanceExtra_ForEachMod_3(MaterialData* data, MaterialVisitor* visitor)
{
    MaterialVisitor* activeVisitor = visitor;
    BGSObjectInstanceExtra_ForEachModIndexData_2(data, activeVisitor);
}
}   // namespace f4m_1409dafe0

// @f4 0x1409daff0
// BGSObjectInstanceExtra::ForEachMod<<lambda_efda3b11bb9378803fb83cc71c756e49> >   bgsobjectinstanceextra.h:162
namespace f4m_1409db000 {
class ValueOwner;
class PassedValue;

void BGSObjectInstanceExtra_ForEachModIndexData_4(ValueOwner* owner, PassedValue** value);  // works on the value through its address

// src: reasoned name (one instance of a by-value wrapper template). Passes the value on by address.
void BGSObjectInstanceExtra_ForEachMod_4(ValueOwner* owner, PassedValue* value)
{
    PassedValue* copy = value;
    BGSObjectInstanceExtra_ForEachModIndexData_4(owner, &copy);
}
}   // namespace f4m_1409db000

// @f4 0x1409db010
// BGSObjectInstanceExtra::ForEachModIndexData<<lambda_576f6a9b9417e41451e7eb2d9e92d4d9> >   bgsobjectinstanceextra.h:144
namespace f4m_1409db020 {
void* BGSObjectInstanceExtra_GetModFromID(uint32_t formId);

struct RecordTable_1409db020 {
    uint8_t* payload;   
    uint32_t length;    
    uint32_t unk0c;     
};

struct TableEntry_1409db020 {
    uint32_t formId;    
    uint16_t unk04;     
    uint8_t unk06;      
    uint8_t unk07;      
};

struct FormRecord_1409db020 {
    void* unk00;        
    void* unk08;        
    uint32_t flags;     
    uint32_t unk14;     
    uint16_t unk18;     
    uint8_t unk1a;      
};

struct Inner_1409db020 {
    void** unk00;       
    void** unk08;       
    void** unk10;       
};

struct Context_1409db020 {
    uint8_t* unk00;     
    Inner_1409db020* unk08;   
};

struct TableOwner_1409db020 {
    void* unk00;          
    void* unk08;          
    void* unk10;          
    RecordTable_1409db020* table;   
};

bool Attachment_Mod_TryAttach3DRecurse(FormRecord_1409db020* record, void* a, int c, void* b);
void BGSObjectInstanceExtra_AddMod(void* a, FormRecord_1409db020* record, int b, uint8_t c, uint8_t d);

void BGSObjectInstanceExtra_ForEachModIndexData_4(void* object, void* contextPtr)
{
    TableOwner_1409db020* owner = (TableOwner_1409db020*)object;
    Context_1409db020** context = (Context_1409db020**)contextPtr;
    RecordTable_1409db020* table = owner->table;
    if (table == 0)
        return;

    uint32_t count = 0;
    TableEntry_1409db020* entries = 0;

    uint8_t* payload = table->payload;
    if (payload != 0)
    {
        uint8_t* trailer = payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 1; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 3;
                    entries = (TableEntry_1409db020*)(table->payload + offset);
                    count &= 0x1fffff;
                    goto scan;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    count = 0;

scan:
    for (uint32_t index = 0; index < count; ++index)
    {
        TableEntry_1409db020* entry = &entries[index];
        FormRecord_1409db020* record = (FormRecord_1409db020*)BGSObjectInstanceExtra_GetModFromID(entry->formId);
        if (record == 0)
            continue;

        Context_1409db020* ctx = *context;
        if (entry->unk06 != 0)
            continue;
        if (*ctx->unk00 != 0)
        {
            uint32_t flags = record->flags;
            if ((uint8_t)(flags >> 7) & 1)
                continue;
        }

        Inner_1409db020* inner = ctx->unk08;
        if (Attachment_Mod_TryAttach3DRecurse(record, *inner->unk00, 0, *inner->unk08))
        {
            BGSObjectInstanceExtra_AddMod(*inner->unk10, record, 0, 1, 1);
        }
    }
}
}   // namespace f4m_1409db020

// @f4 0x1409db300
// BGSObjectInstanceExtra::ForEachModIndexData<<lambda_e8c66abf8a83a94cc9d6b45c0db6d7fc> >   bgsobjectinstanceextra.h:144
namespace f4m_1409db310 {
struct Header {
    uint32_t size : 24;
    uint32_t tag : 8;
};

struct Item {
    uint32_t id;
    uint8_t arg;
    uint8_t field_05;
    uint8_t skip;
    uint8_t field_07;
};

struct Source {
    uint8_t* data;
    uint32_t offset;
};

struct Context {
    char* flags;
    void* target;
};

struct Object {
    uint8_t pad[0x10];
    uint32_t flags;
};

struct Owner {
    uint8_t pad[0x18];
    Source* source;
};

extern Object* BGSObjectInstanceExtra_GetModFromID(uint32_t id);
extern int lambda_16dcd331_op_call(void* target, Object* object, uint8_t arg);

// Visits each item of a packed table until a visitor stops it.
void BGSObjectInstanceExtra_ForEachModIndexData_2(Owner* self, Context** context)
{
    Source* source = self->source;
    if (!source)
        return;
    uint8_t* data = source->data;
    Item* items;
    uint32_t count;
    bool found = false;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + source->offset);
        if (header) {
            uint32_t sum = 0;
            for (uint32_t i = 0; i < 1; i++) {
                if (header->tag == 0) {
                    items = reinterpret_cast<Item*>(data + sum);
                    count = header->size >> 3;
                    found = true;
                    break;
                }
                if (header->tag == 0xff)
                    break;
                sum += header->size;
                header++;
            }
        }
    }
    if (!found) {
        items = 0;
        count = 0;
    }
    for (uint32_t index = 0; index < count; index++) {
        Item* item = &items[index];
        Object* object = BGSObjectInstanceExtra_GetModFromID(item->id);
        if (object) {
            Context* current = *context;
            if (!item->skip && (!*current->flags || !(static_cast<bool>(object->flags >> 7 & 1)))) {
                if (!lambda_16dcd331_op_call(current->target, object, item->arg))
                    return;
            }
        }
    }
}
}   // namespace f4m_1409db310

// @f4 0x142a74270
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_142a74280 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a74280()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a74280

// @f4 0x142a74300
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a74310 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_5;

void init_MaxKeyValue_5()
{
    atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a74310

// @f4 0x142a74310
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a74320 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_6;

void init_MaxKeyValue_6()
{
    atexit_f(&destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a74320

// @f4 0x142bc6450
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bc6460 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_11()
{
}
}   // namespace f4m_142bc6460

// @f4 0x142bc6460
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc6470 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142bc6470

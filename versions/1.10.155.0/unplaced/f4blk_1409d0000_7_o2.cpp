#include "f4_common.h"
#include "BSScrapArray.h"
#include <new>
#include "BSTArray.h"
#include <cstdint>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "BaseFormComponent.h"
#include "TESForm.h"
#include <intrin.h>


// 1.10.163: 0x1409d7c30
namespace f4m_1409d7c30 {
namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

struct QueueAddonsFunctor;

void* FUN_1401e2a10();

struct ArmorAddonEquipCheck
{
    virtual void unk00();
    virtual bool IsValid(void* apContext, bool abFlag);
};

struct ArmorAddonArray
{
    BSContainer::ForEachResult FUN_1409d76c0(QueueAddonsFunctor& arFunctor) const;
};

struct TESObjectARMO
{
    uint8_t unk00[0x1a];
    uint8_t formType;
    uint8_t unk1b[0x210 - 0x1b];
    ArmorAddonEquipCheck kEquipCheck;
    uint8_t unk218[0x2a8 - 0x218];
    ArmorAddonArray kAddons;
};

struct InventoryStack
{
    uint8_t unk00[0x10];
    InventoryStack* pNextStack;
    uint8_t unk18[0x24 - 0x18];
    uint16_t usFlags;

    bool IsEquipped() const { return ((usFlags >> 4) & 1) != 0; }
    bool HasSlotFlags() const { return (usFlags & 7) != 0; }
};

struct BGSInventoryItem
{
    TESObjectARMO* pObject;
    InventoryStack* pStackData;
};

struct QueueArmorAddonsClosure
{
    QueueAddonsFunctor& rFunctor;

    __forceinline BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        TESObjectARMO* pArmor = arItem.pObject;
        if (pArmor && pArmor->formType == 0x1D)
        {
            QueueAddonsFunctor& rAddonFunctor = rFunctor;
            InventoryStack* pStack = arItem.pStackData;
            BSContainer::ForEachResult eResult = BSContainer::kContinue;
            do
            {
                if (!pStack)
                    break;
                if (pStack->IsEquipped() || (pStack->HasSlotFlags() && !pArmor->kEquipCheck.IsValid(FUN_1401e2a10(), false)))
                {
                    ArmorAddonArray* pAddons = &pArmor->kAddons;
                    if (pAddons)
                        pAddons->FUN_1409d76c0(rAddonFunctor);
                }
                eResult = BSContainer::kContinue;
                pStack = pStack->pNextStack;
            } while (eResult == BSContainer::kContinue);
        }
        return BSContainer::kContinue;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& arFunctor) const;
};

// src: PC_PDB_2019 0x1409d7c30
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<QueueArmorAddonsClosure>(const QueueArmorAddonsClosure& arFunctor) const
{
    for (auto& rItem : *this)
    {
        if (arFunctor(rItem) != BSContainer::kContinue)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1409d7c30

// 1.10.163: 0x1409d7d20
namespace f4m_1409d7d20 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void FUN_141b10930();  // LockForRead
    void FUN_141b10bf0();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->FUN_141b10bf0();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void FUN_1409d7c30(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct LockedContainerOwner {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void FUN_1409d7d20(LockedContainerOwner* owner, LockedVisitor& visitor)
{
    BSAutoReadLock locker(&owner->lock);
    FUN_1409d7c30(reinterpret_cast<LockedContainer*>(owner->container), visitor);
}
}   // namespace f4m_1409d7d20

// 1.10.163: 0x1409d7d70
namespace f4m_1409d7d70 {
struct Handler_1409d7d70
{
    char pad00[0x208];
};

struct Item_1409d7d70
{
    char pad00[0x208];
    Handler_1409d7d70 handler;      // 0x208 (address passed on)
};

struct Packet_1409d7d70
{
    void* first;                    // 0x00
    uint8_t* cancel;                // 0x08
    void* third;                    // 0x10
    Item_1409d7d70** item;          // 0x18
};

struct Visitor_1409d7d70
{
    void* first;                    // 0x00
    uint8_t* cancel;                // 0x08
    void* third;                    // 0x10
};

void FUN_1409dacf0(void* handler, Packet_1409d7d70* packet) throw();

struct ItemList_1409d7d70
{
    char pad00[8];
    Item_1409d7d70** data;          // 0x08
    uint32_t pad10;
    uint32_t pad14;
    uint32_t size;                  // 0x18

    Item_1409d7d70** begin() { return size == 0 ? 0 : data; }
    Item_1409d7d70** end() { return size == 0 ? 0 : data + size; }

    int FUN_1409d7d70(Visitor_1409d7d70* visitor);
};

int ItemList_1409d7d70::FUN_1409d7d70(Visitor_1409d7d70* visitor)
{
    Item_1409d7d70** it = begin();
    Item_1409d7d70** last = end();
    int result = 1;
    for (; it != last; ++it)
    {
        Item_1409d7d70* item = *it;
        Packet_1409d7d70 packet = { visitor->first, visitor->cancel, visitor->third, &item };
        FUN_1409dacf0(&item->handler, &packet);
        result = *visitor->cancel == 0;
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1409d7d70

// 1.10.163: 0x1409d7e30
namespace f4m_1409d7e30 {
class Item;

class ItemVisitor
{
public:
    uint32_t FUN_1409d3100(Item* item);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t FUN_1409d7e30(ItemVisitor* visitor);

    uint8_t unknown000[0x8];
    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::FUN_1409d7e30(ItemVisitor* visitor)
{
    uint32_t result = 1;
    for (Item* item : *this)
    {
        result = visitor->FUN_1409d3100(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1409d7e30

// 1.10.163: 0x1409d7ea0
namespace f4m_1409d7ea0 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t FUN_1409d5610(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_1409d7ea0(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_1409d5610(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1409d7ea0

// 1.10.163: 0x1409d7f10
namespace f4m_1409d7f10 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t FUN_1409d34a0(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_1409d7f10(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_1409d34a0(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1409d7f10

// 1.10.163: 0x1409d7f80
namespace f4m_1409d7f80 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void FUN_141b10930();  // LockForRead
    void FUN_141b10bf0();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->FUN_141b10bf0();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void FUN_1409d7f10(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct LockedContainerOwner {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void FUN_1409d7f80(LockedContainerOwner* owner, LockedVisitor& visitor)
{
    BSAutoReadLock locker(&owner->lock);
    FUN_1409d7f10(reinterpret_cast<LockedContainer*>(owner->container), visitor);
}
}   // namespace f4m_1409d7f80

// 1.10.163: 0x1409d7fd0
namespace f4m_1409d7fd0 {
struct ItemForm;
struct Actor;
struct InventoryManager;

struct ItemInstanceData
{
    virtual void DeleteThis(uint32_t flags);
    long references;
};

struct ObjectInstance
{
    ItemForm* form;
    ItemInstanceData* data;
};

struct ItemIterator
{
    ItemForm** position;

    explicit ItemIterator(ItemForm** start) : position(start) {}
    ItemForm*& operator*() const { return *position; }
    void operator++() { ++position; }
    bool operator!=(const ItemIterator& end) const { return position != end.position; }
};

struct ItemArray
{
    void* dispatch;
    ItemForm** entries;
    uint64_t capacity;
    uint32_t count;
};

struct ActorReference
{
    void* dispatch;
    Actor* actor;
};

struct Visitor
{
    ActorReference* target;
};

extern InventoryManager* DAT_1459d75c8;
void FUN_1402f7b50(ObjectInstance* instance, ItemForm* form, ItemInstanceData* data);
void FUN_140e1c0b0(InventoryManager* manager, Actor* actor, ObjectInstance* instance, uint32_t count,
                  void* extra, int32_t slot, bool silent, bool force, bool playSound, bool defer, void* request);

uint32_t FUN_1409d7fd0(const ItemArray* items, Visitor* visitor)
{
    const uint32_t count = items->count;
    ItemForm** begin = 0;
    if (count)
        begin = items->entries;
    ItemIterator current(begin);
    ItemIterator end(count == 0 ? 0 : items->entries + count);

    for (; current != end; ++current)
    {
        ItemIterator& cursor = current;
        ObjectInstance instance;
        FUN_1402f7b50(&instance, *cursor, 0);
        FUN_140e1c0b0(DAT_1459d75c8, visitor->target->actor, &instance, 1,
                     0, -1, false, true, false, false, 0);
        ItemInstanceData* data = instance.data;
        if (data && !_InterlockedDecrement(&data->references))
            data->DeleteThis(1);
    }
    return 1;
}
}   // namespace f4m_1409d7fd0

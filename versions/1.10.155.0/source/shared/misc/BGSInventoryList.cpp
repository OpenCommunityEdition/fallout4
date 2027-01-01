#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>
#include "BSPointerHandle.h"
#include "MemoryManager.h"
#include "NiExtraData.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include <string.h>

// @f4 0x1401aafc0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1401aafd0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1401aafd0

// @f4 0x1401aafe0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1401aaff0 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1401aaff0

// @f4 0x1401ab020
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1401ab030 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1401ab030

// @f4 0x1401ab030
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401ab040 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401ab040

// @f4 0x1401ab080
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401ab090 {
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
}   // namespace f4m_1401ab090

// @f4 0x1401ab0d0
// BGSInventoryList::BGSInventoryList   bgsinventorylist.cpp:38
namespace f4m_1401ab0e0 {
struct BSTArrayBase_FUN_141b10d00 : BSTArrayBase { BSTArrayBase_FUN_141b10d00() throw(); };
struct BSTArrayHeapAllocator_FUN_141b10fd0 : BSTArrayHeapAllocator { BSTArrayHeapAllocator_FUN_141b10fd0() throw(); };

struct BSSpinLockInit : BSSpinLock
{
    BSSpinLockInit() throw() { owningThread = 0; lockCount = 0; }
};

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    BSReadWriteLock() throw();
    void LockForWrite() throw();
    void UnlockWrite() throw();

    uint32_t writeThread;
    volatile uint32_t lock;
};

struct WriteLockGuard
{
    explicit WriteLockGuard(BSReadWriteLock* l) throw() : lock(l) { lock->LockForWrite(); }
    ~WriteLockGuard() throw() { if (lock) lock->UnlockWrite(); }
    BSReadWriteLock* lock;
};

struct BSTArrayStandIn
{
    BSTArrayHeapAllocator_FUN_141b10fd0 alloc;
    BSTArrayBase_FUN_141b10d00 base;
    uint32_t pad;
};

// src: PC_PDB_2019
class BSTEventSource_InventoryListEvent
{
public:
    BSSpinLockInit lock;                // 0x00
    BSTArrayStandIn sinks;              // 0x08
    BSTArrayStandIn pendingRegisters;   // 0x20
    BSTArrayStandIn pendingUnregisters; // 0x38
    bool notifying;                     // 0x50
    BSTEventSource_InventoryListEvent() throw() : notifying(false) {}
};

class TESContainer;

struct BSPointerHandle_TESObjectREFR
{
    BSPointerHandle_TESObjectREFR(const BSPointerHandle_TESObjectREFR& other) throw() : native(other.native) {}
    uint32_t native;
};

class BGSInventoryList;
struct InventoryListCapture
{
    BGSInventoryList* self;
};
void TESContainer_ForEachContainerObject(const TESContainer* apContainer, InventoryListCapture* lambda) throw();

// src: PC_PDB_2019
class BGSInventoryList : public BSTEventSource_InventoryListEvent
{
public:
    BGSInventoryList(const TESContainer* apContainer, BSPointerHandle_TESObjectREFR ahOwner);

    BSTArrayStandIn DataA;                      // 0x58
    float fCachedWeight;                        // 0x70
    BSPointerHandle_TESObjectREFR hOwner;       // 0x74
    BSReadWriteLock RWLock;                     // 0x78
};

// src: PC_PDB_2019 0x1401ab0e0
BGSInventoryList::BGSInventoryList(const TESContainer* apContainer, BSPointerHandle_TESObjectREFR ahOwner)
    : fCachedWeight(-1.0f), hOwner(ahOwner)
{
    if (apContainer)
    {
        WriteLockGuard guard(&RWLock);
        InventoryListCapture capture = { this };
        TESContainer_ForEachContainerObject(apContainer, &capture);
    }
}
}   // namespace f4m_1401ab0e0

// @f4 0x1401ab240
// BGSInventoryList::InventoryWeightFunctor::operator()   bgsinventorylist.cpp:965
namespace f4m_1401ab250 {
class DispatchInterface1401ab250_c {
public:
    virtual void ReservedSlot0() = 0;
    virtual float Invoke() = 0;
};

uint32_t BGSInventoryList_InventoryWeightFunctor_op_call(uint64_t arg1)
{
    const float callResult1 = reinterpret_cast<DispatchInterface1401ab250_c*>(arg1)->Invoke();
    const float value3 = *reinterpret_cast<const float*>(arg1 + 0x8);
    *reinterpret_cast<float*>(arg1 + 0x8) = (callResult1 + value3);
    return 1;
}
}   // namespace f4m_1401ab250

// @f4 0x1401ab270
// BGSInventoryList::IsQuestObjectFunctor::operator()   bgsinventorylist.cpp:972
namespace f4m_1401ab280 {
extern "C" uint8_t BGSInventoryItem_IsQuestObject(void* self, uint32_t value);

struct FUN_1401ab280_Struct {
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0c;
};

extern "C" uint32_t BGSInventoryList_IsQuestObjectFunctor_op_call(FUN_1401ab280_Struct* self, FUN_1401ab280_Struct* other)
{
    if (*(uint64_t*)other == self->unk00) {
        self->unk0c = BGSInventoryItem_IsQuestObject(other, self->unk08);
        return 0;
    }
    return 1;
}
}   // namespace f4m_1401ab280

// @f4 0x1401ab2b0
// BGSInventoryList::CanUnequipObjectFunctor::operator()   bgsinventorylist.cpp:986
namespace f4m_1401ab2c0 {
struct Node_1401ab2c0 {
    char pad00[0x10];
    Node_1401ab2c0* next;       // 0x10
    void* ref;                  // 0x18
    char pad20[4];
    uint16_t flags;             // 0x24
};

struct Group_1401ab2c0 {
    void* key;                  // 0x00
    Node_1401ab2c0* first;      // 0x08
};

void* ExtraDataList_GetInstanceData(void* ref);

struct Matcher_1401ab2c0 {
    void* key;                  // 0x00
    void* target;               // 0x08
    int bit;                    // 0x10
    uint8_t result;             // 0x14

    int BGSInventoryList_CanUnequipObjectFunctor_op_call(Group_1401ab2c0* group);
};

int Matcher_1401ab2c0::BGSInventoryList_CanUnequipObjectFunctor_op_call(Group_1401ab2c0* group)
{
    int keepGoing = 1;
    if (group->key == key) {
        Node_1401ab2c0* node = group->first;
        do {
            if (!node)
                break;
            void* ref = target;
            if (ExtraDataList_GetInstanceData(node->ref) == ref && (node->flags & (1 << bit))) {
                uint32_t f = node->flags;
                f >>= 3;
                result = (uint8_t)(~f & 1);
                keepGoing = 0;
            }
            node = node->next;
        } while (keepGoing == 1);
        return 0;
    }
    return keepGoing;
}
}   // namespace f4m_1401ab2c0

// @f4 0x1401ab3a0
// BGSInventoryList::AddItem   bgsinventorylist.cpp:233
namespace f4m_1401ab3b0 {
struct InventoryStack;
struct ItemForm;
struct InventoryEventSink;
struct InventoryEventSinkArray
{
    InventoryEventSink** entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t size;
};
struct InventoryEventSource
{
    InventoryEventSinkArray sinks;
    InventoryEventSinkArray pendingAdds;
    InventoryEventSinkArray pendingRemovals;
    uint32_t lockOwner;
    uint32_t lockDepth;
    bool dispatching;
};
struct InventoryItem
{
    ItemForm* form;
    InventoryStack* stack;
};
struct InventoryWriteLock
{
    uint32_t ownerThread;
    uint32_t lockState;
};
struct Inventory
{
    InventoryEventSource events;
    InventoryItem* items;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t size;
    uint32_t flags;
    float cachedWeight;
    uint32_t ownerHandle;
    InventoryWriteLock writeLock;
};

bool BSReadWriteLock_IsWritingThread(InventoryWriteLock* lock);
void BSReadWriteLock_LockForWrite(InventoryWriteLock* lock);
void BSReadWriteLock_UnlockWrite(InventoryWriteLock* lock);
void BGSInventoryList_AddItem_PostLock(Inventory* inventory, ItemForm* form, InventoryStack* stack,
                   uint32_t* oldCount, uint32_t* newCount);

void BGSInventoryList_AddItem(Inventory* inventory, ItemForm* form, InventoryStack* stack,
                   uint32_t* oldCount, uint32_t* newCount)
{
    InventoryWriteLock* lock = &inventory->writeLock;
    if (BSReadWriteLock_IsWritingThread(lock))
    {
        BGSInventoryList_AddItem_PostLock(inventory, form, stack, oldCount, newCount);
    }
    else
    {
        BSReadWriteLock_LockForWrite(lock);
        BGSInventoryList_AddItem_PostLock(inventory, form, stack, oldCount, newCount);
        if (lock)
            BSReadWriteLock_UnlockWrite(lock);
    }
}
}   // namespace f4m_1401ab3b0

// @f4 0x1401ab9f0
// BGSInventoryList::AddItem   bgsinventorylist.cpp:206
namespace f4m_1401aba00 {
class TESBoundObject;
class ExtraDataList;

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return pPtr; }

private:
    T* pPtr;
};

class BSIntrusiveRefCounted {
protected:
    uint32_t refCount;
};

class BGSInventoryItem {
public:
    class Stack : public BSIntrusiveRefCounted {
    public:
        virtual ~Stack();
        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
        uint32_t uiCount;
        uint16_t usFlags;
    };

    template <class Visitor>
    BSContainer::ForEachResult ForEachStack(Visitor& visitor) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        const Stack* stack = spStackData.get();
        while (result == BSContainer::kContinue && stack) {
            result = visitor(*stack);
            stack = stack->spNextStack.get();
        }
        return result;
    }

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

class BGSInventoryList {
public:
    void AddItem(const BGSInventoryItem& arItem);
    void AddItem(TESBoundObject* apObject, const BGSInventoryItem::Stack& arStack, unsigned int* apStackID,
                 unsigned int* apIndex);
};

void BGSInventoryList::AddItem(const BGSInventoryItem& arItem)  // src: PC_PDB_2019 0x1401aba00
{
    auto addStack = [this, &arItem](const BGSInventoryItem::Stack& stack) {
        AddItem(arItem.pObject, stack, nullptr, nullptr);
        return BSContainer::kContinue;
    };
    arItem.ForEachStack(addStack);
}
}   // namespace f4m_1401aba00

// @f4 0x1401abc30
// BGSInventoryList::FindItemIndex   bgsinventorylist.cpp:95
namespace f4m_1401abc40 {
class TESBoundObject;

// src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes: the writing thread's id, then the lock count).
class BSReadWriteLock
{
public:
	void LockForRead();
	void UnlockRead();

	uint32_t uiWriterThread;
	volatile uint32_t uiLockCount;
};

// src: PC_PDB_2019 (BSAutoLock<BSReadWriteLock,BSAutoLockReadLockPolicy>: the read-lock policy of the scoped guard).
template <class T>
struct BSAutoLockReadLockPolicy
{
	static void Lock(T& arLock) { arLock.LockForRead(); }
	static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

class ExtraDataList
{
public:
	bool HasQuestObjectAlias() const;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	uint32_t QSize() const { return size; }
	T& operator[](uint32_t uiIndex) { return ((T*)this->data)[uiIndex]; }
	const T& operator[](uint32_t uiIndex) const { return ((const T*)this->data)[uiIndex]; }
};

template <class Event> class BSTEventSink;

// src: PC_PDB_2019 (BSTEventSource<Event>, 0x58 bytes: three sink arrays, the lock, the notifying flag).
template <class Event>
class BSTEventSource
{
public:
	BSTArray<BSTEventSink<Event>*> Sinks;
	BSTArray<BSTEventSink<Event>*> PendingRegisters;
	BSTArray<BSTEventSink<Event>*> PendingUnregisters;
	BSSpinLock Lock;
	bool bNotifying;
};

namespace BGSInventoryListEvent { struct Event; }

// src: PC_PDB_2019 (class BGSInventoryItem, 0x10 bytes: the object, then its stack list).
class BGSInventoryItem
{
public:
	// src: PC_PDB_2019 (BGSInventoryItem::Stack: vtable, ref count, next stack at 0x10, extra list at 0x18, count at 0x20).
	class Stack
	{
	public:
		virtual ~Stack();

		uint32_t uiRefCount;
		Stack* spNextStack;
		ExtraDataList* spExtra;
		uint32_t iCount;
		uint16_t usFlags;
	};

	TESBoundObject* pObject;
	Stack* spStackData;
};

// src: PC_PDB_2019 (class BGSInventoryList, 0x80 bytes).
class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event>
{
public:
	unsigned int FindItemIndex(const TESBoundObject* apObject) const;
	unsigned int GetQuestItemCount(const TESBoundObject* apObject) const;

	BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;
	float fCachedWeight;
	uint32_t hOwner;
	mutable BSReadWriteLock RWLock;
};

// src: PC_PDB_2019 0x1401abc40
unsigned int BGSInventoryList::FindItemIndex(const TESBoundObject* apObject) const
{
	BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(RWLock);
	unsigned int uiIndex = (unsigned int)-1;
	const BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>& rData = DataA;
	for (unsigned int i = 0; i < rData.QSize() && uiIndex == (unsigned int)-1; ++i)
	{
		if (rData[i].pObject == apObject)
			uiIndex = i;
	}
	return uiIndex;
}
}   // namespace f4m_1401abc40

// @f4 0x1401abdd0
// BGSInventoryList::SetEquipStateLocked   bgsinventorylist.cpp:161
namespace f4m_1401abde0 {
struct BoundObject;
struct InventoryItem {
    BoundObject* object;
    void* stack;
};
struct InventoryReadLock {
    uint32_t writer;
    uint32_t state;
};

void BSReadWriteLock_LockForRead(InventoryReadLock*);
void BSReadWriteLock_UnlockRead(InventoryReadLock*);
void BGSInventoryItem_SetEquipStateLocked(InventoryItem*, bool);

struct ReadAccess {
    InventoryReadLock* lock;

    void Enter(InventoryReadLock& target)
    {
        lock = &target;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

struct InventoryList {
    uint8_t eventState[0x58];
    InventoryItem* items;
    uint32_t capacity;
    uint32_t allocation;
    uint32_t count;
    uint32_t revision;
    float cachedWeight;
    uint32_t owner;
    InventoryReadLock lock;

    InventoryItem* Iterator(uint32_t index, uint32_t itemCount)
    {
        InventoryItem* result = 0;
        if (itemCount)
            result = items + index;
        return result;
    }

    void BGSInventoryList_SetEquipStateLocked(BoundObject* object, bool locked);
};

void InventoryList::BGSInventoryList_SetEquipStateLocked(BoundObject* object, bool locked)
{
    ReadAccess access;
    access.Enter(lock);
    const uint32_t itemCount = count;
    InventoryItem* current = Iterator(0, itemCount);
    InventoryItem* end = Iterator(itemCount, itemCount);
    for (; current != end; ++current) {
        if (current->object == object) {
            BGSInventoryItem_SetEquipStateLocked(current, locked);
            break;
        }
    }
    access.Leave();
}
}   // namespace f4m_1401abde0

// @f4 0x1401ac260
// BGSInventoryList::RemoveTemporaryItems   bgsinventorylist.cpp:587
namespace f4m_1401ac270 {
// Same code as 0x1401ac290 (matched). Original name unknown.

void BGSInventoryList_RemoveItemsConditionally(void*, void (*)());
void StackConditionFunctions_IsTemporary();

void BGSInventoryList_RemoveTemporaryItems(void* apArg1)
{
    BGSInventoryList_RemoveItemsConditionally(apArg1, StackConditionFunctions_IsTemporary);
}
}   // namespace f4m_1401ac270

// @f4 0x1401ac280
// BGSInventoryList::RemoveDefaultLeveledItems   bgsinventorylist.cpp:593
namespace f4m_1401ac290 {
void BGSInventoryList_RemoveItemsConditionally(void*, void (*)());
void StackConditionFunctions_IsLeveledItem();

void BGSInventoryList_RemoveDefaultLeveledItems(void* apArg1)
{
    BGSInventoryList_RemoveItemsConditionally(apArg1, StackConditionFunctions_IsLeveledItem);
}
}   // namespace f4m_1401ac290

// @f4 0x1401ac2a0
// BGSInventoryList::RemoveNonAliasItems   bgsinventorylist.cpp:599
namespace f4m_1401ac2b0 {
void BGSInventoryList_RemoveItemsConditionally(void*, void (*)());
void StackConditionFunctions_IsNotAliased();

void BGSInventoryList_RemoveNonAliasItems(void* apArg1)
{
    BGSInventoryList_RemoveItemsConditionally(apArg1, StackConditionFunctions_IsNotAliased);
}
}   // namespace f4m_1401ac2b0

// @f4 0x1401ac2c0
// BGSInventoryList::SetTorchTimer   bgsinventorylist.cpp:643
namespace f4m_1401ac2d0 {
// Sets the time left on the first stack of the first matching item (form type 0x22)
// in an inventory list, under the list's read lock.
// The callees are declared throw(): the game was built without exception unwinding,
// so the lock guard needs no unwind state.

extern uint32_t BSUntypedPointerHandle_hNull;
void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);

struct TESForm
{
	char pad00[0x1A];
	uint8_t formType;
};

struct StackDataCompareFunctor
{
	virtual bool Compare(void* a_stack) const;
};

struct StackDataWriteFunctor
{
	StackDataWriteFunctor() : shouldSplitStacks(true), transferEquippedToSplitStack(false) {}
	virtual void Write(void* a_owner, void* a_stack);

	bool shouldSplitStacks;
	bool transferEquippedToSplitStack;
};

struct BGSInventoryItem
{
	struct CheckStackIDFunctor : StackDataCompareFunctor
	{
		CheckStackIDFunctor(uint32_t a_id) : stackID(a_id) {}
		virtual bool Compare(void* a_stack) const;

		uint32_t stackID;
	};

	bool BGSInventoryItem_IsEquipped(uint32_t a_stackID) throw();
	void BGSInventoryItem_FindAndWriteStackData(const StackDataCompareFunctor& a_compare, StackDataWriteFunctor& a_write, void* a_owner, uint32_t* a_handle) throw();

	TESForm* object;
	void* stackData;
};

struct SetTimeLeftFunctor : StackDataWriteFunctor
{
	SetTimeLeftFunctor(float a_time) : timeLeft(a_time) {}
	virtual void Write(void* a_owner, void* a_stack);

	float timeLeft;
};

struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase
{
	struct iterator
	{
		iterator(BGSInventoryItem* a_ptr) : ptr(a_ptr) {}
		bool operator!=(const iterator& a_rhs) const { return ptr != a_rhs.ptr; }
		iterator& operator++() { ++ptr; return *this; }
		BGSInventoryItem* operator->() const { return ptr; }
		BGSInventoryItem* ptr;
	};

	iterator begin() { return iterator(size == 0 ? 0 : (BGSInventoryItem*)data); }
	iterator end() { return iterator(size == 0 ? 0 : (BGSInventoryItem*)data + size); }
};

struct ReadLocker
{
	ReadLocker(void* a_lock) : lock(a_lock) { BSReadWriteLock_LockForRead(lock); }
	~ReadLocker() { if (lock) BSReadWriteLock_UnlockRead(lock); }
	void* lock;
};

struct BGSInventoryList
{
	char pad00[0x58];
	ItemArray data;
	char pad70[0x8];
	char rwLock[8];

	void BGSInventoryList_SetTorchTimer(float a_timeLeft);
};

void BGSInventoryList::BGSInventoryList_SetTorchTimer(float a_timeLeft)
{
	ReadLocker locker(rwLock);


	for (ItemArray::iterator it = data.begin(), last = data.end(); it != last; ++it) {
		if (it->object && it->object->formType == 0x22 && it.ptr->BGSInventoryItem_IsEquipped(0)) {
			BGSInventoryItem::CheckStackIDFunctor compare(0);
			SetTimeLeftFunctor write(a_timeLeft);
			uint32_t handle = BSUntypedPointerHandle_hNull;
			it.ptr->BGSInventoryItem_FindAndWriteStackData(compare, write, 0, &handle);
			break;
		}
	}
}
}   // namespace f4m_1401ac2d0

// @f4 0x1401ac750
// BGSInventoryList::EnchantObject   bgsinventorylist.cpp:792
namespace f4m_1401ac760 {
class TESBoundObject;
class EnchantmentItem;

struct BSReadWriteLock1401ac760 {
    uint8_t data[8];
};

struct BGSInventoryItem1401ac760 {
    TESBoundObject* target;
    uint8_t pad08[8];
};

struct BGSInventoryList1401ac760 {
    uint8_t pad00[0x58];
    BGSInventoryItem1401ac760* items;
    uint8_t pad60[8];
    int32_t count;
    uint8_t pad6c[0xc];
    BSReadWriteLock1401ac760 lock;
};

void BSReadWriteLock_LockForRead(BSReadWriteLock1401ac760* lock) throw();
void BSReadWriteLock_UnlockRead(BSReadWriteLock1401ac760* lock) throw();
void BGSInventoryItem_Enchant(BGSInventoryItem1401ac760* item, EnchantmentItem* enchantment) throw();

struct ReadLockGuard1401ac760 {
    explicit ReadLockGuard1401ac760(BSReadWriteLock1401ac760* held) : lock(held)
    {
        BSReadWriteLock_LockForRead(lock);
    }
    ~ReadLockGuard1401ac760()
    {
        if (0 != lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    BSReadWriteLock1401ac760* lock;
};

class BGSInventoryList
{
public:
    void EnchantObject(TESBoundObject* apTargetObj, EnchantmentItem* apEnchantment);
};

// src: PC_PDB_2019 0x1401ac760
void BGSInventoryList::EnchantObject(TESBoundObject* apTargetObj, EnchantmentItem* apEnchantment)
{
    BGSInventoryList1401ac760* self = reinterpret_cast<BGSInventoryList1401ac760*>(this);
    ReadLockGuard1401ac760 guard(&self->lock);

    BGSInventoryItem1401ac760* end = nullptr;
    BGSInventoryItem1401ac760* begin = nullptr;
    unsigned int count = self->count;
    if (count) {
        begin = self->items;
        end = count + begin;
    }

    for (BGSInventoryItem1401ac760* item = begin; item != end; ++item) {
        if (item->target == apTargetObj) {
            BGSInventoryItem_Enchant(item, apEnchantment);
            break;
        }
    }
}
}   // namespace f4m_1401ac760

// @f4 0x1401ac870
// BGSInventoryList::FindAndWriteStackDataForItem   bgsinventorylist.cpp:848
namespace f4m_1401ac880 {
// addr: 0x1401ac880
// src: public symbol PC_PDB_2019 0x1401ac880
// BGSInventoryList::FindAndWriteStackDataForItem(arCompareFunc, arWriteFunc, abAlwaysContinue)

extern uint32_t hPlayer;
extern uint32_t BSUntypedPointerHandle_hNull;

class BSReadWriteLock_1401ac880;
class BSPointerHandle_1401ac880;
class BGSInventoryItem_1401ac880;
class StackDataCompareFunctor_1401ac880;
class StackDataWriteFunctor_1401ac880;

// BSReadWriteLock::LockForRead, UnlockRead, BGSInventoryItem::FindAndWriteStackData
extern void BSReadWriteLock_LockForRead(BSReadWriteLock_1401ac880* self) throw();
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock_1401ac880* self) throw();
extern bool BGSInventoryItem_FindAndWriteStackData(BGSInventoryItem_1401ac880* self, StackDataCompareFunctor_1401ac880& arCompareFunc, StackDataWriteFunctor_1401ac880& arWriteFunc, bool abCheckStackData, BSPointerHandle_1401ac880 ahOwner) throw();

class BSReadWriteLock_1401ac880 {
public:
    void LockForRead() throw() { BSReadWriteLock_LockForRead(this); }
    void UnlockRead() throw() { BSReadWriteLock_UnlockRead(this); }
    uint32_t m_lock;
    uint32_t m_readerCount;
    uint32_t m_writerThreadId;
};

class BSAutoReadLock_1401ac880 {
public:
    BSAutoReadLock_1401ac880(BSReadWriteLock_1401ac880* l) : lock(l) { lock->LockForRead(); }
    ~BSAutoReadLock_1401ac880() { if (lock) lock->UnlockRead(); }
    BSReadWriteLock_1401ac880* lock;
};

class BSPointerHandle_1401ac880 {
public:
    BSPointerHandle_1401ac880() {}
    BSPointerHandle_1401ac880(const BSPointerHandle_1401ac880& o) : m_value(o.m_value) {}
    uint32_t m_value;
};

class BGSInventoryItem_1401ac880 {
public:
    bool FindAndWriteStackData(StackDataCompareFunctor_1401ac880& arCompareFunc, StackDataWriteFunctor_1401ac880& arWriteFunc, bool abCheckStackData, BSPointerHandle_1401ac880 ahOwner) throw()
    {
        return BGSInventoryItem_FindAndWriteStackData(this, arCompareFunc, arWriteFunc, abCheckStackData, ahOwner);
    }
    void* pObject;
    void* pStackData;
};

class Iter_1401ac880 {
public:
    Iter_1401ac880(BGSInventoryItem_1401ac880* p) throw() : ptr(p) {}
    bool operator!=(const Iter_1401ac880& o) const throw() { return ptr != o.ptr; }
    Iter_1401ac880& operator++() throw() { ++ptr; return *this; }
    BGSInventoryItem_1401ac880* ptr;
};

class BGSInventoryList_1401ac880 {
public:
    void BGSInventoryList_FindAndWriteStackDataForItem(StackDataCompareFunctor_1401ac880& arCompareFunc, StackDataWriteFunctor_1401ac880& arWriteFunc, bool abAlwaysContinue) throw();

    BGSInventoryItem_1401ac880* begin() throw() { BGSInventoryItem_1401ac880* p = 0; if (size) p = data; return p; }
    BGSInventoryItem_1401ac880* end() throw() { BGSInventoryItem_1401ac880* p = 0; if (size) p = data + size; return p; }

    uint8_t pad00[0x58];
    BGSInventoryItem_1401ac880* data;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t size;
    uint32_t pad6c;
    float fCachedWeight;
    BSPointerHandle_1401ac880 hOwner;
    BSReadWriteLock_1401ac880 RWLock;
};

void BGSInventoryList_1401ac880::BGSInventoryList_FindAndWriteStackDataForItem(StackDataCompareFunctor_1401ac880& arCompareFunc, StackDataWriteFunctor_1401ac880& arWriteFunc, bool abAlwaysContinue) throw()
{
    BSPointerHandle_1401ac880 owner;
    owner.m_value = (hOwner.m_value == hPlayer) ? hPlayer : BSUntypedPointerHandle_hNull;
    BSAutoReadLock_1401ac880 guard(&RWLock);
    Iter_1401ac880 it = begin();
    Iter_1401ac880 last = end();
    for (; it != last; ++it) {
        if (it.ptr->FindAndWriteStackData(arCompareFunc, arWriteFunc, false, owner) && !abAlwaysContinue)
            break;
    }
}
}   // namespace f4m_1401ac880

// @f4 0x1401aca00
// BGSInventoryList::SetItemOwnership   bgsinventorylist.cpp:907
namespace f4m_1401aca10 {
struct BSReadWriteLock_1401aca10
{
    void BSReadWriteLock_LockForRead() throw(); // locks for reading
    void BSReadWriteLock_UnlockRead() throw(); // unlocks for reading

    uint64_t unk00;
};

// Holds a read lock for a scope.
struct ReadLocker_1401aca10
{
    ReadLocker_1401aca10(BSReadWriteLock_1401aca10* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~ReadLocker_1401aca10()
    {
        if (lock)
        {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock_1401aca10* lock;
};

class TESForm;

// src: RTTI
class BGSInventoryItem
{
public:
    // src: RTTI
    class CheckStackIDFunctor
    {
    public:
        CheckStackIDFunctor(uint32_t stackID) : stackID(stackID) {}
        virtual bool operator()(void* stack);

        uint32_t stackID; // 0x08
    };
};

// The base of the stack-writing functors.  src: modding community (BGSInventoryItem::StackDataWriteFunctor)
class StackDataWriteFunctor_1401aca10
{
public:
    StackDataWriteFunctor_1401aca10() : shouldSplitStacks(true), transferEquippedToSplitStack(false) {}
    virtual bool operator()(void* stack);

    bool shouldSplitStacks;            // 0x08
    bool transferEquippedToSplitStack; // 0x09
};

// src: RTTI
class SetItemOwnershipFunctor : public StackDataWriteFunctor_1401aca10
{
public:
    SetItemOwnershipFunctor(TESForm* owner) : owner(owner) {}
    virtual bool operator()(void* stack);

    TESForm* owner; // 0x10
};

class TESBoundObject;

// The item, the stack test and the change to apply, as one request.
struct StackRequest_1401aca10
{
    TESBoundObject**                       item;   // 0x00
    BGSInventoryItem::CheckStackIDFunctor* check;  // 0x08
    SetItemOwnershipFunctor*               change; // 0x10
};

struct Items_1401aca10
{
    void BSTArray_ForEach(StackRequest_1401aca10* request) throw(); // applies the change to matching stacks
};

struct InventoryList_1401aca10
{
    void BGSInventoryList_SetItemOwnership(TESBoundObject* item, uint32_t stackID, TESForm* owner);

    uint8_t                   unk00[0x58];
    Items_1401aca10           items; // 0x58
    uint8_t                   unk59[0x1F];
    BSReadWriteLock_1401aca10 lock;  // 0x78
};

// Sets the owner of the item's stack with the ID, under the read lock.
void InventoryList_1401aca10::BGSInventoryList_SetItemOwnership(TESBoundObject* item, uint32_t stackID, TESForm* owner)
{
    BGSInventoryItem::CheckStackIDFunctor check(stackID);
    SetItemOwnershipFunctor change(owner);
    StackRequest_1401aca10 request;
    request.item = &item;
    request.check = &check;
    request.change = &change;
    ReadLocker_1401aca10 locker(&lock);
    items.BSTArray_ForEach(&request);
}
}   // namespace f4m_1401aca10

// @f4 0x1401acb10
// BGSInventoryList::SaveGame   bgsinventorylist.cpp:348
namespace f4m_1401acb20 {
class BGSSaveFormBuffer;
class TESForm;
class TESBoundObject;

// src: PC_PDB_2019 0x1401a65e0
class BGSInventoryItem {
public:
    void SaveGame(BGSSaveFormBuffer* saveBuffer) const throw(); // Q14: Keep the lock cleanup in the normal path.

private:
    class Stack;
    TESBoundObject* object; // src: modding community
    Stack* stackData; // src: modding community
};

// src: PC_PDB_2019 0x140026fa0
template <class T>
class BSTArrayConstIterator {
public:
    explicit BSTArrayConstIterator(const T* first = nullptr) : item(first) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& other) : item(other.item) {}
    const T& operator*() const { return *item; }
    BSTArrayConstIterator& operator++() { ++item; return *this; }
    bool operator!=(const BSTArrayConstIterator& other) const { return item != other.item; }

private:
    const T* item;
};

// src: PC_PDB_2019 0x1401acb20 for the array and allocator types.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return this->size; }
    typedef BSTArrayConstIterator<T> const_iterator;
    const_iterator begin() const
    {
        const_iterator result;
        if (this->size)
            result = const_iterator(static_cast<const T*>(this->data));
        return result;
    }

    // Q14: Construct the end iterator from its selected pointer.
    const_iterator end() const
    {
        return const_iterator(this->size ? static_cast<const T*>(this->data) + this->size : nullptr);
    }
};

// src: modding community
template <class Event>
class BSTEventSink;

template <class Event>
class BSTEventSource {
    BSSpinLock lock;
    BSTArray<BSTEventSink<Event>*> sinks;
    BSTArray<BSTEventSink<Event>*> pendingRegisters;
    BSTArray<BSTEventSink<Event>*> pendingUnregisters;
    bool notifying;
};

namespace BGSInventoryListEvent {
    struct Event; // src: PC_PDB_2019 0x1401acb20
}

// src: PC_PDB_2019 0x140d0a110 for ExpandBuffer. Field names describe the write cursor and capacity.
class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    virtual TESForm* GetForm() const; // src: reasoned from the form restored after saving.

    void SaveData(const void* source, uint32_t size)
    {
        // Q14: Preserve a single word across buffer expansion.
        const bool isWord = size == sizeof(uint32_t);
        const uint32_t word = isWord ? *static_cast<const uint32_t*>(source) : 0;
        const uint32_t end = position + size;
        if (end > capacity)
            ExpandBuffer(end);

        if (isWord)
            *reinterpret_cast<uint32_t*>(buffer + position) = word;
        else
            memmove(buffer + position, source, size);
        position = end;
    }

protected:
    void ExpandBuffer(uint32_t capacity);

private:
    unsigned char* buffer;
    uint32_t capacity;
    uint32_t position;
};

// src: PC_PDB_2019 0x140d09510
struct BGSChangeFlags {
    uint32_t bits;
};

// src: PC_PDB_2019 0x1401acb20 for the header type. Field names follow the change-form record.
#pragma pack(push, 1)
struct BGSSaveLoadFormHeader {
    uint16_t formIDLow;
    uint8_t formIDHigh;
    BGSChangeFlags changeFlags;
    uint8_t formType;
    uint32_t dataLength;
    uint32_t uncompressedLength;
};
#pragma pack(pop)

// src: PC_PDB_2019 0x1401acb20
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
    BGSSaveLoadFormHeader Header;
    TESForm* pForm;
};

// src: PC_PDB_2019 0x141b10930 and 0x141b10bf0. The field names describe the lock state.
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

private:
    uint32_t owningThread;
    uint32_t lockCount;
};

// src: reasoned name for the scoped lock's read operations.
template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

// src: PC_PDB_2019 0x1401acb20 for the class and fields.
class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event> {
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

private:
    BSTArray<BGSInventoryItem> DataA;
    float fCachedWeight;
    uint32_t hOwner;
    mutable BSReadWriteLock RWLock;
};

// src: PC_PDB_2019 0x1401acb20
void BGSInventoryList::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    TESForm* const savedForm = apSaveGameBuffer->GetForm();
    const BGSChangeFlags savedChangeFlags = apSaveGameBuffer->Header.changeFlags;
    const BGSChangeFlags inventoryChangeFlags = {0x400};
    apSaveGameBuffer->Header.changeFlags = inventoryChangeFlags;
    apSaveGameBuffer->pForm = nullptr;

    int32_t ilistSize = static_cast<int32_t>(DataA.GetSize());
    apSaveGameBuffer->SaveData(&ilistSize, sizeof(ilistSize));

    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(RWLock);
        for (const BGSInventoryItem& item : DataA)
            item.SaveGame(apSaveGameBuffer);
    }

    // Q14: Restore the form and its change flags in separate assignments.
    apSaveGameBuffer->pForm = savedForm;
    apSaveGameBuffer->Header.changeFlags = savedChangeFlags;
}
}   // namespace f4m_1401acb20

// @f4 0x1401ad490
// BGSInventoryList::RemoveQuestAlias   bgsinventorylist.cpp:468
namespace f4m_1401ad4a0 {
extern uint32_t BSUntypedPointerHandle_hNull;

class TESObjectREFR;
class BGSRefAlias;

template <uint32_t Bits, uint32_t Gen>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_hNull) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() : Handle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

struct BSAutoReadLock {
    BSReadWriteLock* pLock;

    void Enter(BSReadWriteLock& arLock) {
        pLock = &arLock;
        pLock->LockForRead();
    }

    void Leave() {
        if (pLock) {
            pLock->UnlockRead();
        }
    }
};

class BGSInventoryItem {
public:
    class StackDataCompareFunctor {
    public:
        virtual void v0();
    };

    class StackDataWriteFunctor {
    public:
        StackDataWriteFunctor() : bShouldSplitStacks(true), bTransferEquippedToSplitStack(false) {}
        virtual void v0();

        bool bShouldSplitStacks;
        bool bTransferEquippedToSplitStack;
    };

    bool FindAndWriteStackData(
        StackDataCompareFunctor& arComparitor,
        StackDataWriteFunctor& arWriteControl,
        bool abUseOriginalStack,
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahOwner);

    uint64_t unk00;
    uint64_t unk08;
};

class RefMatchFunctor : public BGSInventoryItem::StackDataCompareFunctor {
public:
    RefMatchFunctor(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef)
        : hRef(ahRef)
    {
    }

    virtual void v0();

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
};

class RemoveQuestAliasFunctor : public BGSInventoryItem::StackDataWriteFunctor {
public:
    RemoveQuestAliasFunctor(const BGSRefAlias& arRefAlias)
        : rRefAlias(arRefAlias)
    {
    }

    virtual void v0();

    const BGSRefAlias& rRefAlias;
};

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
};

class BGSInventoryList {
public:
    // src: PC_PDB_2019 0x1401ad4a0
    void RemoveQuestAlias(
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef,
        const BGSRefAlias& arRefAlias);

    uint64_t unk00[11];
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;
    float fCachedWeight;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOwner;
    BSReadWriteLock RWLock;
};

// src: PC_PDB_2019 0x1401ad4a0
void BGSInventoryList::RemoveQuestAlias(
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef,
    const BGSRefAlias& arRefAlias)
{
    RefMatchFunctor comparitor(ahRef);
    RemoveQuestAliasFunctor writeControl(arRefAlias);

    BSAutoReadLock lock;
    lock.Enter(RWLock);

    for (BGSInventoryItem& item : DataA) {
        if (item.FindAndWriteStackData(
                comparitor,
                writeControl,
                false,
                BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >())) {
            break;
        }
    }

    lock.Leave();
}
}   // namespace f4m_1401ad4a0

// @f4 0x1401ad940
// <lambda_43104165bf068dec8f504e4640bfb8cc>::operator()   bgsbasealias.h:166
namespace f4m_1401ad950 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int lambda_43104165_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1401ad950

// @f4 0x1401ad970
// <lambda_43104165bf068dec8f504e4640bfb8cc>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_1401ad980 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_43104165(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1401ad980

// @f4 0x1401ad9b0
// <lambda_3e19872cdd7ba1f74cc79c25dd728fb9>::operator()   bgsinventorylist.cpp:48
namespace f4m_1401ad9c0 {
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
extern "C" void Template_Items_CreateInstanceDataForObjectAndExtra(__int64, __int64, int, int);
extern "C" __int64 ExtraDataList_ctor(__int64);
extern "C" void ExtraDataList_CreateInstanceData(__int64, __int64, unsigned char);
extern "C" __int64 TESForm_GetFormComponent(__int64, int);
extern "C" void BGSInventoryList_AddItem_2(__int64, __int64, int, __int64, unsigned short);
extern "C" void BSTArray_Add(__int64, __int64, __int64, int);
extern "C" __int64 MemoryManager_Allocate(__int64, int, int, int);
extern "C" void MemoryManager_UpdateInitState(__int64, __int64);

int lambda_3e19872c_op_call(__int64 a0, __int64 a1)
{
    int ret_p2;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    unsigned int v1010;
    __int64 v1015;
    __int64 v1024;
    unsigned int v1025;
    unsigned int v1026;
    __int64 v1027;
    __int64 v1028;
    unsigned int v1042;
    __int64 v1043;
    unsigned int v1044;
    unsigned int v1045;
    __int64 v1050;
    __int64 v1059;
    __int64 v1064;
    __int64 v1073;
    __int64 v1074;
    unsigned int v1075;
    unsigned int v1076;
    __int64 v1077;
    __int64 v1091;
    unsigned char v1092;
    __int64 v1093;
    __int64 v1108;
    __int64 v1107;
    __int64 v1109;
    unsigned int v1110;
    unsigned int v1125;
    __int64 v1131;
    __int64 v1132;
    __int64 v1133;
    unsigned int v1147;
    __int64 v1148;
    unsigned int v1149;
    unsigned int v1150;
    __int64 v1155;
    __int64 v1164;
    __int64 v1169;
    __int64 v1178;
    unsigned int v1179;
    __int64 v1180;
    __int64 v1181;
    unsigned int v1182;
    __int64 v1183;
    unsigned int v1184;
    __int64 v1185;
    unsigned int v1200;
    unsigned int v1204;
    unsigned int v1209;
    v1007 = (__int64)((__int64)(a1));
    v1008 = (__int64)((__int64)(a0));
    if ((__int64)(a1) != (__int64)0) {
        v1009 = (__int64)(*(__int64*)((char*)(v1007) + 8));
        v1010 = (unsigned int)((int)1414152783);
        v1015 = (__int64)TESForm_GetFormComponent((__int64)(v1009), (int)((int)(v1010)));
        if (v1015 != (__int64)0) {
            if ((int)*(int*)((char*)(v1015) + 24) != (int)0) {
                v1024 = (unsigned int)((unsigned int)0);
                v1025 = (unsigned int)((unsigned int)(v1024));
                if ((int)*(int*)((char*)(v1007)) <= (int)((unsigned int)(v1024))) goto L1401adac6;
                v1026 = (unsigned int)((unsigned int)(v1024) + (unsigned int)1);
                do {
                    if ((int)(*(int*)DAT_1438cce00) != (int)2) {
                        v1027 = (__int64)((__int64)DAT_1438cce00);
                        v1028 = (__int64)((__int64)DAT_1438cc980);
                        MemoryManager_UpdateInitState((__int64)(v1028), (__int64)(v1027));
                    }
                    v1042 = (unsigned int)((unsigned int)0);
                    v1043 = (__int64)((__int64)DAT_1438cc980);
                    v1044 = (unsigned int)((unsigned int)0);
                    v1045 = (unsigned int)(v1042 + (unsigned int)40);
                    v1050 = (__int64)MemoryManager_Allocate((__int64)(v1043), (int)((int)(v1045)), (int)((int)(v1044)), (int)((int)(v1042)));
                    if (v1050 != (__int64)0) {
                        v1059 = (__int64)(v1050);
                        v1064 = (__int64)ExtraDataList_ctor((__int64)(v1059));
                        v1073 = (__int64)(v1064);
                    } else {
                        v1073 = (__int64)(v1024);
                    }
                    v1074 = (__int64)(*(__int64*)((char*)(v1007) + 8));
                    v1075 = (unsigned int)((unsigned int)0);
                    v1076 = (unsigned int)((unsigned int)0);
                    v1077 = (__int64)(v1073);
                    Template_Items_CreateInstanceDataForObjectAndExtra((__int64)(v1074), (__int64)(v1077), (int)((int)(v1076)), (int)((int)(v1075)));
                    v1091 = (__int64)(*(__int64*)((char*)(v1007) + 8));
                    v1092 = (unsigned char)(v1026);
                    v1093 = (__int64)(v1073);
                    ExtraDataList_CreateInstanceData((__int64)(v1093), (__int64)(v1091), (unsigned char)(v1092));
                    v1107 = (__int64)(*(__int64*)((char*)(v1007) + 8));
                    v1108 = (__int64)(*(__int64*)((char*)(v1008)));
                    v1109 = (__int64)(v1073);
                    v1110 = (unsigned int)(v1026);
                    BGSInventoryList_AddItem_2((__int64)(v1108), (__int64)(v1107), (int)((int)(v1110)), (__int64)(v1109), (unsigned short)((unsigned short)(v1024)));
                    v1025 = (unsigned int)(v1025 + (unsigned int)1);
                } while ((int)(v1025) < (int)*(int*)((char*)(v1007)));
                v1125 = (unsigned int)(v1026);
                L1401adab3:;
                { ret_p2 = (int)((int)(v1125)); goto exit_p2; }
                L1401adac6:;
                v1125 = (unsigned int)((int)1);
                goto L1401adab3;
            }
        }
        v1131 = (__int64)(*(__int64*)((char*)(v1007) + 8));
        if ((unsigned char)*(unsigned char*)((char*)(v1131) + 26) != (unsigned char)56) {
            if ((int)(*(int*)DAT_1438cce00) != (int)2) {
                v1132 = (__int64)((__int64)DAT_1438cce00);
                v1133 = (__int64)((__int64)DAT_1438cc980);
                MemoryManager_UpdateInitState((__int64)(v1133), (__int64)(v1132));
            }
            v1147 = (unsigned int)((unsigned int)0);
            v1148 = (__int64)((__int64)DAT_1438cc980);
            v1149 = (unsigned int)((unsigned int)0);
            v1150 = (int)(v1147 + (unsigned int)40);
            v1155 = (__int64)MemoryManager_Allocate((__int64)(v1148), (int)((int)(v1150)), (int)((int)(v1149)), (int)((int)(v1147)));
            if (v1155 != (__int64)0) {
                v1164 = (__int64)(v1155);
                v1169 = (__int64)ExtraDataList_ctor((__int64)(v1164));
                v1178 = (__int64)(v1169);
            } else {
                v1178 = (unsigned int)((unsigned int)0);
            }
            v1179 = (unsigned int)(*(int*)((char*)(v1007)));
            v1180 = (__int64)(*(__int64*)((char*)(v1008)));
            v1181 = (__int64)(*(__int64*)((char*)(v1007) + 8));
            v1182 = (unsigned int)((int)1);
            v1183 = (__int64)(v1178);
            v1184 = (unsigned int)((v1179 < v1182) ? v1182 : v1179);
            v1185 = (__int64)(v1180 + (__int64)88);
            BSTArray_Add((__int64)(v1185), (__int64)(v1181), (__int64)(v1183), (int)((int)(v1184)));
            v1200 = (unsigned int)(v1182);
            { ret_p2 = (int)((int)(v1200)); goto exit_p2; }
        }
        v1204 = (unsigned int)((int)1);
        { ret_p2 = (int)((int)(v1204)); goto exit_p2; }
    }
    v1209 = (unsigned int)((int)1);
    ret_p2 = (int)((int)(v1209));
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_1401ad9c0

// @f4 0x1401adbb0
// <lambda_ed0f6f7e78a644a1fac4fd8d6a7624a9>::operator()   bgsinventorylist.cpp:122
namespace f4m_1401adbc0 {
extern "C" bool ExtraDataList_HasQuestObjectAlias(void* self);

extern "C" int lambda_ed0f6f7e_op_call(int** self, uint8_t* obj)
{
    bool result = ExtraDataList_HasQuestObjectAlias(*reinterpret_cast<void**>(obj + 0x18));
    if (result) {
        int* target = *self;
        *target += *reinterpret_cast<int*>(obj + 0x20);
    }
    return 1;
}
}   // namespace f4m_1401adbc0

// @f4 0x1401add20
// <lambda_c1fb6ff50931ac37409055679d5c1617>::operator()   bgsinventorylist.cpp:163
namespace f4m_1401add30 {
extern "C" void BGSInventoryItem_SetEquipStateLocked(void* self, uint8_t value);

struct FUN_1401add30_Struct {
    uint64_t* unk00;
    uint8_t* unk08;
};

extern "C" int lambda_c1fb6ff5_op_call(FUN_1401add30_Struct* self, uint64_t* key)
{
    uint64_t* ptr = self->unk00;
    uint64_t value = *ptr;
    if (*key == value) {
        uint8_t* flag = self->unk08;
        BGSInventoryItem_SetEquipStateLocked(key, *flag);
        return 0;
    }
    return 1;
}
}   // namespace f4m_1401add30

// @f4 0x1401add80
// <lambda_b62d42038759c6ee035d7a8b2e5165b1>::operator()   bgsinventorylist.cpp:212
namespace f4m_1401add90 {
struct Object;
struct Type1_8;

struct Object
{
	unsigned __int64 u0;
	Type1_8* p8;
};

struct Type1_8
{
	unsigned __int64 u0;
};

void BGSInventoryList_AddItem(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);

unsigned int lambda_b62d4203_op_call(Object* apThis, unsigned __int64 auiArg1)
{
	BGSInventoryList_AddItem(apThis->u0, apThis->p8->u0, auiArg1, 0, 0);
	return 1;
}
}   // namespace f4m_1401add90

// @f4 0x1401addd0
// <lambda_3c52449ba16d3d451e6e8aaacbad7121>::operator()   bgsinventorylist.cpp:414
namespace f4m_1401adde0 {
struct Node
{
    Node* unknown000;
};

void BGSInventoryItem_InitLoadGame(void* object, void* target);

int lambda_3c52449b_op_call(Node* object, void* target)
{
    BGSInventoryItem_InitLoadGame(target, object->unknown000->unknown000);
    return 1;
}
}   // namespace f4m_1401adde0

// @f4 0x1401ade10
// <lambda_e7988c4d6881d37437d1fa9819bd0068>::operator()   bgsinventorylist.cpp:425
namespace f4m_1401ade20 {
struct Holder_1401ade20
{
    void** ptr;
};

void BGSInventoryItem_FinishLoadGame(void* target, void* value);

int lambda_e7988c4d_op_call(void*** self, void* target)
{
    BGSInventoryItem_FinishLoadGame(target, **self);
    return 1;
}
}   // namespace f4m_1401ade20

// @f4 0x1401ade60
// <lambda_0a80f8bab31dff7d192ec5c6736b86fc>::operator()   bgsinventorylist.cpp:472
namespace f4m_1401ade70 {
extern uint32_t BSUntypedPointerHandle_hNull;

bool BGSInventoryItem_FindAndWriteStackData(void* target, void* first, void* second, void* unused, uint32_t* value);

struct PairRef_1401ade70 {
    void* first;     
    void* second;    
};

int lambda_0a80f8ba_op_call(const PairRef_1401ade70* pair, void* target)
{
    uint32_t value = BSUntypedPointerHandle_hNull;
    bool result = BGSInventoryItem_FindAndWriteStackData(target, pair->first, pair->second, 0, &value);
    return result ? 0 : 1;
}
}   // namespace f4m_1401ade70

// @f4 0x1401adeb0
// StackConditionFunctions::IsTemporary   bgsinventorylist.cpp:527
namespace f4m_1401adec0 {
struct Record_1401adec0
{
    unsigned char unknown[0x24];
    unsigned short value;
};

unsigned StackConditionFunctions_IsTemporary(const Record_1401adec0* self)
{
    return (self->value >> 5) & 1;
}
}   // namespace f4m_1401adec0

// @f4 0x1401aded0
// StackConditionFunctions::IsLeveledItem   bgsinventorylist.cpp:530
namespace f4m_1401adee0 {
// Same code as 0x141736de0 (matched). Original name unknown.

struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18;
};

void ExtraDataList_HasLeveledItem(void*);

void StackConditionFunctions_IsLeveledItem(Object* apArg1)
{
    ExtraDataList_HasLeveledItem(apArg1->m18);
}
}   // namespace f4m_1401adee0

// @f4 0x1401adfc0
// <lambda_338a4e1f3c3474465eba396d2aff2efd>::operator()   bgsinventorylist.cpp:645
namespace f4m_1401adfd0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x1a];
    unsigned char m1a; // +0x1a
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    float m0; // +0x0
};

struct StackObj40
{
    void* m0; // +0x0
    uint8_t m8;
    uint8_t m8_hi; // +0x8
    uint8_t pada[0x6];
    float m10; // +0x10
};

struct StackObj30
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    ~StackObj30() throw() {}
};

extern volatile int BSUntypedPointerHandle_hNull;
extern unsigned char DAT_142c5c928[];
extern unsigned char DAT_142c5cd18[];
unsigned char BGSInventoryItem_IsEquipped(Object*, int);
void BGSInventoryItem_FindAndWriteStackData(Object*, void*, void*, int, void*);

int lambda_338a4e1f_op_call(Object3* apArg1, Object* apArg2)
{
    StackObj30 tmp;
    StackObj40 tmp2;
    
    if (apArg2->m0 && apArg2->m0->m1a == 0x22)
    {
        int tmp3;
        if ((BGSInventoryItem_IsEquipped(apArg2, 0)) != 0)
        {
            (&tmp.m8)[0] = 0;
            tmp.m0 = DAT_142c5c928;
            tmp2.m10 = apArg1->m0->m0;
            tmp2.m0 = DAT_142c5cd18;
            tmp2.m8 = 0x1; tmp2.m8_hi = 0x0;
            tmp3 = BSUntypedPointerHandle_hNull;
            BGSInventoryItem_FindAndWriteStackData(apArg2, &tmp, &tmp2, 0, &tmp3);
            return 0;
        }
    }
    return 1u;
}
}   // namespace f4m_1401adfd0

// @f4 0x1401ae090
// <lambda_7e8b8629708157ec5e17dc220990c67f>::operator()   bgsinventorylist.cpp:666
namespace f4m_1401ae0a0 {
// src: PC_PDB_2019 0x1401ae0a0
// <lambda_7e8b8629708157ec5e17dc220990c67f>::operator()
// Lambda closure of BGSInventoryList::ModTorchTimer.

extern const unsigned char DAT_142c5ccd8[];  // BGSInventoryItem::HasExtraDataFunctor vtable
extern const unsigned char DAT_142c5cd28[];  // ModTimeLeftFunctor vtable
extern unsigned BSUntypedPointerHandle_hNull;                // BSUntypedPointerHandle<21,5>::hNull

struct TESBoundObject
{
    unsigned char pad[0x1A];
    unsigned char cFormType;  // src: PDB 1.10.155
};

struct BGSInventoryItem
{
    TESBoundObject* pObject;  // src: PDB 1.10.155
    void* spStackData;        // src: PDB 1.10.155
};

namespace InventoryFunctors
{
    struct __declspec(align(8)) StackDataCompareFunctor
    {
        void* __vftable;
    };

    struct __declspec(align(8)) HasExtraDataFunctor : StackDataCompareFunctor
    {
        unsigned char cExtraType;
    };

    struct __declspec(align(8)) StackDataWriteFunctor
    {
        void* __vftable;
        bool bShouldSplitStacks;
        bool bTransferEquippedToSplitStack;
    };

    struct __declspec(align(8)) SetTimeLeftFunctor : StackDataWriteFunctor
    {
        float fTime;
    };

    struct __declspec(align(8)) ModTimeLeftFunctor : SetTimeLeftFunctor
    {
        float fDelta;
    };
}

// src: PDB 1.10.155 (BGSInventoryList::ModTorchTimer::__l6::<lambda_...>)
struct ModTorchTimerClosure
{
    float* afDelta;
    float* fnewTime;
};

bool BGSInventoryItem_IsEquipped(BGSInventoryItem* apItem, bool abIgnoreEquipped);
void BGSInventoryItem_FindAndWriteStackData(BGSInventoryItem* apItem, InventoryFunctors::StackDataCompareFunctor* apComparitor,
                   InventoryFunctors::StackDataWriteFunctor* apWriteControl, bool abDefaultStack,
                   unsigned int* apHandleOut);

__int64 lambda_7e8b8629_op_call(ModTorchTimerClosure* aClosure, BGSInventoryItem* apItem)
{
    if (apItem->pObject == nullptr || apItem->pObject->cFormType != 34 || !BGSInventoryItem_IsEquipped(apItem, false))
        return 1;

    InventoryFunctors::HasExtraDataFunctor comparitor;
    comparitor.cExtraType = 39;
    comparitor.__vftable = (void*)DAT_142c5ccd8;

    InventoryFunctors::ModTimeLeftFunctor writeControl;
    float fDeltaTime = *aClosure->afDelta;
    writeControl.fTime = 0.0f;
    writeControl.fDelta = fDeltaTime;
    writeControl.bShouldSplitStacks = true;
    writeControl.bTransferEquippedToSplitStack = false;
    writeControl.__vftable = (void*)DAT_142c5cd28;

    unsigned int hMatchedOwner;
    hMatchedOwner = BSUntypedPointerHandle_hNull;
    BGSInventoryItem_FindAndWriteStackData(apItem, &comparitor, &writeControl, false, &hMatchedOwner);

    *aClosure->fnewTime = writeControl.fTime;
    return 0;
}
}   // namespace f4m_1401ae0a0

// @f4 0x1401ae180
// <lambda_ae86b58aca6893a838deb68841fac7d2>::operator()   bgsinventorylist.cpp:732
namespace f4m_1401ae190 {
class AlchemyItem;
class EnchantmentItem;
class TESBoundObject;
class TESObjectREFR;

// src: reasoned name for the result that controls inventory traversal.
namespace BSContainer
{
    enum ForEachResult
    {
        kStop,
        kContinue
    };
}

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

extern const ObjectRefHandle BSUntypedPointerHandle_hNull;

// src: RTTI and inventory item stack access.
class BGSInventoryItem
{
public:
    class Stack;

    class StackDataCompareFunctor
    {
    public:
        virtual bool operator()(const Stack& stack) = 0;
        virtual bool AreStacksEqual(const Stack& left, const Stack& right) const = 0;
    };

    class StackDataWriteFunctor
    {
    public:
        StackDataWriteFunctor() : shouldSplitStacks(true), transferEquippedToSplitStack(false) {}
        virtual void WriteData(TESBoundObject& object, Stack& stack) = 0;

        bool shouldSplitStacks;
        bool transferEquippedToSplitStack;
    };

    bool BGSInventoryItem_FindAndWriteStackData(StackDataCompareFunctor& compare, StackDataWriteFunctor& write,
                      bool defaultStack, const ObjectRefHandle& owner);

    TESBoundObject* object;
};

// src: RTTI and the enchantment and poison returned by the visitor.
class ProcessWeaponStrikeMagicFunctor : public BGSInventoryItem::StackDataCompareFunctor,
                                         public BGSInventoryItem::StackDataWriteFunctor
{
public:
    bool operator()(const BGSInventoryItem::Stack& stack) override;
    bool AreStacksEqual(const BGSInventoryItem::Stack& left, const BGSInventoryItem::Stack& right) const override;
    void WriteData(TESBoundObject& object, BGSInventoryItem::Stack& stack) override;

    EnchantmentItem* enchantment;
    AlchemyItem* poison;
};

// src: PC_PDB_2019 0x1401ae190
struct lambda_ae86b58aca6893a838deb68841fac7d2
{
    TESBoundObject** weapon;
    EnchantmentItem** enchantment;
    AlchemyItem** poison;

    BSContainer::ForEachResult operator()(BGSInventoryItem& arItem) const;
};

BSContainer::ForEachResult lambda_ae86b58aca6893a838deb68841fac7d2::operator()(BGSInventoryItem& arItem) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (arItem.object == *weapon)
    {
        ProcessWeaponStrikeMagicFunctor process;
        ObjectRefHandle owner = BSUntypedPointerHandle_hNull;
        process.enchantment = nullptr;
        process.poison = nullptr;
        arItem.BGSInventoryItem_FindAndWriteStackData(process, process, false, owner);
        *enchantment = process.enchantment;
        *poison = process.poison;
        result = BSContainer::kStop;
    }
    return result;
}
}   // namespace f4m_1401ae190

// @f4 0x1401ae240
// <lambda_85cc04d31f55b26987bd6904d2cc0b1c>::operator()   bgsinventorylist.cpp:761
namespace f4m_1401ae250 {
extern "C" uint64_t BGSInventoryItem_GetDisplayFullName(void* self, uint32_t value);

struct FUN_1401ae250_Struct {
    uint64_t* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
};

extern "C" bool lambda_85cc04d3_op_call(FUN_1401ae250_Struct* self, uint64_t* param)
{
    if (*param == self->unk10) {
        uint64_t result = BGSInventoryItem_GetDisplayFullName(param, self->unk08);
        *self->unk00 = result;
    }
    return *self->unk00 == 0;
}
}   // namespace f4m_1401ae250

// @f4 0x1401ae2a0
// <lambda_6bdac0a90d3700142734ff9f5add6740>::operator()   bgsinventorylist.cpp:777
namespace f4m_1401ae2b0 {
struct ConditionalPointerUpdate {
  void *const *expected;
  void *const *value;
  const uint32_t *flags;
};
extern void BGSInventoryItem_Poison(void **target, void *value, uint32_t flags);

// src: reasoned conditional update of a pointer and its associated state.
uint32_t UpdateMatchingPointer(const ConditionalPointerUpdate *capture,
                               void **target) {
  if (*target == *capture->expected) {
    BGSInventoryItem_Poison(target, *capture->value, *capture->flags);
    return 0;
  }
  return 1;
}
}   // namespace f4m_1401ae2b0

// @f4 0x1401ae300
// <lambda_6314cda78f44928430d272592bfe71a1>::operator()   bgsinventorylist.cpp:794
namespace f4m_1401ae310 {
extern "C" void BGSInventoryItem_Enchant(void* self, void* value);

extern "C" int lambda_6314cda7_op_call(void** self, void** other)
{
    void* value = *self;
    void* expected = *reinterpret_cast<void**>(value);
    if (*other == expected) {
        void* arg = *reinterpret_cast<void**>(self[1]);
        BGSInventoryItem_Enchant(other, arg);
        return 0;
    }
    return 1;
}
}   // namespace f4m_1401ae310

// @f4 0x1401ae370
// <lambda_e0581ae2013530c76f6f7af95dc2b606>::operator()   bgsinventorylist.cpp:827
namespace f4m_1401ae380 {
typedef bool (*ItemFilter)(void* item, void* data);
void BGSInventoryItem_FindAndWriteStackData(void** item, void* a, void* b, uint32_t flags, uint32_t* id);

struct ItemVisitor {
    uint32_t lambda_e0581ae2_op_call(void** item);

    ItemFilter* filter;
    void** data;
    void* a;
    void* b;
    uint32_t* id;
    bool* keepGoing;
};

// Applies BGSInventoryItem_FindAndWriteStackData to items passing the filter.
uint32_t ItemVisitor::lambda_e0581ae2_op_call(void** item) {
    uint32_t result = 1;
    if (!*filter || (*filter)(*item, *data)) {
        uint32_t current = *id;
        BGSInventoryItem_FindAndWriteStackData(item, a, b, 0, &current);
        if (!*keepGoing) {
            result = 0;
        }
    }
    return result;
}
}   // namespace f4m_1401ae380

// @f4 0x1401ae410
// <lambda_0b3ad501537218c766893bbc70449885>::operator()   bgsinventorylist.cpp:856
namespace f4m_1401ae420 {
// src: modding community (BSContainer::ForEachResult)
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

// A 32-bit handle passed by value with its own copy constructor (so it travels through a copied temporary).
struct VisitKey {
    VisitKey(const VisitKey& other) : value(other.value) {}
    uint32_t value;
};

struct VisitTarget;
struct VisitFilter;
struct VisitVisitor;

bool BGSInventoryItem_FindAndWriteStackData(VisitTarget* target, VisitFilter* filter, VisitVisitor* visitor, bool recurse, VisitKey key);

// Per-item functor; captures the filter and visitor pointers and references to the key and a keep-going flag.
struct VisitEachFunctor {
    BSContainer::ForEachResult operator()(VisitTarget* target) const;

    VisitFilter* filter;          // 00
    VisitVisitor* visitor;        // 08
    const VisitKey& key;          // 10
    const bool& keepGoing;        // 18
};

// src: reasoned name. Visits one item; stops the outer walk only when the visit succeeded and keepGoing is false.
BSContainer::ForEachResult VisitEachFunctor::operator()(VisitTarget* target) const
{
    if (BGSInventoryItem_FindAndWriteStackData(target, filter, visitor, false, key) && !keepGoing)
        return BSContainer::kStop;
    return BSContainer::kContinue;
}
}   // namespace f4m_1401ae420

// @f4 0x1401ae490
// <lambda_90944fee2fea59d5d0c16ea093aef856>::operator()   bgsinventorylist.cpp:911
namespace f4m_1401ae4a0 {
uint64_t BGSInventoryItem_FindAndWriteStackData(uint64_t, uint64_t, uint64_t, uint32_t, uint64_t);

extern uint32_t BSUntypedPointerHandle_hNull;

uint32_t lambda_90944fee_op_call(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value3 != value2)) {
        const uint32_t value4 = BSUntypedPointerHandle_hNull;
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        outputValue1 = value4;
        BGSInventoryItem_FindAndWriteStackData(arg2, value6, value5, 0, reinterpret_cast<uintptr_t>(&outputValue1));
        return 0;
    }
    return 1;
}
}   // namespace f4m_1401ae4a0

// @f4 0x1401ae500
// <lambda_e03788c3b25cee181fa4ceea59716ab5>::operator()   bgsinventorylist.cpp:946
namespace f4m_1401ae510 {
extern uint32_t BSUntypedPointerHandle_hNull;
uint64_t ExtraDataList_GetOriginalReference(uint64_t, uint64_t);
void BGSInventoryItem_StackDataWriteFunctor_WriteData(uint64_t, uint64_t, uint64_t);

uint64_t lambda_e03788c3_op_call(uint64_t *argument1,int64_t *argument2)



{

  int64_t value1;

  int64_t value2;

  int *destination3;

  uint8_t auStackX_8 [8];

  

  if ((*(int64_t *)*argument1 == 0) || (*argument2 == *(int64_t *)*argument1)) {

    value2 = *argument2;

    for (value1 = argument2[1]; value1 != 0; value1 = *(int64_t *)(value1 + 0x10)) {

      if ((*(char *)argument1[1] != '\0') ||

         (destination3 = (int *)ExtraDataList_GetOriginalReference((uint64_t)(*(uint64_t *)(value1 + 0x18)),(uint64_t)(auStackX_8)),

         *destination3 == BSUntypedPointerHandle_hNull)) {

        BGSInventoryItem_StackDataWriteFunctor_WriteData((uint64_t)(argument1[2]),(uint64_t)(value2),(uint64_t)(value1));

      }

    }

  }

  return 1;

}
}   // namespace f4m_1401ae510

// @f4 0x1401ae5b0
// <lambda_367b5fb1c236fb7397912256b55b297f>::operator()   bgsinventorylist.cpp:991
namespace f4m_1401ae5c0 {
// lambda_367b5fb1_op_call: visitor body. When the node's entry resolves to the queried target and the
// node has the queried flag bit set, records whether flag bit 3 is clear and stops the walk.
// Returns the walk's continue value.

struct FlagQuery
{
    void* unk00;
    void* target;
    unsigned int bit;
    bool result;
};

struct FlagNode
{
    unsigned char pad00[0x18];
    void* entry;
    unsigned int unk20;
    unsigned short flags;
};

void* ExtraDataList_GetInstanceData(void* a_entry);

struct FlagQueryVisitor
{
    int lambda_367b5fb1_op_call(FlagNode* a_node);

    FlagQuery* query;
    int* keepGoing;
};

int FlagQueryVisitor::lambda_367b5fb1_op_call(FlagNode* a_node)
{
    void* target = query->target;
    if (ExtraDataList_GetInstanceData(a_node->entry) == target) {
        unsigned int flags = a_node->flags;
        if (flags & (1 << query->bit)) {
            query->result = ((static_cast<unsigned char>(flags) >> 3) & 1) == 0;
            *keepGoing = 0;
        }
    }
    return *keepGoing;
}
}   // namespace f4m_1401ae5c0

// @f4 0x1401ae630
// <lambda_157542a813cc895e4f29f57914cbb4ef>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401ae640 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_157542a8_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401ae640

// @f4 0x1401ae6b0
// <lambda_b76d820a610fac25b29f8415eb82d5da>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401ae6c0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_b76d820a_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401ae6c0

// @f4 0x1401ae760
// <lambda_6355ca2c387188b6db0c57a7e9200b37>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401ae770 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6355ca2c_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1401ae770

// @f4 0x1401ae7b0
// <lambda_6355ca2c387188b6db0c57a7e9200b37>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1401ae7c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6355ca2c(ManagedObject* const& object)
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
}   // namespace f4m_1401ae7c0

// @f4 0x1401ae830
// <lambda_4ff8476180e89390fba4095707396283>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401ae840 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_4ff84761_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1401ae840

// @f4 0x1401ae850
// <lambda_4ff8476180e89390fba4095707396283>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1401ae860 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_4ff84761(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1401ae860

// @f4 0x1401ae890
// BSTArray<BSTTuple<unsigned int,unsigned int>,BSScrapArrayAllocator>::Add<unsigned int,unsigned int>   bstarray.inl:641
namespace f4m_1401ae8a0 {
struct Object;
struct Elem1_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Elem1_8
{
	unsigned int u0;
	unsigned int u4;
};



unsigned int BSTArray_Add_2(Object* apThis, unsigned int auiArg1, unsigned int auiArg2)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, v0, 8);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_8* v1 = (Elem1_8*)&((Elem1_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = (unsigned int)auiArg1;
	v1->u4 = (unsigned int)auiArg2;
	}
	}
	return r0;
}
}   // namespace f4m_1401ae8a0

// @f4 0x1401ae9a0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::Add<TESBoundObject *,BGSInventoryItem::Stack>   bstarray.inl:641
namespace f4m_1401ae9b0 {
struct InventoryForm;
struct ExtraDataList;
struct InventoryStack
{
    const void* vtable;
    uint32_t references;
    InventoryStack* next;
    ExtraDataList* extraData;
    uint32_t count;
    uint16_t flags;
};

struct InventoryItem
{
    InventoryForm* form;
    InventoryStack* stack;
};

struct InventoryStorage
{
    InventoryItem* entries;
    uint32_t capacity;
};

struct InventoryArray
{
    InventoryStorage storage;
    uint32_t size;
};

struct InventoryAllocation
{
    const void* vtable;
    InventoryStorage* storage;
};

extern const char DAT_142c4a948;
extern const char DAT_142c496c8;

uint32_t BSTArrayBase_AddUninitialized(uint32_t* size, InventoryAllocation* allocation,
                       uint32_t capacity, uint32_t stride);
InventoryStack* BGSInventoryItem_Stack_ctor(InventoryStack* destination, const InventoryStack* source);
void BGSInventoryItem_Stack_dtor(InventoryStack* stack);
InventoryItem* BGSInventoryItem_ctor(InventoryItem* item, InventoryForm* form, InventoryStack* stack);

uint32_t BSTArray_Add_3(InventoryArray* inventory, InventoryForm* form, InventoryStack* stack)
{
    InventoryAllocation allocation = {&DAT_142c4a948, &inventory->storage};
    uint32_t index = BSTArrayBase_AddUninitialized(&inventory->size, &allocation,
                                  inventory->storage.capacity, sizeof(InventoryItem));
    allocation.vtable = &DAT_142c496c8;
    if (index != uint32_t(-1))
    {
        InventoryStack copy;
        InventoryStack* copiedStack = BGSInventoryItem_Stack_ctor(&copy, stack);
        InventoryItem* item = inventory->storage.entries + index;
        if (item)
            BGSInventoryItem_ctor(item, form, copiedStack);
        BGSInventoryItem_Stack_dtor(copiedStack);
    }
    BGSInventoryItem_Stack_dtor(stack);
    return index;
}
}   // namespace f4m_1401ae9b0

// @f4 0x1401aeaf0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ConstructItems<TESBoundObject *,ExtraDataList *,unsigned int>   bstarray.inl:1380
namespace f4m_1401aeb00 {
void BGSInventoryItem_ctor_2(void* target, void* source, void* context, uint32_t flags);

struct Slot16_1401aeb00
{
    void* unk00;
    void* unk08;
};

struct SlotArrayOwner_1401aeb00
{
    Slot16_1401aeb00* slots;
};

void BSTArray_ConstructItems(SlotArrayOwner_1401aeb00* owner, uint32_t index, uint32_t count, void* source, void* context, uint32_t flags)
{
    Slot16_1401aeb00* slot = &owner->slots[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (slot != 0)
            BGSInventoryItem_ctor_2(slot, source, context, flags);
        ++slot;
    }
}
}   // namespace f4m_1401aeb00

// @f4 0x1401aeb70
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ConstructItems<TESBoundObject *,BGSInventoryItem::Stack>   bstarray.inl:1366
namespace f4m_1401aeb80 {
struct InventoryForm;
struct InventoryStack;

struct InventoryItem
{
    InventoryForm* form;
    InventoryStack* stack;
};

struct InventoryArray
{
    InventoryItem* entries;
};

InventoryItem* BGSInventoryItem_ctor(InventoryItem* item, InventoryForm* form, InventoryStack* stack);
void BGSInventoryItem_Stack_dtor(InventoryStack* stack);

void BSTArray_ConstructItems_2(InventoryArray* inventory, uint32_t first, uint32_t count,
                   InventoryForm* form, InventoryStack* stack)
{
    InventoryItem* item = inventory->entries + first;
    if (count)
    {
        size_t remaining = count;
        do
        {
            if (item)
                BGSInventoryItem_ctor(item, form, stack);
            ++item;
        } while (--remaining);
    }
    return BGSInventoryItem_Stack_dtor(stack);
}
}   // namespace f4m_1401aeb80

// @f4 0x1401aebe0
// Find<BSTEventSink<BGSInventoryListEvent::Event> *,ArrayEqualFunctor<BSTEventSink<BGSInventoryListEvent::Event> *,BSTEventSink<BGSInventoryListEvent::Event> *>,BSTArrayHeapAllocator,BSTEventSink<BGSInv   bstarrayalg.h:197
namespace f4m_1401aebf0 {
struct BSTEventSinkBGSInventoryListEvent_Event;  // BSTEventSink<BGSInventoryListEvent::Event>

// BSTArray<BSTEventSink<BGSInventoryListEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryListEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSInventoryListEvent::Event>*, BSTEventSink<BGSInventoryListEvent::Event>*>: tells whether two items are the same.
struct BSTEventSinkBGSInventoryListEvent_EventEqualFunctor {
    bool operator()(const BSTEventSinkBGSInventoryListEvent_Event* a, const BSTEventSinkBGSInventoryListEvent_Event* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_f(BSTEventSinkBGSInventoryListEvent_EventPtrArray& array, BSTEventSinkBGSInventoryListEvent_Event*& key, uint32_t start, BSTEventSinkBGSInventoryListEvent_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSInventoryListEvent_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1401aebf0

// @f4 0x1401aec30
// Find<BSTEventSink<BGSInventoryListEvent::Event> *,BSTArrayHeapAllocator,BSTEventSink<BGSInventoryListEvent::Event> *>   bstarrayalg.h:220
namespace f4m_1401aec40 {
struct BSTEventSinkBGSInventoryListEvent_Event;  // BSTEventSink<BGSInventoryListEvent::Event>

// BSTArray<BSTEventSink<BGSInventoryListEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryListEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_2(BSTEventSinkBGSInventoryListEvent_EventPtrArray& array, BSTEventSinkBGSInventoryListEvent_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSInventoryListEvent_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1401aec40

// @f4 0x1401aec80
// Find<BGSInventoryItem,<lambda_5334efd68637301ae64e2aad1959c4e3>,BSTArrayHeapAllocator,TESBoundObject const *>   bstarrayalg.h:197
namespace f4m_1401aec90 {
// Element of a keyed array: the lookup key is the first 64-bit field.
struct KeyedEntry {
    uint64_t key;
    uint64_t value;
};

// Layout of the array: the heap block (data pointer and capacity) followed by the element count.
struct KeyedArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Returns the index of the first entry at or after `start` whose key equals `*key`, or -1 when there is none.
int Find_3(KeyedArray* self, const uint64_t* key, uint32_t start) {
    int found = -1;
    for (uint32_t i = start; i < self->base.size && found == -1; ++i) {
        if (static_cast<KeyedEntry*>(self->heap.data)[i].key == *key) {
            found = i;
        }
    }
    return found;
}
}   // namespace f4m_1401aec90

// @f4 0x1401aecd0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_0a80f8bab31dff7d192ec5c6736b86fc> >   bstarray.h:700
namespace f4m_1401aece0 {
extern int32_t BSUntypedPointerHandle_hNull;  // default context value

struct ArrayItem
{
	bool BGSInventoryItem_FindAndWriteStackData(void* a_arg1, void* a_arg2, void* a_arg3, int32_t* a_context);

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
};

// Keeps going while items report false.
struct ItemTestFunctor
{
	uint32_t operator()(ArrayItem& a_item) const
	{
		int32_t context = BSUntypedPointerHandle_hNull;
		return !a_item.BGSInventoryItem_FindAndWriteStackData(arg1, arg2, 0, &context);
	}

	void* arg1;  // 00
	void* arg2;  // 08
};

// src: reasoned - BSTArray<ArrayItem>::ForEach with the test functor; 1 when every item passed.
struct ItemArray
{
	ArrayItem* begin() const { return size == 0 ? 0 : data; }
	ArrayItem* end() const { return size == 0 ? 0 : data + size; }

	uint32_t BSTArray_ForEach_2(const ItemTestFunctor& a_functor) const;

	ArrayItem* data;      // 00
	uint32_t   capacity;  // 08
	uint32_t   unk0C;     // 0C
	uint32_t   size;      // 10
};

uint32_t ItemArray::BSTArray_ForEach_2(const ItemTestFunctor& a_functor) const
{
	uint32_t result = 1;
	for (ArrayItem* it = begin(), *last = end(); it != last; ++it) {
		result = a_functor(*it);
		if (result != 1)
			break;
	}
	return result;
}
}   // namespace f4m_1401aece0

// @f4 0x1401aed80
// BGSInventoryList::ForEach<<lambda_0a80f8bab31dff7d192ec5c6736b86fc> >   bgsinventorylist.h:227
namespace f4m_1401aed90 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1401aed90 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock1401aed90* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock1401aed90* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1401aed90 {
    explicit ReadLockGuard1401aed90(ReadWriteLock1401aed90* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard1401aed90() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock1401aed90* lock;
};

struct Collection1401aed90 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1401aed90 lock;  // 78

    void BGSInventoryList_ForEach(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_2(void* items, void* argument) throw();

// Run BSTArray_ForEach_2 on the items under the read lock.
void Collection1401aed90::BGSInventoryList_ForEach(void* argument)
{
    ReadLockGuard1401aed90 guard(&lock);
    BSTArray_ForEach_2(items, argument);
}
}   // namespace f4m_1401aed90

// @f4 0x1401aedd0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_0b3ad501537218c766893bbc70449885> >   bstarray.h:700
namespace f4m_1401aede0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor);
};

class TESBoundObject;
class TESObjectREFR;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    struct Stack;
    class StackDataCompareFunctor;
    class StackDataWriteFunctor;

    bool FindAndWriteStackData(StackDataCompareFunctor& arCompare, StackDataWriteFunctor& arWrite, bool abCreateIfMissing,
                               BSPointerHandle<TESObjectREFR> aRef);

    TESBoundObject* pObject;
    Stack* pStackData;
};

// The lambda in BGSInventoryList.cpp that writes stack data to the matching stacks: what it captures, in order.
class lambda_0b3ad501537218c766893bbc70449885
{
public:
    BSContainer::ForEachResult operator()(BGSInventoryItem& arItem) const
    {
        if (arItem.FindAndWriteStackData(rCompare, rWrite, false, rRef) && !rbWriteAll)
            return BSContainer::Stop;
        return BSContainer::Continue;
    }

    BGSInventoryItem::StackDataCompareFunctor& rCompare;
    BGSInventoryItem::StackDataWriteFunctor& rWrite;
    const BSPointerHandle<TESObjectREFR>& rRef;
    const bool& rbWriteAll;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x1401aede0
template <class T>
template <class F>
BSContainer::ForEachResult BSTArray<T>::ForEach(const F& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<BGSInventoryItem>::ForEach<lambda_0b3ad501537218c766893bbc70449885>(
    const lambda_0b3ad501537218c766893bbc70449885& functor);
}   // namespace f4m_1401aede0

// @f4 0x1401aee80
// BGSInventoryList::ForEach<<lambda_0b3ad501537218c766893bbc70449885> >   bgsinventorylist.h:227
namespace f4m_1401aee90 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1401aee90 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock1401aee90* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock1401aee90* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1401aee90 {
    explicit ReadLockGuard1401aee90(ReadWriteLock1401aee90* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard1401aee90() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock1401aee90* lock;
};

struct Collection1401aee90 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1401aee90 lock;  // 78

    void BGSInventoryList_ForEach_2(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_3(void* items, void* argument) throw();

// Run BSTArray_ForEach_3 on the items under the read lock.
void Collection1401aee90::BGSInventoryList_ForEach_2(void* argument)
{
    ReadLockGuard1401aee90 guard(&lock);
    BSTArray_ForEach_3(items, argument);
}
}   // namespace f4m_1401aee90

// @f4 0x1401aeed0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_338a4e1f3c3474465eba396d2aff2efd> >   bstarray.h:700
namespace f4m_1401aeee0 {
// Hands each 16-byte element of an array to a visitor in order, until the visitor answers other than 1; returns
// that answer, or 1 when every element was visited.


struct Element
{
    unsigned char unknown000[0x10];
};

class ElementVisitor
{
public:
    uint32_t lambda_338a4e1f_op_call(const Element& element);  // visits one element
};

// A BSTArray of elements; a private stand-in until include/ has the BSTArray template.
class ElementArray
{
public:
    bool empty() const { return items.size == 0; }
    Element* begin() const { return empty() ? 0 : static_cast<Element*>(allocator.data); }
    Element* end() const { return empty() ? 0 : static_cast<Element*>(allocator.data) + items.size; }

    uint32_t BSTArray_ForEach_4(ElementVisitor* visitor) const;

    BSTArrayHeapAllocator allocator;
    BSTArrayBase items;
};

uint32_t ElementArray::BSTArray_ForEach_4(ElementVisitor* visitor) const
{
    uint32_t result = 1;
    for (const Element& element : *this)
    {
        result = visitor->lambda_338a4e1f_op_call(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1401aeee0

// @f4 0x1401aef40
// BGSInventoryList::ForEach<<lambda_338a4e1f3c3474465eba396d2aff2efd> >   bgsinventorylist.h:227
namespace f4m_1401aef50 {
// Engine reader/writer lock.
struct ReadWriteLock
{
    uint32_t owningThread;
    volatile long lockCount;
};

void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock) throw();

// Holds a read lock for the scope.
struct ReadLockGuard
{
    explicit ReadLockGuard(ReadWriteLock* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }

    ReadWriteLock* lock;
};

struct EntryVisitor;

void BSTArray_ForEach_4(void* entries, EntryVisitor* visitor) throw();

// Table of entries at 0x58 guarded by the lock at 0x78.
struct LockedTable
{
    uint8_t header[0x58];
    uint8_t entries[0x20];  // 0x58
    ReadWriteLock lock;     // 0x78

    void BGSInventoryList_ForEach_3(EntryVisitor* visitor);
};

// Visits the entries under the read lock.
void LockedTable::BGSInventoryList_ForEach_3(EntryVisitor* visitor)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_4(entries, visitor);
}
}   // namespace f4m_1401aef50

// @f4 0x1401aef90
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_3c52449ba16d3d451e6e8aaacbad7121> >   bstarray.h:700
namespace f4m_1401aefa0 {
struct Element
{
    uint8_t unknown000[0x10];
};

struct Callback
{
    void* function;
};

struct Visitor
{
    Callback* callback;
};

void BGSInventoryItem_InitLoadGame(Element* element, void* function);

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_5(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_5(Visitor* visitor)
{
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        BGSInventoryItem_InitLoadGame(element, visitor->callback->function);
    }
    return 1;
}
}   // namespace f4m_1401aefa0

// @f4 0x1401aeff0
// BGSInventoryList::ForEach<<lambda_3c52449ba16d3d451e6e8aaacbad7121> >   bgsinventorylist.h:227
namespace f4m_1401af000 {
class BGSLoadFormBuffer;
class TESBoundObject;
class InventoryStack;

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

private:
    volatile uint32_t writerThread;
    volatile uint32_t lockState;
};

struct InventoryReadLock {
    BSReadWriteLock* lock;

    void Enter(BSReadWriteLock& source)
    {
        lock = &source;
        lock->LockForRead();
    }

    void Leave()
    {
        if (lock)
            lock->UnlockRead();
    }
};

class BGSInventoryItem {
public:
    TESBoundObject* object;
    InventoryStack* stack;
};

void BGSInventoryItem_InitLoadGame(void*, void*);

struct InventoryArray : BSTArrayHeapAllocator, BSTArrayBase {
    struct Iterator {
        BGSInventoryItem* item;
        explicit Iterator(BGSInventoryItem* source) : item(source) {}
        BGSInventoryItem& operator*() const { return *item; }
        bool operator!=(Iterator right) const { return item != right.item; }
        void operator++() { ++item; }
    };

    Iterator begin() { return Iterator(size == 0 ? 0 : static_cast<BGSInventoryItem*>(data)); }
    Iterator end() { return Iterator(size == 0 ? 0 : static_cast<BGSInventoryItem*>(data) + size); }
};

struct InventoryLoadVisitor {
    BGSLoadFormBuffer*& buffer;
    void operator()(BGSInventoryItem& item) const { BGSInventoryItem_InitLoadGame(&item, buffer); }
};

struct InventoryEventSource {
    struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase {};
    BSSpinLock eventLock;
    SinkArray sinks;
    SinkArray pendingRegistrations;
    SinkArray pendingRemovals;
    bool notifying;
};

class BGSInventoryList : public InventoryEventSource {
    InventoryArray items;
    float cachedWeight;
    uint32_t ownerHandle;
    BSReadWriteLock readWriteLock;

public:
    void BGSInventoryList_ForEach_4(const InventoryLoadVisitor& visitor);
};

void BGSInventoryList::BGSInventoryList_ForEach_4(const InventoryLoadVisitor& visitor)
{
    InventoryReadLock guard;
    guard.Enter(readWriteLock);
    for (BGSInventoryItem& item : items)
        visitor(item);
    guard.Leave();
}
}   // namespace f4m_1401af000

// @f4 0x1401af080
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_6314cda78f44928430d272592bfe71a1> >   bstarray.h:700
namespace f4m_1401af090 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor);
};

class TESBoundObject;
class EnchantmentItem;

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    struct Stack;

    void Enchant(EnchantmentItem* apEnchantment);

    TESBoundObject* pObject;
    Stack* pStackData;
};

// The lambda in BGSInventoryList.cpp that enchants the item of an object: what it captures, in order.
class lambda_6314cda78f44928430d272592bfe71a1
{
public:
    BSContainer::ForEachResult operator()(BGSInventoryItem& arItem) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (arItem.pObject == rpObject)
        {
            arItem.Enchant(rpEnchantment);
            eResult = BSContainer::Stop;
        }
        return eResult;
    }

    TESBoundObject* const& rpObject;
    EnchantmentItem* const& rpEnchantment;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x1401af090
template <class T>
template <class F>
BSContainer::ForEachResult BSTArray<T>::ForEach(const F& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<BGSInventoryItem>::ForEach<lambda_6314cda78f44928430d272592bfe71a1>(
    const lambda_6314cda78f44928430d272592bfe71a1& functor);
}   // namespace f4m_1401af090

// @f4 0x1401af120
// BGSInventoryList::ForEach<<lambda_6314cda78f44928430d272592bfe71a1> >   bgsinventorylist.h:227
namespace f4m_1401af130 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1401af130 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock1401af130* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock1401af130* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1401af130 {
    explicit ReadLockGuard1401af130(ReadWriteLock1401af130* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard1401af130() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock1401af130* lock;
};

struct Collection1401af130 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1401af130 lock;  // 78

    void BGSInventoryList_ForEach_5(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_6(void* items, void* argument) throw();

// Run BSTArray_ForEach_6 on the items under the read lock.
void Collection1401af130::BGSInventoryList_ForEach_5(void* argument)
{
    ReadLockGuard1401af130 guard(&lock);
    BSTArray_ForEach_6(items, argument);
}
}   // namespace f4m_1401af130

// @f4 0x1401af170
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_6706c0046e2f7160a7798cee567b09b0> >   bstarray.h:700
namespace f4m_1401af180 {
struct ArrayEntry
{
    void* key;
    void* value;
};

struct EntryVisitor
{
    int lambda_6706c004_op_call(ArrayEntry& entry);
};

struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
    ArrayEntry* begin()
    {
        ArrayEntry* first = 0;
        if (size)
            first = static_cast<ArrayEntry*>(data);
        return first;
    }

    ArrayEntry* end()
    {
        ArrayEntry* last = 0;
        if (size)
            last = static_cast<ArrayEntry*>(data) + size;
        return last;
    }

    int BSTArray_ForEach_7(EntryVisitor& visitor);
};

// Visits every entry until the visitor returns something other than 1 (continue).
int EntryArray::BSTArray_ForEach_7(EntryVisitor& visitor)
{
    int result = 1;
    for (ArrayEntry& entry : *this)
    {
        result = visitor.lambda_6706c004_op_call(entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1401af180

// @f4 0x1401af1e0
// BGSInventoryList::ForEach<<lambda_6706c0046e2f7160a7798cee567b09b0> >   bgsinventorylist.h:227
namespace f4m_1401af1f0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1401af1f0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock1401af1f0* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock1401af1f0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1401af1f0 {
    explicit ReadLockGuard1401af1f0(ReadWriteLock1401af1f0* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard1401af1f0() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock1401af1f0* lock;
};

struct Collection1401af1f0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1401af1f0 lock;  // 78

    void BGSInventoryList_ForEach_6(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_7(void* items, void* argument) throw();

// Run BSTArray_ForEach_7 on the items under the read lock.
void Collection1401af1f0::BGSInventoryList_ForEach_6(void* argument)
{
    ReadLockGuard1401af1f0 guard(&lock);
    BSTArray_ForEach_7(items, argument);
}
}   // namespace f4m_1401af1f0

// @f4 0x1401af230
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_6bdac0a90d3700142734ff9f5add6740> >   bstarray.h:700
namespace f4m_1401af240 {
struct Entry_1401af240
{
    void* key;
    void* value;
};

void BGSInventoryItem_Poison(Entry_1401af240* entry, void* value, uint32_t flags);

struct Visitor_1401af240
{
    void** key;                 // 0x00
    void** value;               // 0x08
    uint32_t* flags;            // 0x10

    int Visit(Entry_1401af240* entry)
    {
        int r = 1;
        if (entry->key == *key)
        {
            BGSInventoryItem_Poison(entry, *value, *flags);
            r = 0;
        }
        return r;
    }
};

struct Array_1401af240
{
    int BSTArray_ForEach_8(Visitor_1401af240* visitor);

    Entry_1401af240* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    uint32_t size;              // 0x10

    Entry_1401af240* begin() { return size == 0 ? 0 : data; }
    Entry_1401af240* end() { return size == 0 ? 0 : data + size; }
};

int Array_1401af240::BSTArray_ForEach_8(Visitor_1401af240* visitor)
{
    Entry_1401af240* it = begin();
    Entry_1401af240* last = end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = visitor->Visit(it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1401af240

// @f4 0x1401af2d0
// BGSInventoryList::ForEach<<lambda_6bdac0a90d3700142734ff9f5add6740> >   bgsinventorylist.h:227
namespace f4m_1401af2e0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1401af2e0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock1401af2e0* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock1401af2e0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1401af2e0 {
    explicit ReadLockGuard1401af2e0(ReadWriteLock1401af2e0* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard1401af2e0() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock1401af2e0* lock;
};

struct Collection1401af2e0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1401af2e0 lock;  // 78

    void BGSInventoryList_ForEach_7(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_8(void* items, void* argument) throw();

// Run BSTArray_ForEach_8 on the items under the read lock.
void Collection1401af2e0::BGSInventoryList_ForEach_7(void* argument)
{
    ReadLockGuard1401af2e0 guard(&lock);
    BSTArray_ForEach_8(items, argument);
}
}   // namespace f4m_1401af2e0

// @f4 0x1401af320
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_7e8b8629708157ec5e17dc220990c67f> >   bstarray.h:700
namespace f4m_1401af330 {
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

uint32_t lambda_7e8b8629_op_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_9(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = lambda_7e8b8629_op_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1401af330

// @f4 0x1401af390
// BGSInventoryList::ForEach<<lambda_7e8b8629708157ec5e17dc220990c67f> >   bgsinventorylist.h:227
namespace f4m_1401af3a0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1401af3a0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock1401af3a0* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock1401af3a0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1401af3a0 {
    explicit ReadLockGuard1401af3a0(ReadWriteLock1401af3a0* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard1401af3a0() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock1401af3a0* lock;
};

struct Collection1401af3a0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1401af3a0 lock;  // 78

    void BGSInventoryList_ForEach_8(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_9(void* items, void* argument) throw();

// Run BSTArray_ForEach_9 on the items under the read lock.
void Collection1401af3a0::BGSInventoryList_ForEach_8(void* argument)
{
    ReadLockGuard1401af3a0 guard(&lock);
    BSTArray_ForEach_9(items, argument);
}
}   // namespace f4m_1401af3a0

// @f4 0x1401af3e0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_85cc04d31f55b26987bd6904d2cc0b1c> >   bstarray.h:712
namespace f4m_1401af3f0 {
namespace BSContainer {
// src: PDB 1.10.155 (BSVisit::BSVisitControl)
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};
}

// One entry of an inventory list: the stored object and the data that follows it.
// src: PDB 1.10.155
struct BGSInventoryItem {
    void* pObject;    // +0x00
    char pad08[8];    // +0x08
};

// What the name lookup lambda captures: where the found name is written, the
// stack id to look the item up under, and the object the item has to hold.
// src: PDB 1.10.155
struct InventoryNameFunctor {
    const char** ppName;      // +0x00
    unsigned int auiStackID;  // +0x08
    char pad0c[4];            // +0x0C
    void* pObject;            // +0x10
};

// BSTArray<T, Allocator>: the allocator's block members come first, the
// element-count base second.  src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() const
    {
        if (size == 0)
            return nullptr;
        return (T*)data;
    }

    T* end() const
    {
        if (size == 0)
            return nullptr;
        return (T*)data + size;
    }
};

// BGSInventoryItem::GetDisplayFullName  // src: PC_PDB_2019
extern const char* BGSInventoryItem_GetDisplayFullName(const BGSInventoryItem* pItem, unsigned int auiStackID);

// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_85cc04d31f55b26987bd6904d2cc0b1c> >
// Walks the array until the lambda writes a name, and reports kStop once it has one.
// src: PC_PDB_2019 0x1401af3f0
BSContainer::ForEachResult BSTArray_ForEach_10(const BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>* pArray,
                                         const InventoryNameFunctor* functor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (BGSInventoryItem* pItem = pArray->begin(), *pItemEnd = pArray->end(); pItem != pItemEnd; ++pItem) {
        if (pItem->pObject == functor->pObject) {
            *functor->ppName = BGSInventoryItem_GetDisplayFullName(pItem, functor->auiStackID);
        }
        eResult = (*functor->ppName == nullptr) ? BSContainer::kContinue : BSContainer::kStop;
        if (eResult != BSContainer::kContinue) {
            break;
        }
    }
    return eResult;
}
}   // namespace f4m_1401af3f0

// @f4 0x1401af480
// BGSInventoryList::ForEach<<lambda_85cc04d31f55b26987bd6904d2cc0b1c> >   bgsinventorylist.h:151
namespace f4m_1401af490 {
struct InventoryItem;
struct InventoryStack;
struct InventoryEventSink;
struct Form;

struct InventoryLock
{
    uint32_t ownerThread;
    uint32_t depth;
};

struct SinkArray
{
    InventoryEventSink** entries;
    uint32_t capacity;
    uint32_t size;
    void* allocator;
};

struct InventoryEventSource
{
    InventoryLock lock;
    SinkArray sinks;
    SinkArray pendingAdditions;
    SinkArray pendingRemovals;
    bool notifying;
};

struct InventoryItems
{
    InventoryItem* entries;
    uint64_t capacity;
    uint32_t size;
    void* allocator;
};

struct InventoryList
{
    InventoryEventSource events;
    InventoryItems items;
    InventoryLock lock;
};

struct FindStack
{
    InventoryStack** result;
    uint32_t stackId;
    const Form* form;
};

void BSReadWriteLock_LockForRead(InventoryLock* lock);
void BSReadWriteLock_UnlockRead(InventoryLock* lock);
uint32_t BSTArray_ForEach_10(InventoryItems* items, const FindStack* find);

struct InventoryReadScope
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

void BGSInventoryList_ForEach_9(InventoryList* inventory, const FindStack* find)
{
    InventoryReadScope scope;
    scope.Enter(&inventory->lock);
    BSTArray_ForEach_10(&inventory->items, find);
    scope.Leave();
}
}   // namespace f4m_1401af490

// @f4 0x1401af4d0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_90944fee2fea59d5d0c16ea093aef856> >   bstarray.h:700
namespace f4m_1401af4e0 {
extern int BSUntypedPointerHandle_hNull;

struct Entry_1401af4e0
{
    uint64_t key;
    uint64_t value;
};

struct Context_1401af4e0
{
    uint64_t* key;         // 0x00
    void* first;            // 0x08
    void* second;           // 0x10
};

void BGSInventoryItem_FindAndWriteStackData(Entry_1401af4e0* entry, void* first, void* second, uint32_t flags, const int* extra);

struct EntryList_1401af4e0
{
    Entry_1401af4e0* data;          // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0c;
    uint32_t size;                  // 0x10

    Entry_1401af4e0* begin() { return size == 0 ? 0 : data; }
    Entry_1401af4e0* end() { return size == 0 ? 0 : data + size; }

    int BSTArray_ForEach(Context_1401af4e0* ctx);
};

int EntryList_1401af4e0::BSTArray_ForEach(Context_1401af4e0* ctx)
{
    Entry_1401af4e0* it = begin();
    Entry_1401af4e0* last = end();
    int result = 1;
    for (; it != last; ++it)
    {
        int r = 1;
        if (it->key == *ctx->key)
        {
            const int extra = BSUntypedPointerHandle_hNull;
            BGSInventoryItem_FindAndWriteStackData(it, ctx->first, ctx->second, 0, &extra);
            r = 0;
        }
        result = r;
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1401af4e0

// @f4 0x1401af580
// BGSInventoryList::ForEach<<lambda_90944fee2fea59d5d0c16ea093aef856> >   bgsinventorylist.h:227
namespace f4m_1401af590 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1401af590 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock1401af590* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock1401af590* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1401af590 {
    explicit ReadLockGuard1401af590(ReadWriteLock1401af590* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard1401af590() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock1401af590* lock;
};

struct Collection1401af590 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1401af590 lock;  // 78

    void BGSInventoryList_ForEach_10(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach(void* items, void* argument) throw();

// Run BSTArray_ForEach on the items under the read lock.
void Collection1401af590::BGSInventoryList_ForEach_10(void* argument)
{
    ReadLockGuard1401af590 guard(&lock);
    BSTArray_ForEach(items, argument);
}
}   // namespace f4m_1401af590

// @f4 0x1401af5d0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_ae86b58aca6893a838deb68841fac7d2> >   bstarray.h:700
namespace f4m_1401af5e0 {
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

uint32_t lambda_ae86b58a_op_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_11(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = lambda_ae86b58a_op_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1401af5e0

// @f4 0x1401af640
// BGSInventoryList::ForEach<<lambda_ae86b58aca6893a838deb68841fac7d2> >   bgsinventorylist.h:227
namespace f4m_1401af650 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1401af650 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock1401af650* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock1401af650* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1401af650 {
    explicit ReadLockGuard1401af650(ReadWriteLock1401af650* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard1401af650() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock1401af650* lock;
};

struct Collection1401af650 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1401af650 lock;  // 78

    void BGSInventoryList_ForEach_11(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_11(void* items, void* argument) throw();

// Run BSTArray_ForEach_11 on the items under the read lock.
void Collection1401af650::BGSInventoryList_ForEach_11(void* argument)
{
    ReadLockGuard1401af650 guard(&lock);
    BSTArray_ForEach_11(items, argument);
}
}   // namespace f4m_1401af650

// @f4 0x1401af690
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_c1fb6ff50931ac37409055679d5c1617> >   bstarray.h:700
namespace f4m_1401af6a0 {
struct TESBoundObject;
struct InventoryStack;

struct InventoryItem
{
    TESBoundObject* object;
    InventoryStack* stack;
};

struct InventoryItems
{
    InventoryItem* items;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    InventoryItem* Begin() const
    {
        return count == 0 ? nullptr : items;
    }

    InventoryItem* End() const
    {
        return count == 0 ? nullptr : items + count;
    }
};

struct EquippedFlagUpdate
{
    TESBoundObject* const* object;
    const bool* enabled;
};

enum VisitResult { Stop, Continue };

void BGSInventoryItem_SetEquipStateLocked(InventoryItem* item, bool enabled);

inline VisitResult UpdateItem(InventoryItem* item, const EquippedFlagUpdate& update)
{
    VisitResult result = Continue;
    if (item->object == *update.object)
    {
        BGSInventoryItem_SetEquipStateLocked(item, *update.enabled);
        result = Stop;
    }
    return result;
}

VisitResult BSTArray_ForEach_12(const InventoryItems* inventory, const EquippedFlagUpdate& update)
{
    VisitResult result = Continue;
    InventoryItem* item = inventory->Begin();
    InventoryItem* end = inventory->End();
    for (; item != end; ++item)
    {
        result = UpdateItem(item, update);
        if (result != Continue)
        {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1401af6a0

// @f4 0x1401af730
// BGSInventoryList::ForEach<<lambda_c1fb6ff50931ac37409055679d5c1617> >   bgsinventorylist.h:227
namespace f4m_1401af740 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1401af740 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock1401af740* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock1401af740* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1401af740 {
    explicit ReadLockGuard1401af740(ReadWriteLock1401af740* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard1401af740() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock1401af740* lock;
};

struct Collection1401af740 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1401af740 lock;  // 78

    void BGSInventoryList_ForEach_12(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_12(void* items, void* argument) throw();

// Run BSTArray_ForEach_12 on the items under the read lock.
void Collection1401af740::BGSInventoryList_ForEach_12(void* argument)
{
    ReadLockGuard1401af740 guard(&lock);
    BSTArray_ForEach_12(items, argument);
}
}   // namespace f4m_1401af740

// @f4 0x1401af780
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_e03788c3b25cee181fa4ceea59716ab5> >   bstarray.h:700
namespace f4m_1401af790 {
// addr: 0x1401af790
// src: public symbol name, PC_PDB_2019 0x1401af790
// BSTArray<BGSInventoryItem>::ForEach with the lambda that writes stack data:
// for every item whose object matches (or any item when no object is given),
// walks its stacks and writes the ones that pass the original reference test.

namespace BSContainer
{
    enum ForEachResult_1401af790 : int
    {
        kStop_1401af790 = 0,
        kContinue_1401af790 = 1
    };
}

class TESBoundObject_1401af790;

class PointerHandle_1401af790
{
public:
    PointerHandle_1401af790() : m_handle(0) {}
    PointerHandle_1401af790(const PointerHandle_1401af790& arOther) : m_handle(arOther.m_handle) {}

    unsigned int m_handle;
};

class ExtraDataList_1401af790
{
public:
    PointerHandle_1401af790 ExtraDataList_GetOriginalReference() const;
};

class InventoryStack_1401af790
{
public:
    unsigned int m_uiUnk00;
    unsigned int m_uiUnk04;
    unsigned int m_uiUnk08;
    unsigned int m_uiUnk0C;
    InventoryStack_1401af790* m_pNext;
    ExtraDataList_1401af790* m_pExtraList;
    unsigned int m_uiUnk20;
    unsigned int m_uiUnk24;
};

class StackDataWriteFunctor_1401af790
{
public:
    void BGSInventoryItem_StackDataWriteFunctor_WriteData(TESBoundObject_1401af790& arObject, InventoryStack_1401af790& arStack);
};

struct InventoryItem_1401af790
{
    TESBoundObject_1401af790* m_pObject;
    InventoryStack_1401af790* m_pStack;
};

extern unsigned int BSUntypedPointerHandle_hNull;

struct WriteStacksLambda_1401af790
{
    TESBoundObject_1401af790** m_ppObject;
    bool* m_pbAll;
    StackDataWriteFunctor_1401af790* m_pWriter;

    BSContainer::ForEachResult_1401af790 operator()(InventoryItem_1401af790& arItem) const
    {
        if (*m_ppObject && arItem.m_pObject != *m_ppObject)
            return BSContainer::kContinue_1401af790;

        TESBoundObject_1401af790* pObject = arItem.m_pObject;
        InventoryStack_1401af790* pStack = arItem.m_pStack;
        while (pStack)
        {
            if (*m_pbAll || pStack->m_pExtraList->ExtraDataList_GetOriginalReference().m_handle == BSUntypedPointerHandle_hNull)
                m_pWriter->BGSInventoryItem_StackDataWriteFunctor_WriteData(*pObject, *pStack);
            pStack = pStack->m_pNext;
        }
        return BSContainer::kContinue_1401af790;
    }
};

struct ItemIterator_1401af790
{
    InventoryItem_1401af790* m_pCurrent;

    ItemIterator_1401af790(InventoryItem_1401af790* apCurrent) : m_pCurrent(apCurrent) {}
    bool operator!=(const ItemIterator_1401af790& arOther) const { return m_pCurrent != arOther.m_pCurrent; }
    ItemIterator_1401af790& operator++() { ++m_pCurrent; return *this; }
    InventoryItem_1401af790& operator*() const { return *m_pCurrent; }
};

struct InventoryItemArray_1401af790
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemIterator_1401af790 begin() const
    {
        InventoryItem_1401af790* pResult = 0;
        if (base.size)
            pResult = (InventoryItem_1401af790*)allocator.data;
        return ItemIterator_1401af790(pResult);
    }

    ItemIterator_1401af790 end() const
    {
        InventoryItem_1401af790* pResult = 0;
        if (base.size)
            pResult = (InventoryItem_1401af790*)allocator.data + base.size;
        return ItemIterator_1401af790(pResult);
    }

    BSContainer::ForEachResult_1401af790 BSTArray_ForEach_13(const WriteStacksLambda_1401af790& arFunctor) const;
};

BSContainer::ForEachResult_1401af790 InventoryItemArray_1401af790::BSTArray_ForEach_13(const WriteStacksLambda_1401af790& arFunctor) const
{
    ItemIterator_1401af790 kIter = begin();
    ItemIterator_1401af790 kEnd = end();
    for (; kIter != kEnd; ++kIter)
    {
        if (arFunctor(*kIter) == BSContainer::kStop_1401af790)
            return BSContainer::kStop_1401af790;
    }
    return BSContainer::kContinue_1401af790;
}
}   // namespace f4m_1401af790

// @f4 0x1401af830
// BGSInventoryList::ForEach<<lambda_e03788c3b25cee181fa4ceea59716ab5> >   bgsinventorylist.h:227
namespace f4m_1401af840 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1401af840 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock1401af840* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock1401af840* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1401af840 {
    explicit ReadLockGuard1401af840(ReadWriteLock1401af840* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard1401af840() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock1401af840* lock;
};

struct Collection1401af840 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1401af840 lock;  // 78

    void BGSInventoryList_ForEach_13(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_13(void* items, void* argument) throw();

// Run BSTArray_ForEach_13 on the items under the read lock.
void Collection1401af840::BGSInventoryList_ForEach_13(void* argument)
{
    ReadLockGuard1401af840 guard(&lock);
    BSTArray_ForEach_13(items, argument);
}
}   // namespace f4m_1401af840

// @f4 0x1401af880
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_e0581ae2013530c76f6f7af95dc2b606> >   bstarray.h:700
namespace f4m_1401af890 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;
class TESObjectREFR;

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor);
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : kHandle(arHandle.kHandle) {}

    Handle kHandle;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    class StackDataCompareFunctor;
    class StackDataWriteFunctor;

    bool FindAndWriteStackData(StackDataCompareFunctor& arCompare, StackDataWriteFunctor& arWrite, bool abCreateIfMissing, BSPointerHandle<TESObjectREFR> ahContainer);

    TESBoundObject* pObject;
    void* pStackData;
};

// The lambda in BGSInventoryList.cpp that writes the stack data of the items the filter accepts.
class lambda_e0581ae2013530c76f6f7af95dc2b606
{
public:
    BSContainer::ForEachResult operator()(BGSInventoryItem& arItem) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (!rpFilter || rpFilter(arItem.pObject, rpFilterData))
        {
            arItem.FindAndWriteStackData(rCompare, rWrite, false, rhContainer);
            if (!rbAllItems)
                eResult = BSContainer::Stop;
        }
        return eResult;
    }

    bool (* const& rpFilter)(TESBoundObject* apObject, void* apData);
    void* const& rpFilterData;
    BGSInventoryItem::StackDataCompareFunctor& rCompare;
    BGSInventoryItem::StackDataWriteFunctor& rWrite;
    const BSPointerHandle<TESObjectREFR>& rhContainer;
    const bool& rbAllItems;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x1401af890
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(const F& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<BGSInventoryItem>::ForEach<lambda_e0581ae2013530c76f6f7af95dc2b606>(const lambda_e0581ae2013530c76f6f7af95dc2b606& functor);
}   // namespace f4m_1401af890

// @f4 0x1401af960
// BGSInventoryList::ForEach<<lambda_e0581ae2013530c76f6f7af95dc2b606> >   bgsinventorylist.h:227
namespace f4m_1401af970 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1401af970 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock1401af970* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock1401af970* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1401af970 {
    explicit ReadLockGuard1401af970(ReadWriteLock1401af970* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard1401af970() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock1401af970* lock;
};

struct Collection1401af970 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1401af970 lock;  // 78

    void BGSInventoryList_ForEach_14(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_14(void* items, void* argument) throw();

// Run BSTArray_ForEach_14 on the items under the read lock.
void Collection1401af970::BGSInventoryList_ForEach_14(void* argument)
{
    ReadLockGuard1401af970 guard(&lock);
    BSTArray_ForEach_14(items, argument);
}
}   // namespace f4m_1401af970

// @f4 0x1401af9b0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_e7988c4d6881d37437d1fa9819bd0068> >   bstarray.h:700
namespace f4m_1401af9c0 {
struct Element
{
    uint8_t unknown000[0x10];
};

struct Callback
{
    void* function;
};

struct Visitor
{
    Callback* callback;
};

void BGSInventoryItem_FinishLoadGame(Element* element, void* function);

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_15(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_15(Visitor* visitor)
{
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        BGSInventoryItem_FinishLoadGame(element, visitor->callback->function);
    }
    return 1;
}
}   // namespace f4m_1401af9c0

// @f4 0x1401afa10
// BGSInventoryList::ForEach<<lambda_e7988c4d6881d37437d1fa9819bd0068> >   bgsinventorylist.h:227
namespace f4m_1401afa20 {
class BGSLoadFormBuffer;
class TESBoundObject;
class InventoryStack;

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

private:
    volatile uint32_t writerThread;
    volatile uint32_t lockState;
};

struct InventoryReadLock {
    BSReadWriteLock* lock;

    void Enter(BSReadWriteLock& source)
    {
        lock = &source;
        lock->LockForRead();
    }

    void Leave()
    {
        if (lock)
            lock->UnlockRead();
    }
};

class BGSInventoryItem {
public:
    TESBoundObject* object;
    InventoryStack* stack;

    void FinishLoadGame(BGSLoadFormBuffer* buffer);
};

struct InventoryArray : BSTArrayHeapAllocator, BSTArrayBase {
    struct Iterator {
        BGSInventoryItem* item;
        explicit Iterator(BGSInventoryItem* source) : item(source) {}
        BGSInventoryItem& operator*() const { return *item; }
        bool operator!=(Iterator right) const { return item != right.item; }
        void operator++() { ++item; }
    };

    Iterator begin() { return Iterator(size == 0 ? 0 : static_cast<BGSInventoryItem*>(data)); }
    Iterator end() { return Iterator(size == 0 ? 0 : static_cast<BGSInventoryItem*>(data) + size); }
};

struct InventoryLoadVisitor {
    BGSLoadFormBuffer*& buffer;
    void operator()(BGSInventoryItem& item) const { item.FinishLoadGame(buffer); }
};

struct InventoryEventSource {
    struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase {};
    BSSpinLock eventLock;
    SinkArray sinks;
    SinkArray pendingRegistrations;
    SinkArray pendingRemovals;
    bool notifying;
};

class BGSInventoryList : public InventoryEventSource {
    InventoryArray items;
    float cachedWeight;
    uint32_t ownerHandle;
    BSReadWriteLock readWriteLock;

public:
    void BGSInventoryList_ForEach_15(const InventoryLoadVisitor& visitor);
};

void BGSInventoryList::BGSInventoryList_ForEach_15(const InventoryLoadVisitor& visitor)
{
    InventoryReadLock guard;
    guard.Enter(readWriteLock);
    for (BGSInventoryItem& item : items)
        visitor(item);
    guard.Leave();
}
}   // namespace f4m_1401afa20

// @f4 0x1401afaa0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<BGSInventoryList::InventoryWeightFunctor>   bstarray.h:688
namespace f4m_1401afab0 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// class key unknown (no RTTI)
class BGSInventoryItem {
public:
    uint8_t bytes[0x10];
};

namespace BGSInventoryList {
// src: RTTI (class key)
class InventoryWeightFunctor {
public:
    virtual BSContainer::ForEachResult operator()(BGSInventoryItem& item) = 0;
};
}

template <class T, class Allocator>
class BSTArray;

// BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>
template <>
class BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& functor);
};

// Calls functor on each item until it asks to stop; returns its last answer.  src: modding community (Buffout 4 PDB)
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<BGSInventoryList::InventoryWeightFunctor>(BGSInventoryList::InventoryWeightFunctor& functor)
{
    BGSInventoryItem* last = 0;
    BGSInventoryItem* it = 0;
    if (size) {
        it = static_cast<BGSInventoryItem*>(data);
        last = it + size;
    }
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1401afab0

// @f4 0x1401afb10
// BGSInventoryList::ForEach<BGSInventoryList::InventoryWeightFunctor>   bgsinventorylist.h:147
namespace f4m_1401afb20 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1401afb20 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock1401afb20* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock1401afb20* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1401afb20 {
    explicit ReadLockGuard1401afb20(ReadWriteLock1401afb20* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard1401afb20() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock1401afb20* lock;
};

struct Collection1401afb20 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1401afb20 lock;  // 78

    void BGSInventoryList_ForEach_16(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_16(void* items, void* argument) throw();

// Run BSTArray_ForEach_16 on the items under the read lock.
void Collection1401afb20::BGSInventoryList_ForEach_16(void* argument)
{
    ReadLockGuard1401afb20 guard(&lock);
    BSTArray_ForEach_16(items, argument);
}
}   // namespace f4m_1401afb20

// @f4 0x1401afb60
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<SaveGameFunctor>   bstarray.h:688
namespace f4m_1401afb70 {
struct Elem_1401afb70
{
    void BGSInventoryItem_SaveGame(void* arg) throw();
    char data[16];
};

struct Holder_1401afb70
{
    Elem_1401afb70* data;           // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0c;
    uint32_t size;                  // 0x10

    Elem_1401afb70* begin() const { return size == 0 ? 0 : data; }
    Elem_1401afb70* end() const { return size == 0 ? 0 : data + size; }

    int BSTArray_ForEach_17(void** arg);
};

int Holder_1401afb70::BSTArray_ForEach_17(void** arg)
{
    Elem_1401afb70* it = begin();
    Elem_1401afb70* last = end();
    for (; it != last; ++it)
        it->BGSInventoryItem_SaveGame(*arg);
    return 1;
}
}   // namespace f4m_1401afb70

// @f4 0x1401afe10
// BGSInventoryItem::ForEachStack<<lambda_367b5fb1c236fb7397912256b55b297f> >   bgsinventoryitem.h:265
namespace f4m_1401afe20 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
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

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A form.  src: RTTI
class TESForm;

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject;

// The instance data of a base object (its mods).  src: RTTI
class TBO_InstanceData;

// src: RTTI
class ExtraDataList {
public:
    // ExtraDataList::GetInstanceData  // src: modding community (Buffout 4 PDB)
    TBO_InstanceData* ExtraDataList_GetInstanceData();
};

// The state of one inventory stack.  src: modding community (Buffout 4 PDB, name)
struct InventoryStackState {
    // src: modding community (Buffout 4 PDB)
    bool HaveEquivalentStackData(const InventoryStackState* other) const;
};

// The search that the lambda below belongs to.  src: reasoned (fields the lambda reads)
struct EquippedStackSearch {
    uint8_t pad00[0x8];
    TBO_InstanceData* instance;  // src: reasoned (+0x8)
    uint32_t slotBit;            // src: reasoned (+0x10)
    bool notFlag8;               // src: reasoned (+0x14)
};

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // One stack of the item.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
    struct Stack : InventoryStackState {
        uint8_t pad00[0x10];
        Stack* nextStack;      // src: reasoned (+0x10)
        ExtraDataList* extra;  // src: reasoned (+0x18)
        uint32_t count;        // src: reasoned (+0x20)
        uint16_t flags;        // src: reasoned (+0x24)

        bool IsFlag20() const { return (flags & 0x20) != 0; }
        bool IsFlag8() const { return (flags & 8) != 0; }
    };

    // BGSInventoryItem::ForEachStack<_lambda_367b5fb1c236fb7397912256b55b297f_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult BGSInventoryItem_ForEachStack(F& functor);

    TESBoundObject* object;
    Stack* stacks;
};

// _lambda_367b5fb1c236fb7397912256b55b297f_: finds the stack with one instance that is equipped in one slot (its type
// has no name in C++).
struct EquippedStack367b5fb1 {
    BSContainer::ForEachResult operator()(BGSInventoryItem::Stack& stack)
    {
        TBO_InstanceData* wanted = search.instance;
        if (stack.extra->ExtraDataList_GetInstanceData() == wanted && (stack.flags & (1 << search.slotBit)) != 0) {
            search.notFlag8 = !stack.IsFlag8();
            result = BSContainer::kStop;
        }
        return result;
    }

    EquippedStackSearch& search;
    BSContainer::ForEachResult& result;
};

// Calls the lambda on each stack until it says to stop.
template <>
BSContainer::ForEachResult BGSInventoryItem::BGSInventoryItem_ForEachStack<EquippedStack367b5fb1>(EquippedStack367b5fb1& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    Stack* stack = stacks;
    while (result == BSContainer::kContinue && stack) {
        result = functor(*stack);
        stack = stack->nextStack;
    }
    return result;
}
}   // namespace f4m_1401afe20

// @f4 0x1401afe90
// BGSInventoryItem::ForEachStack<<lambda_b62d42038759c6ee035d7a8b2e5165b1> >   bgsinventoryitem.h:265
namespace f4m_1401afea0 {
struct Stack;
struct Functor;
struct InventoryItem;

struct Stack
{
    uint8_t pad0[0x10];
    Stack* m10;
};

struct Functor
{
    void* m0;
    void** m8;
};

struct InventoryItem
{
    void* pObject;      // +0x0
    Stack* spStackData; // +0x8
};

extern "C" void BGSInventoryList_AddItem(void*, void*, Stack*, uint64_t*, uint64_t*);

static inline bool HasStack(Stack* p, Stack* q)
{
    return p != 0 && q != 0;
}

uint32_t BGSInventoryItem_ForEachStack_2(const InventoryItem* apItem, const Functor& arFunctor)
{
    uint64_t* pCount = 0;
    Stack* stack = apItem->spStackData;
    while (HasStack(stack, stack))
    {
        pCount = 0;
        BGSInventoryList_AddItem(arFunctor.m0, *arFunctor.m8, stack, 0, pCount);
        stack = stack->m10;
    }
    return 1;
}
}   // namespace f4m_1401afea0

// @f4 0x1401afef0
// BGSInventoryItem::ForEachStack<<lambda_ed0f6f7e78a644a1fac4fd8d6a7624a9> >   bgsinventoryitem.h:265
namespace f4m_1401aff00 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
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

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A form.  src: RTTI
class TESForm;

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject;

// The instance data of a base object (its mods).  src: RTTI
class TBO_InstanceData;

// src: RTTI
class ExtraDataList {
public:
    // ExtraDataList::HasQuestObjectAlias  // src: modding community (Buffout 4 PDB)
    bool ExtraDataList_HasQuestObjectAlias();
};

// The state of one inventory stack.  src: modding community (Buffout 4 PDB, name)
struct InventoryStackState {
    // src: modding community (Buffout 4 PDB)
    bool HaveEquivalentStackData(const InventoryStackState* other) const;
};

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // One stack of the item.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
    struct Stack : InventoryStackState {
        uint8_t pad00[0x10];
        Stack* nextStack;      // src: reasoned (+0x10)
        ExtraDataList* extra;  // src: reasoned (+0x18)
        uint32_t count;        // src: reasoned (+0x20)
        uint16_t flags;        // src: reasoned (+0x24)

        bool IsFlag20() const { return (flags & 0x20) != 0; }
    };

    // BGSInventoryItem::ForEachStack<_lambda_ed0f6f7e78a644a1fac4fd8d6a7624a9_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult BGSInventoryItem_ForEachStack_3(F& functor);

    TESBoundObject* object;
    Stack* stacks;
};

// _lambda_ed0f6f7e78a644a1fac4fd8d6a7624a9_: adds up the counts of the stacks that a quest alias uses (its type has no
// name in C++).
struct StackCountEd0f6f7e {
    BSContainer::ForEachResult operator()(BGSInventoryItem::Stack& stack)
    {
        if (stack.extra->ExtraDataList_HasQuestObjectAlias()) {
            total += stack.count;
        }
        return BSContainer::kContinue;
    }

    int32_t& total;
};

// Calls the lambda on each stack until it says to stop.
template <>
BSContainer::ForEachResult BGSInventoryItem::BGSInventoryItem_ForEachStack_3<StackCountEd0f6f7e>(StackCountEd0f6f7e& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    Stack* stack = stacks;
    while (result == BSContainer::kContinue && stack) {
        result = functor(*stack);
        stack = stack->nextStack;
    }
    return result;
}
}   // namespace f4m_1401aff00

// @f4 0x1401aff40
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BGSMessage *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:342
namespace f4m_1401aff50 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool BSTScatterTableKernel_GetAt(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace f4m_1401aff50

// @f4 0x1401affb0
// IsInArray<BSTEventSink<BGSInventoryListEvent::Event> *,ArrayEqualFunctor<BSTEventSink<BGSInventoryListEvent::Event> *,BSTEventSink<BGSInventoryListEvent::Event> *>,BSTArrayHeapAllocator,BSTEventSink<B   bstarrayalg.h:305
namespace f4m_1401affc0 {
struct BSTEventSinkBGSInventoryListEvent_Event;  // BSTEventSink<BGSInventoryListEvent::Event>

// BSTArray<BSTEventSink<BGSInventoryListEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryListEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSInventoryListEvent::Event>*, BSTEventSink<BGSInventoryListEvent::Event>*>: tells whether two items are the same.
struct BSTEventSinkBGSInventoryListEvent_EventEqualFunctor {
    bool operator()(const BSTEventSinkBGSInventoryListEvent_Event* a, const BSTEventSinkBGSInventoryListEvent_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_f(BSTEventSinkBGSInventoryListEvent_EventPtrArray& array, BSTEventSinkBGSInventoryListEvent_Event*& key, BSTEventSinkBGSInventoryListEvent_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSInventoryListEvent_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1401affc0

// @f4 0x1401b0010
// IsInArray<BSTEventSink<BGSInventoryListEvent::Event> *,BSTArrayHeapAllocator,BSTEventSink<BGSInventoryListEvent::Event> *>   bstarrayalg.h:310
namespace f4m_1401b0020 {
struct BSTEventSinkBGSInventoryListEvent_Event;  // BSTEventSink<BGSInventoryListEvent::Event>

// BSTArray<BSTEventSink<BGSInventoryListEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryListEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_2(BSTEventSinkBGSInventoryListEvent_EventPtrArray& array, BSTEventSinkBGSInventoryListEvent_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSInventoryListEvent_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1401b0020

// @f4 0x1401b0070
// BSScrapArray<BGSInventoryItem::Stack *>::BSScrapArray<BGSInventoryItem::Stack *>   bsscraparray.inl:23
namespace f4m_1401b0080 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1401b0080 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1401b0080* BSScrapArray_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls1401b0080* Cls1401b0080::BSScrapArray_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_1401b0080

// @f4 0x1401b00a0
// BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1401b00b0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1401b00b0

// @f4 0x1401b00c0
// BSTArray<BGSInventoryItem::Stack *,BSScrapArrayAllocator>::BSTArray<BGSInventoryItem::Stack *,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_1401b00d0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1401b00d0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1401b00d0* BSTArray_ctor_2();
};

extern void BSTArrayBase_ctor(void*);

Cls1401b00d0* Cls1401b00d0::BSTArray_ctor_2()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_1401b00d0

// @f4 0x1401b00f0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1401b0100 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1401b0100

// @f4 0x1401b0140
// BSTEventSource<BGSInventoryListEvent::Event>::BSTEventSource<BGSInventoryListEvent::Event>   bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1401b0150 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_1401b0150
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1401b0310
// BSScrapArray<BGSInventoryItem::Stack *>::~BSScrapArray<BGSInventoryItem::Stack *>
namespace f4m_1401b0320 {
struct BGSInventoryItem_Stack;  // BGSInventoryItem::Stack
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BGSInventoryItem::Stack*, BSScrapArrayAllocator>
struct BGSInventoryItem_StackPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BGSInventoryItem_StackPtrArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1401b0320

// @f4 0x1401b0340
// BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1401b0350 {
struct BSTEventSinkBGSInventoryListEvent_Event;  // BSTEventSink<BGSInventoryListEvent::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BGSInventoryListEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryListEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBGSInventoryListEvent_EventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1401b0350

// @f4 0x1401b0380
// BSTArray<BGSInventoryItem::Stack *,BSScrapArrayAllocator>::~BSTArray<BGSInventoryItem::Stack *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1401b0390 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1401b0390

// @f4 0x1401b03b0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::~BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1401b03c0 {
extern void BGSInventoryItem_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_dtor_3(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                BGSInventoryItem_dtor(data);
                data += 0x10;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_1401b03c0

// @f4 0x1401b0450
// BSTEventSource<BGSInventoryListEvent::Event>::~BSTEventSource<BGSInventoryListEvent::Event>
namespace f4m_1401b0460 {
struct BGSInventoryListEvent_EventSink;  // BSTEventSink<BGSInventoryListEvent::Event>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSInventoryListEvent::Event>*, BSTArrayHeapAllocator>
struct BGSInventoryListEvent_EventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<BGSInventoryListEvent::Event>
struct BGSInventoryListEvent_EventSource {
    BSSpinLock lock;
    BGSInventoryListEvent_EventSinkPtrArray sinks;
    BGSInventoryListEvent_EventSinkPtrArray pendingRegisters;
    BGSInventoryListEvent_EventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BGSInventoryListEvent_EventSource::BSTEventSource_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_1401b0460

// @f4 0x1401b0590
// SaveGameFunctor::operator()   bgsinventorylist.cpp:337
namespace f4m_1401b05a0 {
void BGSInventoryItem_SaveGame(void*, void*);

int SaveGameFunctor_op_call(void* apArg1, void* apArg2)
{
    BGSInventoryItem_SaveGame(apArg2, *(void**)apArg1);
    return 1;
}
}   // namespace f4m_1401b05a0

// @f4 0x1401b05b0
// BGSInventoryItem::`scalar deleting destructor'
namespace f4m_1401b05c0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSInventoryItem_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSInventoryItem_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSInventoryItem_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1401b05c0

// @f4 0x1401b0610
// BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1401b0620 {
struct BSTEventSinkBGSInventoryListEvent_Event;  // BSTEventSink<BGSInventoryListEvent::Event>

// BSTArray<BSTEventSink<BGSInventoryListEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryListEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_4(BSTEventSinkBGSInventoryListEvent_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBGSInventoryListEvent_EventPtrArray::BSTArray_Add_4(BSTEventSinkBGSInventoryListEvent_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBGSInventoryListEvent_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBGSInventoryListEvent_Event**>(data)[index]) BSTEventSinkBGSInventoryListEvent_Event*(item);
    }
    return index;
}
}   // namespace f4m_1401b0620

// @f4 0x1401b0670
// BSTArray<BGSInventoryItem::Stack *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1401b0680 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_Add_5(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_1401b0680

// @f4 0x1401b06d0
// BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1401b06e0 {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace f4m_1401b06e0

// @f4 0x1401b0710
// BSTArray<BGSInventoryItem::Stack *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1401b0720 {
struct BGSInventoryItem_Stack;  // BGSInventoryItem::Stack
class ScrapHeap;

// BSTArray<BGSInventoryItem::Stack*, BSScrapArrayAllocator>
struct BGSInventoryItem_StackPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSInventoryItem_StackPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSInventoryItem_Stack*));
}
}   // namespace f4m_1401b0720

// @f4 0x1401b0750
// BSTArray<BSTTuple<unsigned int,unsigned int>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1401b0760 {
struct BSTTupleUintUint;  // BSTTuple<uint,uint>
class ScrapHeap;

// BSTArray<BSTTuple<uint,uint>, BSScrapArrayAllocator>
struct BSTTupleUintUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleUintUintArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTTuple<uint,uint>) */);
}
}   // namespace f4m_1401b0760

// @f4 0x1401b0790
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1401b07a0 {
struct BGSInventoryItem;  // BGSInventoryItem

// BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>
struct BGSInventoryItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSInventoryItemArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BGSInventoryItem) */);
}
}   // namespace f4m_1401b07a0

// @f4 0x1401b07d0
// BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1401b07e0 {
struct BSTEventSinkBGSInventoryListEvent_Event;  // BSTEventSink<BGSInventoryListEvent::Event>

// BSTArray<BSTEventSink<BGSInventoryListEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryListEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBGSInventoryListEvent_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1401b07e0

// @f4 0x1401b0800
// BSTArray<BGSInventoryItem::Stack *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1401b0810 {
struct ScrapBuffer14035 {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t pad14;
    uint32_t size;
};

extern void BSScrapArrayAllocator_Deallocate(ScrapBuffer14035* buffer);

// src: reasoned name (empties the buffer, optionally releasing its storage)
void BSTArray_Clear(ScrapBuffer14035* buffer, bool release)
{
    if (buffer->data) {
        if (release)
            BSScrapArrayAllocator_Deallocate(buffer);
        buffer->size = 0;
    }
}
}   // namespace f4m_1401b0810

// @f4 0x1401b0830
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1401b0840 {
extern "C" void BGSInventoryItem_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear_2(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BGSInventoryItem_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_1401b0840

// @f4 0x1401b08a0
// ProcessWeaponStrikeMagicFunctor::CompareData   bgsinventorylist.cpp:694
namespace f4m_1401b08b0 {
class AlchemyItem;
class ExtraDataList;

struct Source {
    void* unk00;
    void* unk08;
    void* unk10;
    ExtraDataList* extra;
};

struct Cached {
    void* unk00;
    void* unk08;
    void* unk10;
    void* first;
    AlchemyItem* poison;
};

void* ExtraDataList_GetEnchantment(ExtraDataList* list);
AlchemyItem* GetAppliedPoison(const ExtraDataList* list);

bool ProcessWeaponStrikeMagicFunctor_CompareData(Cached* self, Source* source)
{
    bool result = false;
    if (!self->first)
        self->first = ExtraDataList_GetEnchantment(source->extra);
    if (!self->poison) {
        self->poison = GetAppliedPoison(source->extra);
        if (self->poison)
            result = true;
    }
    return result;
}
}   // namespace f4m_1401b08b0

// @f4 0x1401b0920
// RefMatchFunctor::CompareData   bgsinventorylist.cpp:435
namespace f4m_1401b0930 {
// src: RTTI
//
// The table at 0x142c5ccf0 is the first entry after the object locator at
// 0x1430b75c0, whose type descriptor names class RefMatchFunctor, so this
// function is that class's first virtual.  The table holds one further entry and
// ends there; nothing here says what that one is.
//
// The functor holds one identifier, and this function answers whether the
// identifier of the thing it is given is the same.  It does not read the thing
// itself: it hands the object found inside the argument, at +0x18, to a routine
// that works out and returns the identifier to compare, and then compares the
// value that routine leaves behind with the one the functor holds.  Whether the
// argument is still owned afterwards is not visible here, so it is not claimed.
//
// The argument and the object are modelled only as far as this function uses
// them: the argument is only a container for the object pointer at +0x18, and
// the object is never looked inside at all.  The widths are the ones the code
// uses: the identifiers are four-byte values and the object pointer is a pointer.
struct MatchedObject;

struct MatchArgument
{
    char unknown[0x18];   // the fields before the object are not used here
    MatchedObject* object;
};

extern unsigned int* ExtraDataList_GetOriginalReferenceHandle(MatchedObject* object, unsigned int* value);

class RefMatchFunctor
{
public:
    virtual bool IsMatch(MatchArgument* argument);

protected:
    unsigned int id;
};

bool RefMatchFunctor::IsMatch(MatchArgument* argument)
{
    unsigned int value;
    unsigned int* found = ExtraDataList_GetOriginalReferenceHandle(argument->object, &value);
    return *found == this->id;
}
}   // namespace f4m_1401b0930

// @f4 0x1401b0970
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1401b0980 {
void BGSInventoryItem_dtor(void* entry);

struct Entry
{
    void* unk00;
    void* unk08;
};

struct Owner
{
    Entry* entries;
};

void BSTArray_DestructItems(Owner* owner, uint32_t index, uint32_t count)
{
    Entry* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        BGSInventoryItem_dtor(entry);
        ++entry;
    }
}
}   // namespace f4m_1401b0980

// @f4 0x1401b0a20
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRefAlias const *,BGSMessage *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRefAlias const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:301
namespace f4m_1401b0a30 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1401b0a30

// @f4 0x1401b0b40
// BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1401b0b50 {
struct BSTEventSinkBGSInventoryListEvent_Event;  // BSTEventSink<BGSInventoryListEvent::Event>

// BSTArray<BSTEventSink<BGSInventoryListEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryListEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBGSInventoryListEvent_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBGSInventoryListEvent_Event*));
}
}   // namespace f4m_1401b0b50

// @f4 0x1401b0b70
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1401b0b80 {
struct BGSInventoryItem;  // BGSInventoryItem

// BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>
struct BGSInventoryItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSInventoryItemArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(BGSInventoryItem) */);
}
}   // namespace f4m_1401b0b80

// @f4 0x1401b0ba0
// BSTEventSource<BGSInventoryListEvent::Event>::Notify   bstevent.h:207
namespace f4m_1401b0bb0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1401b0bb0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown1401b0bb0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent1401b0bb0;
class Unknown1401b0bb0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink1401b0bb0 {
public:
    virtual ~UnknownSink1401b0bb0();
    virtual int ProcessEvent(const UnknownEvent1401b0bb0* event, Unknown1401b0bb0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown1401b0bb0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink1401b0bb0*> sinks;
    BSTArray<UnknownSink1401b0bb0*> pendingRegisters;
    BSTArray<UnknownSink1401b0bb0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent1401b0bb0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown1401b0bb0::BSTEventSource_Notify(const UnknownEvent1401b0bb0* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_1401b0bb0

// @f4 0x1401b0eb0
// BGSRefAlias::QDisplayName   bgsrefalias.h:270
namespace f4m_1401b0ec0 {
// Anonymous-namespace hash map lookup: opens with a bucket scan.
// src: string in the executable (staging neighbours) + verified twin 0x1400dabf0

struct HashEntry_1401b0ec0
{
    unsigned long long key;
    unsigned long long value;
    HashEntry_1401b0ec0* next;
};

struct HashMap_1401b0ec0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeOffset;
    HashEntry_1401b0ec0* eolPtr;
    unsigned long long unk20;
    HashEntry_1401b0ec0* entries;

    HashEntry_1401b0ec0* Find(unsigned long long key)
    {
        if (!entries)
            return 0;
        HashEntry_1401b0ec0* entry = &entries[(unsigned int)(key >> 3) & (capacity - 1)];
        if (!entry || !entry->next)
            return 0;
        HashEntry_1401b0ec0* result = 0;
        do
        {
            if (entry->key == key)
            {
                result = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != eolPtr);
        return result;
    }

    bool GetAt(unsigned long long key, unsigned long long& value)
    {
        HashEntry_1401b0ec0* entry = Find(key);
        if (!entry)
            return false;
        value = entry->value;
        return true;
    }
};

extern HashMap_1401b0ec0 BGSRefAlias_AllDisplayNamesMap;

unsigned long long BGSRefAlias_QDisplayName(unsigned long long key)
{
    unsigned long long value = 0;
    BGSRefAlias_AllDisplayNamesMap.GetAt(key, value);
    return value;
}
}   // namespace f4m_1401b0ec0

// @f4 0x1401b0f10
// ProcessWeaponStrikeMagicFunctor::QFoundEnchantment   bgsinventorylist.cpp:711
namespace f4m_1401b0f20 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* ProcessWeaponStrikeMagicFunctor_QFoundEnchantment(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_1401b0f20

// @f4 0x1401b0f20
// ProcessWeaponStrikeMagicFunctor::QFoundPoison   bgsinventorylist.cpp:712
namespace f4m_1401b0f30 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* ProcessWeaponStrikeMagicFunctor_QFoundPoison(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_1401b0f30

// @f4 0x1401b0f30
// BSTScatterTableDefaultKVStorage<BGSRefAlias const *,BGSMessage *>::QKey   bstscattertable.h:1615
namespace f4m_1401b0f40 {
// Returns the object it is given, unchanged.
void* BSTScatterTableDefaultKVStorage_QKey(void* object)
{
    return object;
}
}   // namespace f4m_1401b0f40

// @f4 0x1401b0f40
// BSTScatterTableEntry<BGSRefAlias const *,BGSMessage *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1401b0f50 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey(void* self) { return self; }
}   // namespace f4m_1401b0f50

// @f4 0x1401b0f50
// SetTimeLeftFunctor::QTime   bgsinventorylist.cpp:610
namespace f4m_1401b0f60 {
// The object this accessor reads from; the float it returns sits at 0x10.
struct Rec1401b0f60 {
    uint64_t unk00;   // 0x00
    uint64_t unk08;   // 0x08
    float unk10;      // 0x10
};

float SetTimeLeftFunctor_QTime(Rec1401b0f60* self)
{
    return self->unk10;
}
}   // namespace f4m_1401b0f60

// @f4 0x1401b0f60
// BSTScatterTableDefaultKVStorage<BGSRefAlias const *,BGSMessage *>::QValue   bstscattertable.h:1616
namespace f4m_1401b0f70 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1401b0f70

// @f4 0x1401b0f70
// BSTScatterTableEntry<BGSRefAlias const *,BGSMessage *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1401b0f80 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1401b0f80

// @f4 0x1401b0f80
// BGSInventoryList::InventoryWeightFunctor::QWeight   bgsinventorylist.h:79
namespace f4m_1401b0f90 {
// Returns the float stored at offset 0x08 of the object.
float BGSInventoryList_InventoryWeightFunctor_QWeight(float* self)
{
    return self[2];
}
}   // namespace f4m_1401b0f90

// @f4 0x1401b0f90
// BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1401b0fa0 {
struct BSTEventSinkBGSInventoryListEvent_Event;  // BSTEventSink<BGSInventoryListEvent::Event>

// BSTArray<BSTEventSink<BGSInventoryListEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryListEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkBGSInventoryListEvent_EventPtrArray::BSTArray_RemoveFast(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkBGSInventoryListEvent_Event*));
    size -= count;
}
}   // namespace f4m_1401b0fa0

// @f4 0x1401b0ff0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1401b1000 {
// Elements of this array are 16 bytes and are destroyed through an out-of-line helper.
struct Item {
    void* key;
    void* value;
};

extern void BGSInventoryItem_dtor(void* item);

// A growable array: the heap block first, then the element count.
class ItemArray {
public:
    BSTArrayHeapAllocator allocator;  // data at +0x00, capacity at +0x08
    BSTArrayBase base;                // size at +0x10
};

// Removes count elements starting at index: destroys them, slides the rest of
// the block into place and shrinks the array.
void BSTArray_RemoveFast_2(ItemArray* self, uint32_t index, uint32_t count) {
    uint32_t tail = self->base.size - index - count;
    uint32_t moveCount = tail < count ? tail : count;
    Item* item = static_cast<Item*>(self->allocator.data) + index;
    for (uint32_t i = 0; i < count; ++i) {
        BGSInventoryItem_dtor(item);
        ++item;
    }
    self->base.MoveItems(self->allocator.data, index, self->base.size - moveCount, moveCount, sizeof(Item));
    self->base.size -= count;
}
}   // namespace f4m_1401b1000

// @f4 0x1401b10d0
// ModTimeLeftFunctor::WriteDataImpl   bgsinventorylist.cpp:631
namespace f4m_1401b10e0 {
extern "C" float ExtraDataList_GetTimeLeft(void* self);
extern "C" void ExtraDataList_SetTimeLeft(void* self);

extern "C" void ModTimeLeftFunctor_WriteDataImpl(void* self, void* unused, void* obj)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint8_t* o = reinterpret_cast<uint8_t*>(obj);
    float value = ExtraDataList_GetTimeLeft(*reinterpret_cast<void**>(o + 0x18));
    float sum = value + *reinterpret_cast<float*>(p + 0x18);
    float result = 0.0f;
    if (sum >= 0.0f) {
        result = sum;
    }
    *reinterpret_cast<float*>(p + 0x10) = result;
    ExtraDataList_SetTimeLeft(*reinterpret_cast<void**>(o + 0x18));
}
}   // namespace f4m_1401b10e0

// @f4 0x1401b1120
// ProcessWeaponStrikeMagicFunctor::WriteDataImpl   bgsinventorylist.cpp:716
namespace f4m_1401b1130 {
struct Record_1401b1130
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    void* data;
};

extern void ExtraDataList_RemovePoison(void* data);

void ProcessWeaponStrikeMagicFunctor_WriteDataImpl(const void*, const void*, const Record_1401b1130* record)
{
    ExtraDataList_RemovePoison(record->data);
}
}   // namespace f4m_1401b1130

// @f4 0x1401b1130
// RemoveQuestAliasFunctor::WriteDataImpl   bgsinventorylist.cpp:451
namespace f4m_1401b1140 {
struct Object;
struct Arg2;
struct Type2_10;

struct Object
{
	char pad00[0x10];
	Type2_10* p10;
};

struct Arg2
{
	char pad00[0x18];
	unsigned __int64 u18;
};

struct Type2_10
{
	char pad00[0x10];
	unsigned __int64 u10;
	char pad18[0x4];
	unsigned int u1c;
};

void ExtraDataList_RemoveAliasFromExtraInstanceArray(unsigned __int64, Type2_10*);
unsigned __int64 BGSRefAlias_QDisplayName(Type2_10*);
void ExtraDataList_ClearMatchingTextData(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void RemoveQuestAliasFunctor_WriteDataImpl(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2)
{
	Type2_10* v0 = apThis->p10;
	ExtraDataList_RemoveAliasFromExtraInstanceArray(apArg2->u18, v0);
	Type2_10* v1 = apThis->p10;
	if (((unsigned char)(v1->u1c >> 0x11) & 1))
	{
	unsigned int v2 = v1->u1c >> 0x11;
	unsigned __int64 r1 = BGSRefAlias_QDisplayName(v1);
	if (r1)
	{
	unsigned __int64 v3 = r1;
	unsigned __int64 r2 = BGSRefAlias_QDisplayName(v1);
	unsigned __int64 v4 = r2;
	ExtraDataList_ClearMatchingTextData(apArg2->u18, r2, v1->u10, auiArg1);
	}
	}
}
}   // namespace f4m_1401b1140

// @f4 0x1401b11a0
// SetItemOriginalReferenceFunctor::WriteDataImpl   bgsinventorylist.cpp:931
namespace f4m_1401b11b0 {
struct Unused;
struct Target;

// A source with a 32-bit value at +0x10.  src: reasoned name
struct Source {
    char unknown000[0x10];
    uint32_t value;
};

// An object whose target sits at +0x18.  src: reasoned name
struct Holder {
    char unknown000[0x18];
    Target* target;
};

void ExtraDataList_SetOriginalReferenceExtra(Target* target, uint32_t* value);

// Hands the source's value to the holder's target.
void SetItemOriginalReferenceFunctor_WriteDataImpl(const Source* source, Unused* unused, Holder* holder)
{
    uint32_t value = source->value;
    ExtraDataList_SetOriginalReferenceExtra(holder->target, &value);
}
}   // namespace f4m_1401b11b0

// @f4 0x1401b11c0
// SetItemOwnershipFunctor::WriteDataImpl   bgsinventorylist.cpp:895
namespace f4m_1401b11d0 {
struct Object;
struct Arg2;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Arg2
{
	char pad00[0x18];
	unsigned __int64 u18;
};

void ExtraDataList_SetOwnership(unsigned __int64, unsigned __int64, unsigned int);

void SetItemOwnershipFunctor_WriteDataImpl(Object* apThis, void*, Arg2* apArg2)
{
	ExtraDataList_SetOwnership(apArg2->u18, apThis->u10, 0);
}
}   // namespace f4m_1401b11d0

// @f4 0x1401b11e0
// SetTimeLeftFunctor::WriteDataImpl   bgsinventorylist.cpp:614
namespace f4m_1401b11f0 {
class ExtraDataList;
class TESBoundObject;
struct InventoryStack
{
    virtual ~InventoryStack();
    uint32_t refCount;
    InventoryStack* nextStack;
    ExtraDataList* extra;
};

class StackDataWriteFunctor
{
public:
    virtual void WriteDataImpl(TESBoundObject& baseObject, InventoryStack& stack) = 0;
private:
    bool shouldSplitStacks;
    bool transferEquippedToSplitStack;
};

extern void ExtraDataList_SetTimeLeft(ExtraDataList* extra, float timeLeft);

class SetTimeLeftFunctor : public StackDataWriteFunctor
{
public:
    void SetTimeLeftFunctor_WriteDataImpl(TESBoundObject&, InventoryStack& stack);
private:
    float timeLeft;
};

void SetTimeLeftFunctor::SetTimeLeftFunctor_WriteDataImpl(TESBoundObject&, InventoryStack& stack)
{
    ExtraDataList_SetTimeLeft(stack.extra, timeLeft);
}
}   // namespace f4m_1401b11f0

// @f4 0x1401b11f0
// BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *,BSTArrayHeapAllocator>::begin   bstarray.inl:286
namespace f4m_1401b1200 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_1401b1200 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin(Owner_1401b1200* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_1401b1200

// @f4 0x1401b1210
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::begin   bstarray.inl:286
namespace f4m_1401b1220 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_1401b1220 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin_2(Owner_1401b1220* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_1401b1220

// @f4 0x1401b1230
// BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *,BSTArrayHeapAllocator>::end   bstarray.inl:308
namespace f4m_1401b1240 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_1401b1240

// @f4 0x1401b1260
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::end   bstarray.inl:308
namespace f4m_1401b1270 {
uint64_t BSTArray_end_2(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if (!(value1 != 0)) {
        *reinterpret_cast<uint64_t*>(arg2) = 0;
        return arg2;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(arg2) = ((static_cast<uint64_t>(value1) << 4) + value2);
    return arg2;
}
}   // namespace f4m_1401b1270

// @f4 0x1429af0d0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429af0e0 {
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
}   // namespace f4m_1429af0e0

// @f4 0x1429af100
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429af110 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429af110

// @f4 0x1429af110
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429af120 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429af120

// @f4 0x1429af120
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429af130 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429af130

// @f4 0x1429af130
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429af140 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429af140

// @f4 0x1429af140
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429af150 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429af150

// @f4 0x1429af150
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429af160 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_1429af160

// @f4 0x1429af170
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429af180 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429af180

// @f4 0x1429af190
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429af1a0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429af1a0

// @f4 0x1429af1a0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429af1b0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429af1b0

// @f4 0x1429af1c0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429af1d0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429af1d0

// @f4 0x1429af1e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429af1f0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429af1f0

// @f4 0x1429af200
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429af210 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429af210

// @f4 0x1429af220
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429af230 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458d4aa4;
extern "C" float DAT_1458d4aa8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458d4aa4 = v;
    DAT_1458d4aa8 = v;
}
}   // namespace f4m_1429af230

// @f4 0x1429af250
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429af260 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458d4a94;
extern "C" float DAT_1458d4a98;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458d4a94 = v;
    DAT_1458d4a98 = v;
}
}   // namespace f4m_1429af260

// @f4 0x142b59750
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b59760 {
class BSHandleRefObject142b59760 {
public:
    virtual ~BSHandleRefObject142b59760();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b59760 {
    BSHandleRefObject142b59760* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b59760 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b59760()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b59760* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b59760* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b59760

// @f4 0x142b597b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b597c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b597c0

// @f4 0x142b597c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b597d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b597d0

// @f4 0x142b597d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142b597e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b597e0

// @f4 0x142b597e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b597f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b597f0

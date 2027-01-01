#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"

// @f4 0x140a308f0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a30900 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a30900

// @f4 0x140a30940
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a30950 {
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
}   // namespace f4m_140a30950

// @f4 0x140a30a50
// HUDExplosivesDataModel::HUDExplosivesDataModel   hudexplosivesdatamodel.cpp:42
namespace f4m_140a30a60 {
extern "C" void BSTValueEventSource_ctor(void* self);
extern "C" void* nsHUDModes_QExplosiveIndicatorsModesA();
extern "C" void HUDModes_ctor(void* self, void* arg);
extern "C" void* BSTGlobalEvent_EventSource_ctor(void* self, void* arg);
extern "C" void BSTEventSource_RegisterSink(void* self, void* arg);
extern "C" void* DAT_145a60e70;
extern "C" void* DAT_1458cec18;
extern "C" void* DAT_145a60e90;
extern "C" void* DAT_142d15998;

struct Cls_140a30a60 {
    void* vftable;
    uint8_t unk08[0x30];
    uint8_t unk38[0x8];
};

extern "C" void* HUDExplosivesDataModel_ctor(Cls_140a30a60* self)
{
    self->vftable = &DAT_142d15998;
    BSTValueEventSource_ctor(&self->unk08);
    void* r = nsHUDModes_QExplosiveIndicatorsModesA();
    HUDModes_ctor(&self->unk38, r);
    void* ev = DAT_145a60e70;
    if (ev == nullptr) {
        ev = BSTGlobalEvent_EventSource_ctor(&DAT_145a60e90, static_cast<uint8_t*>(DAT_1458cec18) + 0x10);
        DAT_145a60e70 = ev;
    }
    BSTEventSource_RegisterSink(static_cast<uint8_t*>(ev) + 0x10, self);
    return self;
}
}   // namespace f4m_140a30a60

// @f4 0x140a30ea0
// HUDExplosivesDataModel::ProcessEvent   hudexplosivesdatamodel.cpp:52
namespace f4m_140a30eb0 {
class QueuedItem;

// src: reasoned name. A queue at +0x38 of its owner.
class ItemQueue {
public:
    void HUDModes_OnHUDModesChanged(QueuedItem* item);  // queues one item
};

// src: reasoned name. A visitor that queues each item it is given and stops after the first.
class QueueItemVisitor {
public:
    uint32_t HUDExplosivesDataModel_ProcessEvent(QueuedItem* const& item);

    char unk00[0x38];
    ItemQueue queue;  // 38
};

// Queues the item and stops the walk (0).
uint32_t QueueItemVisitor::HUDExplosivesDataModel_ProcessEvent(QueuedItem* const& item)
{
    queue.HUDModes_OnHUDModesChanged(item);
    return 0;
}
}   // namespace f4m_140a30eb0

// @f4 0x140a31310
// <lambda_13c83e8bb7fb2a397b28b7f4e677ae78>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a31320 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_13c83e8b_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a31320

// @f4 0x140a31390
// <lambda_02ef83cdd7c27be8903cdc123a48abbe>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a313a0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_02ef83cd_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a313a0

// @f4 0x140a31420
// <lambda_d1f72492560699142f99c41a50735980>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a31430 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d1f72492_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140a31430

// @f4 0x140a31470
// <lambda_d1f72492560699142f99c41a50735980>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a31480 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d1f72492(ManagedObject* const& object)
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
}   // namespace f4m_140a31480

// @f4 0x140a314f0
// <lambda_76b3d9fe897ba829d48848c42b943a43>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a31500 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_76b3d9fe_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a31500

// @f4 0x140a31510
// <lambda_76b3d9fe897ba829d48848c42b943a43>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a31520 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_76b3d9fe(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a31520

// @f4 0x140a31550
// <lambda_598f664a146d83291167b7301a9d453b>::operator()   projectile.h:361
namespace f4m_140a31560 {
struct Item_140a31560;

bool Projectile_Manager_IsProjectileCellAttached(Item_140a31560* item);
int lambda_e0dea8c4_op_call(void* target, Item_140a31560* item);

struct Holder_140a31560
{
    void* target;   // 0x00

    int lambda_598f664a_op_call(Item_140a31560* item);
};

int Holder_140a31560::lambda_598f664a_op_call(Item_140a31560* item)
{
    if (Projectile_Manager_IsProjectileCellAttached(item))
        return lambda_e0dea8c4_op_call(target, item);
    return 1;
}
}   // namespace f4m_140a31560

// @f4 0x140a31850
// ArrayQuickSortRecursive<HUDExplosiveIndicatorData,<lambda_f3a9d83c3fcc977f7c8c586f248b6a10>,BSTArrayHeapAllocator>   bstarrayalg.inl:75
namespace f4m_140a31860 {
class SortCompare10;

// src: reasoned name. A sorted array whose 32-bit count is at +0x10.
struct SortedArray10 {
    char unk00[0x10];
    uint32_t count;  // 10
};

uint32_t ArrayPartitionRecursive(SortedArray10* array, SortCompare10* compare, uint32_t low, uint32_t high);  // partitions

// src: reasoned name (one instance of a quicksort template). Sorts [low, high]: partitions, sorts the lower part
// recursively and continues with the upper part in place.
void ArrayQuickSortRecursive_f(SortedArray10* array, SortCompare10* compare, uint32_t low, uint32_t high)
{
    while (low < high) {
        uint32_t pivot = ArrayPartitionRecursive(array, compare, low, high);
        if (pivot > 0) {
            ArrayQuickSortRecursive_f(array, compare, low, pivot - 1);
        }
        if (pivot >= array->count - 1) {
            break;
        }
        low = pivot + 1;
    }
}
}   // namespace f4m_140a31860

// @f4 0x140a31b60
// BSTArray<HUDExplosiveIndicatorData,BSTArrayHeapAllocator>::CopyTo<HUDExplosiveIndicatorData,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_140a31b70 {
struct HUDExplosiveIndicatorData
{
    HUDExplosiveIndicatorData& operator=(const HUDExplosiveIndicatorData& arOther)
    {
        if (&arOther != this)
        {
            unk00 = arOther.unk00;
            unk04 = arOther.unk04;
            unk08 = arOther.unk08;
        }
        return *this;
    }

    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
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
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x140a31b70
template <>
template <>
bool BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator>::CopyTo<HUDExplosiveIndicatorData, BSTArrayHeapAllocator>(BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(HUDExplosiveIndicatorData)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_140a31b70

// @f4 0x140a31e30
// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager> >,BSTArrayHeapAllocator>::ForEach<<lambda_598f664a146d83291167b7301a9d453b> >   bstarray.h:676
namespace f4m_140a31e40 {
class FilteredElement;
class FilterVisitor;

bool Projectile_Manager_IsProjectileCellAttached(FilteredElement** element);                         // whether the element takes part
uint32_t lambda_e0dea8c4_op_call(FilterVisitor* visitor, FilteredElement** element);  // visits it; returns 1 to go on

// A BSTArray of element pointers.
struct FilteredElementArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

inline FilteredElement** BeginOf(FilteredElementArray* array)
{
    return array->size == 0 ? 0 : static_cast<FilteredElement**>(array->data);
}

inline FilteredElement** EndOf(FilteredElementArray* array)
{
    return array->size == 0 ? 0 : static_cast<FilteredElement**>(array->data) + array->size;
}

// Visits the element when it passes the filter; returns 1 (go on) for one that does not.
inline uint32_t VisitIfKept(FilterVisitor** visitor, FilteredElement** element)
{
    uint32_t result = 1;
    if (Projectile_Manager_IsProjectileCellAttached(element)) {
        result = lambda_e0dea8c4_op_call(*visitor, element);
    }
    return result;
}

// src: reasoned name (one instance of a filtered walk template). Hands each element that passes the filter to the
// visitor until it asks to stop, and returns its last answer (1 when the walk reached the end).
uint32_t BSTArray_ForEach(FilteredElementArray* array, FilterVisitor** visitor)
{
    FilteredElement** it = BeginOf(array);
    FilteredElement** end = EndOf(array);
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = VisitIfKept(visitor, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140a31e40

// @f4 0x140a31fc0
// Projectile::Manager::ForEachProjectile<<lambda_e0dea8c47c70707a7e491184c964368c> >   projectile.h:354
namespace f4m_140a31fd0 {
// src: PC_PDB_2019 (projectile array element type)
class Projectile;
class HandleManager;
class TESObjectREFR;

template <class Object, class Manager>
class BSPointerHandleManagerInterface;

template <class HandleInterface>
class BSPointerHandleSmartPointer {
public:
    TESObjectREFR* const& GetReference() const { return reference; }

private:
    TESObjectREFR* reference;
};

// src: PC_PDB_2019 (iterator type returned by array removal)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}

    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

private:
    T* item;
};

// src: PC_PDB_2019 (collector result type, continuation value inferred from traversal)
enum class ForEachResult { Continue = 1 };

// src: PC_PDB_2019 (projectile array layout and ForEach member)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size)
            first = static_cast<T*>(this->data);
        return BSTArrayIterator<T>(first);
    }

    BSTArrayIterator<T> end()
    {
        return BSTArrayIterator<T>(!size ? nullptr : static_cast<T*>(this->data) + size);
    }

    template <class Functor>
    ForEachResult ForEach(Functor& visit)
    {
        // Q14: Bind the starting iterator to its temporary for the duration of the traversal.
        auto&& current = begin();
        const auto last = end();
        for (; current != last; ++current) {
            const auto result = visit(*current);
            if (result != ForEachResult::Continue)
                return result;
        }
        return ForEachResult::Continue;
    }
};

// src: PC_PDB_2019 (manager base)
template <class T>
struct BSTSingletonSDM {
    uint8_t singletonBasePad;
};

// src: PC_PDB_2019 0x140a30ef0
class ExplosiveIndicatorCollector {
public:
    ForEachResult operator()(TESObjectREFR* const& reference) const throw(); // Q14: The collector has no unwind path.
};

class Projectile {
public:
    class Manager;
};

// src: PC_PDB_2019 (manager fields)
class Projectile::Manager : public BSTSingletonSDM<Projectile::Manager> {
public:
    template <class Functor>
    void ForEachProjectile(
        const Functor& arFunctor, bool abIncludeUnlimited, bool abIncludeLimited, bool abIncludePending);

    typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> > ProjectilePointer;

    static bool IsProjectileCellAttached(const ProjectilePointer& projectile) throw(); // Q14: The attachment check has no unwind path.

private:

    BSTArray<ProjectilePointer> UnlimitedA;
    BSTArray<ProjectilePointer> LimitedA;
    BSTArray<ProjectilePointer> PendingA;
    BSSpinLock ProjectileLock;
};

// src: PC_PDB_2019 0x140a31fd0
template <>
void Projectile::Manager::ForEachProjectile(
    const ExplosiveIndicatorCollector& arFunctor, bool abIncludeUnlimited, bool abIncludeLimited, bool abIncludePending)
{
    BSAutoLock<BSSpinLock> lock(ProjectileLock);

    const auto visitAttached = [&arFunctor](const ProjectilePointer& projectile) throw() {
        if (IsProjectileCellAttached(projectile))
            return arFunctor(projectile.GetReference());
        return ForEachResult::Continue;
    };

    if (abIncludeUnlimited)
        UnlimitedA.ForEach(visitAttached);
    if (abIncludeLimited)
        LimitedA.ForEach(visitAttached);
    if (abIncludePending)
        PendingA.ForEach(visitAttached);
}
}   // namespace f4m_140a31fd0

// @f4 0x140a32160
// LoadedReferenceMap::ForEachRef<<lambda_28899d4a1dd87cda080105e5209b22bb> >   bgsloadedreferencecollection.h:59
namespace f4m_140a32170 {
// LoadedReferenceMap_ForEachRef: adds a_item to the locked list under the list's lock.

struct ReadWriteLock
{
    volatile long writerThread;
    volatile long lockValue;
};

void BSReadWriteLock_LockForRead(ReadWriteLock* a_lock) throw();
void BSReadWriteLock_UnlockRead(ReadWriteLock* a_lock) throw();

struct ScopedLock
{
    explicit ScopedLock(ReadWriteLock* a_lock) throw() : lock(a_lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    ~ScopedLock() throw()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    ReadWriteLock* lock;
};

struct ItemList
{
    void BSTScatterTableBase_ForEachImpl(void** a_item) throw();
};

struct LockedItemList
{
    void LoadedReferenceMap_ForEachRef(void* a_item);

    ReadWriteLock lock;
    unsigned char pad08[8];
    ItemList items;
};

void LockedItemList::LoadedReferenceMap_ForEachRef(void* a_item)
{
    ScopedLock locker(&lock);
    void* item = a_item;
    items.BSTScatterTableBase_ForEachImpl(&item);
}
}   // namespace f4m_140a32170

// @f4 0x140a32430
// QuickSort<HUDExplosiveIndicatorData,<lambda_f3a9d83c3fcc977f7c8c586f248b6a10>,BSTArrayHeapAllocator>   bstarrayalg.inl:99
namespace f4m_140a32440 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_f(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_f(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_f(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_140a32440

// @f4 0x140a333c0
// HUDExplosivesDataModel::`scalar deleting destructor'
namespace f4m_140a333d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDExplosivesDataModel_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDExplosivesDataModel_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDExplosivesDataModel_dtor(apArg1, apArg2);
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
}   // namespace f4m_140a333d0

// @f4 0x142a79f60
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a79f70 {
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
}   // namespace f4m_142a79f70

// @f4 0x142a79f90
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a79fa0 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a79fa0

// @f4 0x142a79fa0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a79fb0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a79fb0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a79fb0

// @f4 0x142a79ff0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a7a000 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a7a000

// @f4 0x142a7a000
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a7a010 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a7a010

// @f4 0x142a7a010
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a7a020 {
typedef void (*ExitCallback)();

void destroy_MaxKeyValue_3();
int atexit_f(ExitCallback callback);

int init_MaxKeyValue_3()
{
    return atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a7a020

// @f4 0x142a7a060
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a7a070 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a7a070

// @f4 0x142a7a070
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a7a080 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a7a080

// @f4 0x142a7a250
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a7a260 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a7a260

// @f4 0x142a7a270
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a7a280 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a7a280

// @f4 0x142a7a290
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a7a2a0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a7a2a0

// @f4 0x142a7a2b0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a7a2c0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a61234;
extern float DAT_145a61238;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a61234 = fBS2HkScaleSC_f;
	DAT_145a61238 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a7a2c0

// @f4 0x142a7a2e0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a7a2f0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a61224;
extern float DAT_145a61228;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a61224 = fHk2BSScaleSC;
	DAT_145a61228 = fHk2BSScaleSC;
}
}   // namespace f4m_142a7a2f0

// @f4 0x142bc8ab0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc8ac0 {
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
void DestroyNiPtrArray_142bc8ac0() {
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
}   // namespace f4m_142bc8ac0

// @f4 0x142bc8b10
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc8b20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc8b20

// @f4 0x142bc8b20
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc8b30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bc8b30

// @f4 0x142bc8b30
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc8b40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc8b40

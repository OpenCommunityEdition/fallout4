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

// @f4 0x140a309b0
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_140a309c0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140a309c0

// @f4 0x140a30a10
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_140a30a20 {
class AllTestItem;

// src: reasoned name. The test asked about each item (virtual slot 4).
class AllTestTesterS4 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Test(AllTestItem* item);  // 04 (reasoned name)
};

// src: reasoned name. A visitor that ANDs the tester's answer for every item into a result flag.
struct AllTestVisitorS4 {
    bool* result;           // 00
    AllTestTesterS4* tester;  // 08
};

// src: reasoned name (one instance of a visitor template). ANDs the tester's answer for a non-null item into the
// result and asks for the next item.
uint32_t lambda_8070c6ed_op_call(AllTestVisitorS4* visitor, void* unused, AllTestItem* item)
{
    if (item) {
        *visitor->result &= visitor->tester->Test(item);
    }
    return 1;
}
}   // namespace f4m_140a30a20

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

// @f4 0x140a31630
// BSTArray<HUDExplosiveIndicatorData,BSTArrayHeapAllocator>::Add<enum ExplosiveIndicatorType,float,float>   bstarray.inl:653
namespace f4m_140a31640 {
struct Object;
struct Elem1_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Elem1_0
{
	unsigned int u0;
	float f4;
	float f8;
};



unsigned int BSTArray_Add(Object* apThis, unsigned int auiArg1, float afArg2, float afArg3)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm38(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm38, v0, 0xc);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_0* v1 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->f4 = afArg2;
	v1->f8 = afArg3;
	v1->u0 = (unsigned int)auiArg1;
	}
	}
	return r0;
}
}   // namespace f4m_140a31640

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

// @f4 0x140a31ce0
// Find<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent> > *,BSTEventSink<BSTValueRequestEvent<Explo   bstarrayalg.h:197
namespace f4m_140a31cf0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a31cf0

// @f4 0x140a31d30
// Find<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent> > *>   bstarrayalg.h:220
namespace f4m_140a31d40 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a31d40

// @f4 0x140a31d80
// Find<BSTEventSink<ExplosiveIndicatorResultEvent> *,ArrayEqualFunctor<BSTEventSink<ExplosiveIndicatorResultEvent> *,BSTEventSink<ExplosiveIndicatorResultEvent> *>,BSTArrayHeapAllocator,BSTEventSink<Exp   bstarrayalg.h:197
namespace f4m_140a31d90 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_3(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a31d90

// @f4 0x140a31dd0
// Find<BSTEventSink<ExplosiveIndicatorResultEvent> *,BSTArrayHeapAllocator,BSTEventSink<ExplosiveIndicatorResultEvent> *>   bstarrayalg.h:220
namespace f4m_140a31de0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_4(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a31de0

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

// @f4 0x140a321a0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent> >,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a321b0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_2(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61250;   // the static object
extern LazyResult* DAT_145a61240;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM(LazyArgument* argument)
{
    if (!DAT_145a61240) {
        DAT_145a61240 = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a61250, argument);
    }
}
}   // namespace f4m_140a321b0

// @f4 0x140a321d0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a321e0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_3(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a612c0;   // the static object
extern LazyResult* DAT_145a61248;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_2(LazyArgument* argument)
{
    if (!DAT_145a61248) {
        DAT_145a61248 = BSTGlobalEvent_EventSource_ctor_3(&DAT_145a612c0, argument);
    }
}
}   // namespace f4m_140a321e0

// @f4 0x140a32200
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<Explos   bstsingleton.h:111
namespace f4m_140a32210 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_2(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61250;   // the static object
extern LazyResult* DAT_145a61240;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM(LazyArgument* argument)
{
    if (!DAT_145a61240) {
        DAT_145a61240 = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a61250, argument);
    }
}
}   // namespace f4m_140a32210

// @f4 0x140a32230
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent> > > >::InitSDM<BSTG   bstsingleton.h:111
namespace f4m_140a32240 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_3(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a612c0;   // the static object
extern LazyResult* DAT_145a61248;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_2(LazyArgument* argument)
{
    if (!DAT_145a61248) {
        DAT_145a61248 = BSTGlobalEvent_EventSource_ctor_3(&DAT_145a612c0, argument);
    }
}
}   // namespace f4m_140a32240

// @f4 0x140a32260
// IsInArray<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent> > *,BSTEventSink<BSTValueRequestEvent<   bstarrayalg.h:305
namespace f4m_140a32270 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_f(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a32270

// @f4 0x140a322c0
// IsInArray<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent> > *>   bstarrayalg.h:310
namespace f4m_140a322d0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_2(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a322d0

// @f4 0x140a32320
// IsInArray<BSTEventSink<ExplosiveIndicatorResultEvent> *,ArrayEqualFunctor<BSTEventSink<ExplosiveIndicatorResultEvent> *,BSTEventSink<ExplosiveIndicatorResultEvent> *>,BSTArrayHeapAllocator,BSTEventSin   bstarrayalg.h:305
namespace f4m_140a32330 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_3(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a32330

// @f4 0x140a32380
// IsInArray<BSTEventSink<ExplosiveIndicatorResultEvent> *,BSTArrayHeapAllocator,BSTEventSink<ExplosiveIndicatorResultEvent> *>   bstarrayalg.h:310
namespace f4m_140a32390 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_4(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a32390

// @f4 0x140a323e0
// BSTGlobalEvent::Notify<ExplosiveIndicatorResultEvent>   bstglobalevent.h:86
namespace f4m_140a323f0 {
struct Manager140a323f0 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a323f0 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a323f0* DAT_145a61248;
extern Source140a323f0* DAT_1458cec18;
extern char DAT_145a612c0[];
Manager140a323f0* BSTGlobalEvent_EventSource_ctor_3(void* storage, void* source);
void BSTEventSource_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify(void* item)
{
    Manager140a323f0* manager = DAT_145a61248;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_3(DAT_145a612c0, DAT_1458cec18->data);
        DAT_145a61248 = manager;
    }
    BSTEventSource_Notify(manager->items, item);
}
}   // namespace f4m_140a323f0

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

// @f4 0x140a32520
// BSTArray<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent> > *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent> > *,BSTArrayHeapAllocato   bstarray.inl:43
namespace f4m_140a32530 {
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
}   // namespace f4m_140a32530

// @f4 0x140a32540
// BSTArray<BSTEventSink<ExplosiveIndicatorResultEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<ExplosiveIndicatorResultEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a32550 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a32550

// @f4 0x140a32560
// BSTArray<HUDExplosiveIndicatorData,BSTArrayHeapAllocator>::BSTArray<HUDExplosiveIndicatorData,BSTArrayHeapAllocator>   bstarray.inl:102
namespace f4m_140a32570 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a32570Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown140a32570Functor& functor, uint32_t count, uint32_t itemSize);

// A 12-byte item: three 32-bit values.
struct Unknown140a32570Item {
    float x;
    float y;
    float z;
};

static const uint32_t kUnknown140a32570ItemSize = 0xc;

// A position in a BSTArray.
template <class T>
class Unknown140a32570Iterator {
public:
    explicit Unknown140a32570Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown140a32570Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140a32570Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of 12-byte items on the heap allocator.
class Unknown140a32570 {
public:
    Unknown140a32570(const Unknown140a32570& other);

    Unknown140a32570Item* Data() const { return static_cast<Unknown140a32570Item*>(allocator.data); }

    Unknown140a32570Iterator<const Unknown140a32570Item> begin() const
    {
        const Unknown140a32570Item* first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown140a32570Iterator<const Unknown140a32570Item>(first);
    }
    Unknown140a32570Iterator<const Unknown140a32570Item> end() const
    {
        const Unknown140a32570Item* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown140a32570Iterator<const Unknown140a32570Item>(last);
    }

    void Reserve(uint32_t count)
    {
        Unknown140a32570Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, kUnknown140a32570ItemSize);
        functor.vtable = DAT_142c496c8;
    }

    void Add(const Unknown140a32570Item& item)
    {
        Unknown140a32570Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, kUnknown140a32570ItemSize);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) Unknown140a32570Item(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies the items of other.
Unknown140a32570::Unknown140a32570(const Unknown140a32570& other)
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    Reserve(other.base.size);
    for (auto& item : other) {
        Add(item);
    }
}
}   // namespace f4m_140a32570

// @f4 0x140a32660
// BSTArray<HUDExplosiveIndicatorData,BSTArrayHeapAllocator>::BSTArray<HUDExplosiveIndicatorData,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a32670 {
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
}   // namespace f4m_140a32670

// @f4 0x140a326e0
// BSTEventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent> >::BSTEventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent> >   bstevent.h:126
namespace f4m_140a326f0 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A326F0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A326F0();
};

// Starts unlocked with empty lists.
LockedLists140A326F0::LockedLists140A326F0() : flag(false)
{
}
}   // namespace f4m_140a326f0

// @f4 0x140a32750
// BSTEventSource<ExplosiveIndicatorResultEvent>::BSTEventSource<ExplosiveIndicatorResultEvent>   bstevent.h:126
namespace f4m_140a32760 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A32760 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A32760();
};

// Starts unlocked with empty lists.
LockedLists140A32760::LockedLists140A32760() : flag(false)
{
}
}   // namespace f4m_140a32760

// @f4 0x140a327c0
// BSTOptional<HUDExplosiveIndicatorDataArray>::BSTOptional<HUDExplosiveIndicatorDataArray>   bstoptional.h:155
namespace f4m_140a327d0 {
// src: reasoned name. An optional value constructed in place, with its flag at +0x18.
struct OptionalInPlaceF18 {
    char value[0x18];  // 00
    bool present;       // 18
};

void BSTArray_ctor_4(OptionalInPlaceF18* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional constructor template). Constructs the value and marks it held.
OptionalInPlaceF18* BSTOptional_ctor(OptionalInPlaceF18* optional)
{
    optional->present = false;
    BSTArray_ctor_4(optional);
    optional->present = true;
    return optional;
}
}   // namespace f4m_140a327d0

// @f4 0x140a328d0
// BSTValueEvent<HUDExplosiveIndicatorDataArray>::BSTValueEvent<HUDExplosiveIndicatorDataArray>   bstvalueevent.h:133
namespace f4m_140a328e0 {
// src: reasoned name. An optional value constructed in place, with its flag at +0x18.
struct OptionalInPlaceF18 {
    char value[0x18];  // 00
    bool present;       // 18
};

void BSTArray_ctor_4(OptionalInPlaceF18* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional constructor template). Constructs the value and marks it held.
OptionalInPlaceF18* BSTValueEvent_ctor(OptionalInPlaceF18* optional)
{
    optional->present = false;
    BSTArray_ctor_4(optional);
    optional->present = true;
    return optional;
}
}   // namespace f4m_140a328e0

// @f4 0x140a32900
// BSTValueEventSource<ExplosiveIndicatorResultEvent>::BSTValueEventSource<ExplosiveIndicatorResultEvent>   bstvalueevent.h:323
namespace f4m_140a32910 {
extern "C" void* DAT_142d15980[];
extern "C" uint8_t* DAT_145a61240;
extern "C" uint8_t* DAT_1458cec18;
extern "C" uint8_t DAT_145a61250[];
extern "C" uint8_t* BSTGlobalEvent_EventSource_ctor_2(void* guard, uint8_t* arg);
extern "C" void BSTEventSource_RegisterSink_2(void* mgrPlus10, void* self);
extern "C" void BSTValueEventSource_BroadcastEvent(void* self);

struct LockFields_140a32910 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    LockFields_140a32910() : owningThread(0), lockCount(0) {}
};

struct PadBase_140a32910 {
    uint8_t pad00[0x18];
    uint8_t flag;
    PadBase_140a32910() { flag = 0; }
};

struct EventSink_140a32910 {
    void* vtbl;
    EventSink_140a32910() { vtbl = DAT_142d15980; }
};

struct EventSource_140a32910 : EventSink_140a32910, PadBase_140a32910 {
    uint8_t pad_mid[0x7];
    LockFields_140a32910 lock;
    EventSource_140a32910();
};

// Constructs the 7_BSTValueEventSource_VExplosiveIndicatorResultE value event source and registers it with its manager.
// src: reasoned name
EventSource_140a32910::EventSource_140a32910()
{
    if (!DAT_145a61240) {
        DAT_145a61240 = BSTGlobalEvent_EventSource_ctor_2(DAT_145a61250, DAT_1458cec18 + 0x10);
    }
    BSTEventSource_RegisterSink_2(DAT_145a61240 + 0x10, this);
    BSTValueEventSource_BroadcastEvent(this);
}
}   // namespace f4m_140a32910

// @f4 0x140a32ad0
// ExplosiveIndicatorResultEvent::ExplosiveIndicatorResultEvent   hudevents.h:523
namespace f4m_140a32ae0 {
// src: reasoned name. An optional value constructed in place, with its flag at +0x18.
struct OptionalInPlaceF18 {
    char value[0x18];  // 00
    bool present;       // 18
};

void BSTArray_ctor_4(OptionalInPlaceF18* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional constructor template). Constructs the value and marks it held.
OptionalInPlaceF18* ExplosiveIndicatorResultEvent_ctor(OptionalInPlaceF18* optional)
{
    optional->present = false;
    BSTArray_ctor_4(optional);
    optional->present = true;
    return optional;
}
}   // namespace f4m_140a32ae0

// @f4 0x140a32b20
// HUDExplosiveIndicatorDataArray::HUDExplosiveIndicatorDataArray
namespace f4m_140a32b30 {
void BSTArray_ctor_4(void* apThis);

void* HUDExplosiveIndicatorDataArray_ctor(void* apThis)
{
	BSTArray_ctor_4(apThis);
	return apThis;
}
}   // namespace f4m_140a32b30

// @f4 0x140a32b40
// HUDExplosiveIndicatorDataArray::HUDExplosiveIndicatorDataArray
namespace f4m_140a32b50 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* HUDExplosiveIndicatorDataArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a32b50

// @f4 0x140a32b60
// BSTArray<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent> > *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent> > *,BSTArrayHeapAllocat   bstarray.inl:155
namespace f4m_140a32b70 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTArray_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140a32b70

// @f4 0x140a32ba0
// BSTArray<BSTEventSink<ExplosiveIndicatorResultEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<ExplosiveIndicatorResultEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a32bb0 {
struct BSTEventSinkExplosiveIndicatorResultEvent;  // BSTEventSink<ExplosiveIndicatorResultEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ExplosiveIndicatorResultEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkExplosiveIndicatorResultEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkExplosiveIndicatorResultEventPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a32bb0

// @f4 0x140a32be0
// BSTArray<HUDExplosiveIndicatorData,BSTArrayHeapAllocator>::~BSTArray<HUDExplosiveIndicatorData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a32bf0 {
struct HUDExplosiveIndicatorData;  // HUDExplosiveIndicatorData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator>
struct HUDExplosiveIndicatorDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void HUDExplosiveIndicatorDataArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a32bf0

// @f4 0x140a32c80
// BSTEventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent> >::~BSTEventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent> >
namespace f4m_140a32c90 {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a32c90

// @f4 0x140a32d20
// BSTEventSource<ExplosiveIndicatorResultEvent>::~BSTEventSource<ExplosiveIndicatorResultEvent>
namespace f4m_140a32d30 {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_dtor_2();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_dtor_2()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a32d30

// @f4 0x140a32dc0
// BSTOptional<HUDExplosiveIndicatorDataArray>::~BSTOptional<HUDExplosiveIndicatorDataArray>   bstoptional.h:178
namespace f4m_140a32dd0 {
void BSTArrayBase_dtor(BSTArrayBase* base);                // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator's destructor

// A BSTArray on the engine heap (one instance of the template; items are trivially destructible).
struct PlainHeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name. An optional BSTArray: the array and whether there is one.
struct OptionalHeapArray {
    PlainHeapArray array;  // 00
    bool present;          // 18
};

// src: reasoned name (one instance of an optional reset template). Destroys the held array (freeing its block)
// and clears the flag.
void BSTOptional_dtor(OptionalHeapArray* optional)
{
    if (optional->present) {
        if (optional->array.data) {
            optional->array.Deallocate();
            optional->array.size = 0;
        }
        BSTArrayBase_dtor(&optional->array);
        BSTArrayHeapAllocator_dtor(&optional->array);
        optional->present = false;
    }
}
}   // namespace f4m_140a32dd0

// @f4 0x140a32e60
// BSTValueEvent<HUDExplosiveIndicatorDataArray>::~BSTValueEvent<HUDExplosiveIndicatorDataArray>
namespace f4m_140a32e70 {
void BSTArrayBase_dtor(BSTArrayBase* base);                // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator's destructor

// A BSTArray on the engine heap (one instance of the template; items are trivially destructible).
struct PlainHeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name. An optional BSTArray: the array and whether there is one.
struct OptionalHeapArray {
    PlainHeapArray array;  // 00
    bool present;          // 18
};

// src: reasoned name (one instance of an optional reset template). Destroys the held array (freeing its block)
// and clears the flag.
void BSTValueEvent_dtor(OptionalHeapArray* optional)
{
    if (optional->present) {
        if (optional->array.data) {
            optional->array.Deallocate();
            optional->array.size = 0;
        }
        BSTArrayBase_dtor(&optional->array);
        BSTArrayHeapAllocator_dtor(&optional->array);
        optional->present = false;
    }
}
}   // namespace f4m_140a32e70

// @f4 0x140a32f20
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent> >::~EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent> >
namespace f4m_140a32f30 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a61240;

struct EventSource140a32f30 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a32f30::BSTGlobalEvent_EventSource_dtor()
{
    BSTEventSource_dtor(source);
    vftable = DAT_142c4b900;
    DAT_145a61240 = NULL;
}
}   // namespace f4m_140a32f30

// @f4 0x140a32f50
// BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>::~EventSource<ExplosiveIndicatorResultEvent>
namespace f4m_140a32f60 {
struct RegisteredObject140a32f60 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor_2(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a61248;

void BSTGlobalEvent_EventSource_dtor_2(RegisteredObject140a32f60* self)
{
    BSTEventSource_dtor_2(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a61248 = nullptr;
}
}   // namespace f4m_140a32f60

// @f4 0x140a32f80
// ExplosiveIndicatorResultEvent::~ExplosiveIndicatorResultEvent
namespace f4m_140a32f90 {
void BSTArrayBase_dtor(BSTArrayBase* base);                // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator's destructor

// A BSTArray on the engine heap (one instance of the template; items are trivially destructible).
struct PlainHeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name. An optional BSTArray: the array and whether there is one.
struct OptionalHeapArray {
    PlainHeapArray array;  // 00
    bool present;          // 18
};

// src: reasoned name (one instance of an optional reset template). Destroys the held array (freeing its block)
// and clears the flag.
void ExplosiveIndicatorResultEvent_dtor(OptionalHeapArray* optional)
{
    if (optional->present) {
        if (optional->array.data) {
            optional->array.Deallocate();
            optional->array.size = 0;
        }
        BSTArrayBase_dtor(&optional->array);
        BSTArrayHeapAllocator_dtor(&optional->array);
        optional->present = false;
    }
}
}   // namespace f4m_140a32f90

// @f4 0x140a32fc0
// HUDExplosiveIndicatorDataArray::~HUDExplosiveIndicatorDataArray
namespace f4m_140a32fd0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void HUDExplosiveIndicatorDataArray_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140a32fd0

// @f4 0x140a331b0
// BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent> >::`scalar deleting destructor'
namespace f4m_140a331c0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d15968[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTEventSink_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142d15968;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140a331c0

// @f4 0x140a33200
// BSTValueEventSource<ExplosiveIndicatorResultEvent>::`scalar deleting destructor'
namespace f4m_140a33210 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTValueEventSource_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTValueEventSource_dtor(apArg1, apArg2);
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
}   // namespace f4m_140a33210

// @f4 0x140a33260
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent> >::`scalar deleting destructor'
namespace f4m_140a33270 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

class BSTGlobalEvent
{
public:
    struct KillSDMEvent;
};

// Receiver of events of one type.
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

// The event source's sink and request bookkeeping (0x10 onwards).
struct EventSourceData
{
    uint8_t data[0x60];
};

void BSTEventSource_dtor(EventSourceData* data);

// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>: a global singleton that is
// torn down when the singleton manager is killed.
class ExplosiveIndicatorEventSource : public BSTEventSink<BSTGlobalEvent::KillSDMEvent>
{
public:
    ExplosiveIndicatorEventSource* BSTGlobalEvent_EventSource_scalar_deleting_destructor(uint32_t flags);

    uint64_t unk08;
    EventSourceData source;  // 0x10
};

extern ExplosiveIndicatorEventSource* DAT_145a61240;

// Deleting destructor: destroys the source, then the sink base, clears the singleton, and frees the object when asked to.
ExplosiveIndicatorEventSource* ExplosiveIndicatorEventSource::BSTGlobalEvent_EventSource_scalar_deleting_destructor(uint32_t flags)
{
    BSTEventSource_dtor(&source);
    this->BSTEventSink<BSTGlobalEvent::KillSDMEvent>::~BSTEventSink();
    DAT_145a61240 = 0;
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_140a33270

// @f4 0x140a332d0
// BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>::`scalar deleting destructor'
namespace f4m_140a332e0 {
extern void* DAT_145a61248;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_2(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfExplosiveIndicatorResultEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfExplosiveIndicatorResultEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor_2(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a61248 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a332e0

// @f4 0x140a33340
// HUDExplosiveIndicatorDataArray::`scalar deleting destructor'
namespace f4m_140a33350 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* HUDExplosiveIndicatorDataArray_scalar_deleting_destructor(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140a33350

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

// @f4 0x140a33420
// BSTArray<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent> > *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a33430 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_2(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a33430

// @f4 0x140a33480
// BSTArray<BSTEventSink<ExplosiveIndicatorResultEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a33490 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_3(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a33490

// @f4 0x140a334e0
// BSTArray<HUDExplosiveIndicatorData,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a334f0 {
// HUDExplosiveIndicatorData
struct HUDExplosiveIndicatorData {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
};

// BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator>
struct HUDExplosiveIndicatorDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const HUDExplosiveIndicatorData& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t HUDExplosiveIndicatorDataArray::Add(const HUDExplosiveIndicatorData& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(HUDExplosiveIndicatorData));
    if (index != (uint32_t)-1) {
        new (&static_cast<HUDExplosiveIndicatorData*>(data)[index]) HUDExplosiveIndicatorData(item);
    }
    return index;
}
}   // namespace f4m_140a334f0

// @f4 0x140a33560
// BSTArray<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent> > *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a33570 {
struct BSTEventSinkBSTValueRequestEventExplosiveIndicatorResultEvent;  // BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventExplosiveIndicatorResultEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventExplosiveIndicatorResultEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventExplosiveIndicatorResultEvent*));
}
}   // namespace f4m_140a33570

// @f4 0x140a335a0
// BSTArray<BSTEventSink<ExplosiveIndicatorResultEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a335b0 {
struct BSTEventSinkExplosiveIndicatorResultEvent;  // BSTEventSink<ExplosiveIndicatorResultEvent>

// BSTArray<BSTEventSink<ExplosiveIndicatorResultEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkExplosiveIndicatorResultEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkExplosiveIndicatorResultEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkExplosiveIndicatorResultEvent*));
}
}   // namespace f4m_140a335b0

// @f4 0x140a335e0
// BSTArray<HUDExplosiveIndicatorData,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a335f0 {
// A BSTArray of 0xc-byte items on the engine heap (allocator at +0, count at +0x10).
struct HeapArrayC : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0xc-byte item through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized(HeapArrayC* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0xc);
}
}   // namespace f4m_140a335f0

// @f4 0x140a33620
// BSTValueEventSource<ExplosiveIndicatorResultEvent>::BroadcastEvent   bstvalueevent.h:412
namespace f4m_140a33630 {
extern __int64 DAT_1458cec18;
extern __int64 DAT_145a61248;
extern unsigned char DAT_145a612c0[];
void BSSpinLock_Lock(__int64, int);
void BSTArray_ctor_4(__int64, __int64);
__int64 BSTGlobalEvent_EventSource_ctor_3(__int64, __int64);
void BSTEventSource_Notify(__int64, __int64);
void BSTArrayBase_dtor(__int64);
void BSTArrayHeapAllocator_Deallocate(__int64);
void BSTArrayHeapAllocator_dtor(__int64);

void BSTValueEventSource_BroadcastEvent(__int64 obj)
{
    struct Locals {
        __int64 first;
        __int64 second;
        int third;
        int fourth;
        unsigned char fifth;
        char sixth;
        char seventh;
        char eighth;
        int ninth;
        __int64 tenth;
        __int64 eleventh;
        int twelfth;
        int item13;
        unsigned char item14;
        char item15;
        char item16;
        char item17;
        int item18;
    } locals;
    __int64 ptr;
    __int64 value;
    __int64 value2;
    __int64 value3;
    __int64 value4;
    __int64 value5;
    unsigned int value6;
    ptr = obj + 40;
    BSSpinLock_Lock(ptr, 0);
    if (*(unsigned char*)((char*)obj + 0x20) != 0) {
        value = obj + 8;
        value2 = (__int64)&locals;
        locals.fifth = (unsigned char)0;
        BSTArray_ctor_4(value2, value);
        value3 = DAT_145a61248;
        locals.fifth = 1;
        if (value3 == 0) {
            value3 = BSTGlobalEvent_EventSource_ctor_3((__int64)DAT_145a612c0, DAT_1458cec18 + 16);
            DAT_145a61248 = value3;
        }
        BSTEventSource_Notify(value3 + 16, (__int64)&locals);
        if (locals.fifth == (unsigned char)0) goto done;
        if (locals.first != 0) {
            BSTArrayHeapAllocator_Deallocate((__int64)&locals);
            locals.third = (unsigned int)0;
        }
        BSTArrayBase_dtor((__int64)&locals.third);
        value4 = (__int64)&locals;
    } else {
        value5 = DAT_145a61248;
        locals.item14 = (unsigned char)0;
        if (value5 == 0) {
            value5 = BSTGlobalEvent_EventSource_ctor_3((__int64)DAT_145a612c0, DAT_1458cec18 + 16);
            DAT_145a61248 = value5;
        }
        BSTEventSource_Notify(value5 + 16, (__int64)&locals.tenth);
        if (locals.item14 == (unsigned char)0) goto done;
        if (locals.tenth != 0) {
            BSTArrayHeapAllocator_Deallocate((__int64)&locals.tenth);
            locals.twelfth = (unsigned int)0;
        }
        BSTArrayBase_dtor((__int64)&locals.twelfth);
        value4 = (__int64)&locals.tenth;
    }
    BSTArrayHeapAllocator_dtor(value4);
    done:
    if (ptr != 0) {
        value6 = *(int*)((char*)ptr + 4);
        if (value6 + -1 == 0) {
            *(int*)ptr = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)((char*)ptr + 4), (long)0, (long)(int)value6);
            return;
        }
        _InterlockedDecrement((long*)((char*)ptr + 4));
    }
}
}   // namespace f4m_140a33630

// @f4 0x140a33780
// BSTArray<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent> > *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a33790 {
struct BSTEventSinkBSTValueRequestEventExplosiveIndicatorResultEvent;  // BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventExplosiveIndicatorResultEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventExplosiveIndicatorResultEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a33790

// @f4 0x140a337b0
// BSTArray<BSTEventSink<ExplosiveIndicatorResultEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a337c0 {
struct BSTEventSinkExplosiveIndicatorResultEvent;  // BSTEventSink<ExplosiveIndicatorResultEvent>

// BSTArray<BSTEventSink<ExplosiveIndicatorResultEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkExplosiveIndicatorResultEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkExplosiveIndicatorResultEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a337c0

// @f4 0x140a337e0
// BSTArray<HUDExplosiveIndicatorData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a337f0 {
struct HUDExplosiveIndicatorData;  // HUDExplosiveIndicatorData

// BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator>
struct HUDExplosiveIndicatorDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void HUDExplosiveIndicatorDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a337f0

// @f4 0x140a33810
// BSTOptional<HUDExplosiveIndicatorDataArray>::ClearValue   bstoptional.h:187
namespace f4m_140a33820 {
void BSTArrayBase_dtor(BSTArrayBase* base);                // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator's destructor

// A BSTArray on the engine heap (one instance of the template; items are trivially destructible).
struct PlainHeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name. An optional BSTArray: the array and whether there is one.
struct OptionalHeapArray {
    PlainHeapArray array;  // 00
    bool present;          // 18
};

// src: reasoned name (one instance of an optional reset template). Destroys the held array (freeing its block)
// and clears the flag.
void BSTOptional_ClearValue(OptionalHeapArray* optional)
{
    if (optional->present) {
        if (optional->array.data) {
            optional->array.Deallocate();
            optional->array.size = 0;
        }
        BSTArrayBase_dtor(&optional->array);
        BSTArrayHeapAllocator_dtor(&optional->array);
        optional->present = false;
    }
}
}   // namespace f4m_140a33820

// @f4 0x140a33920
// BSTOptional<HUDExplosiveIndicatorDataArray>::Create   bstoptional.h:348
namespace f4m_140a33930 {
// src: reasoned name. An optional value constructed in place, with its flag at +0x18.
struct OptionalPlacedF18 {
    char value[0x18];  // 00
    bool present;       // 18
};

void BSTArray_ctor_4(OptionalPlacedF18* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional emplace template, written out). Constructs the value in place
// (the placement new skips a null target) and marks it held.
void BSTOptional_Create(OptionalPlacedF18* optional)
{
    if (optional) {
        BSTArray_ctor_4(optional);
    }
    optional->present = true;
}
}   // namespace f4m_140a33930

// @f4 0x140a339a0
// BSTOptional<HUDExplosiveIndicatorDataArray>::DestructValue   bstoptional.h:368
namespace f4m_140a339b0 {
// A BSTArray on the engine heap (items need no destructor).
struct PlainHeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name. An optional BSTArray: the array and whether there is one (+0x18).
struct OptionalPlainHeapArray {
    PlainHeapArray array;  // 00
    bool present;          // 18
};

void BSTArrayBase_dtor(BSTArrayBase* base);                  // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator's destructor

// src: reasoned name (one instance of an optional's destructor, written out as a free function). Frees the
// array's block, runs its base destructors and marks the optional empty.
void BSTOptional_DestructValue(OptionalPlainHeapArray* optional)
{
    PlainHeapArray* array = &optional->array;
    if (array->data) {
        array->Deallocate();
        array->size = 0;
    }
    BSTArrayBase_dtor(array);
    BSTArrayHeapAllocator_dtor(array);
    optional->present = false;
}
}   // namespace f4m_140a339b0

// @f4 0x140a339e0
// BSTArray<HUDExplosiveIndicatorData,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140a339f0 {
// A BSTArray on the engine heap, seen as its allocator and base parts.
struct HeapArrayParts {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSTArray<T>::reserve, one instance of the template). Makes room for count items of 0xc bytes
// through a temporary heap-allocator functor.
void BSTArray_InitialReserve(HeapArrayParts* array, uint32_t count)
{
    BSTArrayBase_InitialReserve(&array->base, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array->allocator), count, 0xc);
}
}   // namespace f4m_140a339f0

// @f4 0x140a33a20
// BSTOptional<HUDExplosiveIndicatorDataArray>::IsEqualValue   bstoptional.h:306
namespace f4m_140a33a30 {
// src: reasoned name. What the check fills in (unused here).
struct CheckScratch {
    void* value;  // 00
};

// src: reasoned name. A checker enabled by the flag at +0x18.
struct EnabledChecker {
    char unk00[0x18];
    bool enabled;  // 18
};

bool CompareArrays(void* subject, EnabledChecker* checker, CheckScratch* scratch);  // the check

// src: reasoned name (one instance of a template). Whether the checker is enabled and the subject passes its check.
bool BSTOptional_IsEqualValue(EnabledChecker* checker, void* subject)
{
    if (checker->enabled) {
        CheckScratch scratch;
        if (CompareArrays(subject, checker, &scratch)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140a33a30

// @f4 0x140a33a50
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent> >,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a33a60 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145a61240;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTSingletonSDM_KillSDM() {
    if (DAT_145a61240) {
        DAT_145a61240->Destroy(false);
        DAT_145a61240 = nullptr;
    }
}
}   // namespace f4m_140a33a60

// @f4 0x140a33a80
// BSTSingletonSDM<BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a33a90 {
// BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceExplosiveIndicatorResultEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceExplosiveIndicatorResultEvent();
};

extern BSTGlobalEvent_EventSourceExplosiveIndicatorResultEvent* g_145a61248;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceExplosiveIndicatorResultEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceExplosiveIndicatorResultEventSingleton::KillSDM()
{
    if (g_145a61248) {
        g_145a61248->~BSTGlobalEvent_EventSourceExplosiveIndicatorResultEvent();
        g_145a61248 = nullptr;
    }
}
}   // namespace f4m_140a33a90

// @f4 0x140a33ab0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<Explos   bstsingleton.h:128
namespace f4m_140a33ac0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventExplosiveIndicatorResultEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventExplosiveIndicatorResultEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventExplosiveIndicatorResultEvent* g_145a61240;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventExplosiveIndicatorResultEventSingleton {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventExplosiveIndicatorResultEventSingleton::KillSDM()
{
    if (g_145a61240) {
        g_145a61240->~BSTGlobalEvent_EventSourceBSTValueRequestEventExplosiveIndicatorResultEvent();
        g_145a61240 = nullptr;
    }
}
}   // namespace f4m_140a33ac0

// @f4 0x140a33ae0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140a33af0 {
// BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceExplosiveIndicatorResultEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceExplosiveIndicatorResultEvent();
};

extern BSTGlobalEvent_EventSourceExplosiveIndicatorResultEvent* g_145a61248;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>>>>
struct BSTGlobalEvent_EventSourceExplosiveIndicatorResultEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceExplosiveIndicatorResultEventSDMBase::KillSDM()
{
    if (g_145a61248) {
        g_145a61248->~BSTGlobalEvent_EventSourceExplosiveIndicatorResultEvent();
        g_145a61248 = nullptr;
    }
}
}   // namespace f4m_140a33af0

// @f4 0x140a33b10
// BSTArray<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent> > *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a33b20 {
struct BSTEventSinkBSTValueRequestEventExplosiveIndicatorResultEvent;  // BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventExplosiveIndicatorResultEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventExplosiveIndicatorResultEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventExplosiveIndicatorResultEvent*));
}
}   // namespace f4m_140a33b20

// @f4 0x140a33b40
// BSTArray<BSTEventSink<ExplosiveIndicatorResultEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a33b50 {
struct BSTEventSinkExplosiveIndicatorResultEvent;  // BSTEventSink<ExplosiveIndicatorResultEvent>

// BSTArray<BSTEventSink<ExplosiveIndicatorResultEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkExplosiveIndicatorResultEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkExplosiveIndicatorResultEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkExplosiveIndicatorResultEvent*));
}
}   // namespace f4m_140a33b50

// @f4 0x140a33b70
// BSTEventSource<ExplosiveIndicatorResultEvent>::Notify   bstevent.h:207
namespace f4m_140a33b80 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a33b80Functor {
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
        Unknown140a33b80Functor functor;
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

class UnknownEvent140a33b80;
class Unknown140a33b80;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a33b80 {
public:
    virtual ~UnknownSink140a33b80();
    virtual int ProcessEvent(const UnknownEvent140a33b80* event, Unknown140a33b80* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a33b80 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a33b80*> sinks;
    BSTArray<UnknownSink140a33b80*> pendingRegisters;
    BSTArray<UnknownSink140a33b80*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140a33b80* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a33b80::BSTEventSource_Notify(const UnknownEvent140a33b80* event)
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
}   // namespace f4m_140a33b80

// @f4 0x140a33fa0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent> >::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a33fb0 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class ExplosiveIndicatorResultEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent > >* g_145a61240;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent > >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink(this);
    if (g_145a61240) {
        g_145a61240->~EventSource();
        g_145a61240 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a33fb0

// @f4 0x140a33fe0
// BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a33ff0 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class ExplosiveIndicatorResultEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent >* g_145a61248;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink(this);
    if (g_145a61248) {
        g_145a61248->~EventSource();
        g_145a61248 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a33ff0

// @f4 0x140a34080
// BSTValueEventSource<ExplosiveIndicatorResultEvent>::QHasValue   bstvalueevent.h:385
namespace f4m_140a34090 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name); // lock

// Holds a spin lock until released.
struct Locker_140a34090
{
    Locker_140a34090(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, NULL); }
    void Release()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Owner_140a34090
{
    bool BSTValueEventSource_QHasValue();

    uint8_t    unk00[0x20];
    bool       flag; // 0x20
    uint8_t    pad21[7];
    BSSpinLock lock; // 0x28
};

// Reads the flag under the lock.
bool Owner_140a34090::BSTValueEventSource_QHasValue()
{
    Locker_140a34090 locker(&lock);
    bool result = flag;
    locker.Release();
    return result;
}
}   // namespace f4m_140a34090

// @f4 0x140a34180
// BSTEventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent> >::RegisterSink   bstevent.h:131
namespace f4m_140a34190 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink_2(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_140a34190

// @f4 0x140a34330
// BSTArray<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent> > *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a34340 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a34340

// @f4 0x140a34390
// BSTArray<BSTEventSink<ExplosiveIndicatorResultEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a343a0 {
void BSTArray_RemoveFast_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a343a0

// @f4 0x140a343f0
// BSTArray<HUDExplosiveIndicatorData,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140a34400 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 12);
}
}   // namespace f4m_140a34400

// @f4 0x140a34430
// BSTArray<HUDExplosiveIndicatorData,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140a34440 {
extern "C" {
bool __fastcall BSTArrayHeapAllocator_Allocate(void* alloc, uint32_t newCap, uint32_t elemSize);
bool __fastcall BSTArrayHeapAllocator_Reallocate(void* alloc, uint32_t newCap, uint32_t oldSize, uint32_t a4, uint32_t a5, uint32_t elemSize);
}

struct Elem_140a34440 {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    Elem_140a34440() : a(0), b(0), c(0) {}
};

struct Arr_140a34440 : public BSTArrayHeapAllocator {
    uint32_t uiSize;

    __forceinline void ConstructRange(uint32_t start, uint32_t count) {
        Elem_140a34440* p = reinterpret_cast<Elem_140a34440*>(data) + start;
        for (uint32_t i = 0; i < count; ++i) {
            new (p) Elem_140a34440();
            ++p;
        }
    }

    bool SetSize(uint32_t auiNewSize);
};

// Resizes the BSTArray to auiNewSize elements, growing storage and default-initializing new entries.
// src: PC_PDB_2019 0x140a34440
bool Arr_140a34440::SetSize(uint32_t auiNewSize) {
    bool bResult = true;
    if (auiNewSize == 0) {
        if (reinterpret_cast<Elem_140a34440*>(data)) {
            uiSize = 0;
        }
    } else if (auiNewSize == uiSize) {
        bResult = true;
    } else {
        if (auiNewSize > capacity) {
            if (capacity == 0) {
                bResult = BSTArrayHeapAllocator_Allocate(this, auiNewSize, sizeof(Elem_140a34440));
            } else {
                bResult = BSTArrayHeapAllocator_Reallocate(this, auiNewSize, uiSize, 0, 0, sizeof(Elem_140a34440));
            }
            if (bResult) {
                ConstructRange(uiSize, auiNewSize - uiSize);
            }
        } else if (auiNewSize >= uiSize) {
            ConstructRange(uiSize, auiNewSize - uiSize);
        }
    }
    if (bResult) {
        uiSize = auiNewSize;
    }
    return bResult;
}
}   // namespace f4m_140a34440

// @f4 0x140a34520
// BSTOptional<HUDExplosiveIndicatorDataArray>::SetValue   bstoptional.h:242
namespace f4m_140a34530 {
// src: reasoned name. An optional value (0x18 bytes) with its flag at +0x18.
struct ExchangedOptional {
    char value[0x18];  // 00
    bool present;      // 18
};

void BSTArray_CopyTo(void* target, ExchangedOptional* optional);  // copies the held value out
void BSTArray_ctor_4(ExchangedOptional* optional, void* source);  // constructs the value from the source

// src: reasoned name (one instance of a template). When a value is held, copies it out to the target; otherwise
// constructs it from the target and marks it held.
void BSTOptional_SetValue(ExchangedOptional* optional, void* other)
{
    if (optional->present) {
        BSTArray_CopyTo(other, optional);
    } else {
        BSTArray_ctor_4(optional, other);
        optional->present = true;
    }
}
}   // namespace f4m_140a34530

// @f4 0x140a345f0
// BSTValueEventSource<ExplosiveIndicatorResultEvent>::SetValueIfDifferent   bstvalueevent.h:353
namespace f4m_140a34600 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object whose value at +8 is guarded by the lock at +0x28.
struct LockedValueOwner28 {
    void* vtable;          // 00
    char value[0x20];      // 08
    BSSpinLock lock;       // 28
};

bool BSTOptional_SetValueIfDifferent(void* value, const void* newValue) throw();  // stores the value; whether it changed
void BSTValueEventSource_BroadcastEvent(LockedValueOwner28* owner) throw();          // tells the owner's listeners

// src: reasoned name (one instance of a template). Under the lock, stores the value and, when it changed, tells
// the listeners; returns whether it changed.
bool BSTValueEventSource_SetValueIfDifferent(LockedValueOwner28* owner, const void* newValue)
{
    BSAutoSpinLock locker(&owner->lock);
    bool changed = BSTOptional_SetValueIfDifferent(owner->value, newValue);
    if (changed) {
        BSTValueEventSource_BroadcastEvent(owner);
    }
    return changed;
}
}   // namespace f4m_140a34600

// @f4 0x140a34680
// BSTArray<HUDExplosiveIndicatorData,BSTArrayHeapAllocator>::Swap   bstarray.inl:1300
namespace f4m_140a34690 {
// src: reasoned name. One 0xc-byte item of the array.
struct SwappedItemC {
    char unk[0xc];
};

// src: reasoned name. The array's block of 0xc-byte items.
struct SwappedItemArrayC {
    SwappedItemC* items;  // 00
};

void BSTArrayInternal_SwapElements(void* first, void* second, void* scratch, uint32_t size);  // swaps two blocks of the size

// src: reasoned name (one instance of a swap template). Swaps the items at the two indices through a scratch item.
void BSTArray_Swap(SwappedItemArrayC* array, uint32_t first, uint32_t second)
{
    SwappedItemC scratch;
    BSTArrayInternal_SwapElements(&array->items[first], &array->items[second], &scratch, sizeof(SwappedItemC));
}
}   // namespace f4m_140a34690

// @f4 0x140a346c0
// BSTArrayInternal::SwapItems<HUDExplosiveIndicatorData,12>::Swap   bstarray.inl:1231
namespace f4m_140a346d0 {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void BSTArrayInternal_SwapElements(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void BSTArrayInternal_SwapItems_Swap(Arg* a, Arg* b)
{
    Scratch scratch;
    BSTArrayInternal_SwapElements(a, b, &scratch, 12);
}
}   // namespace f4m_140a346d0

// @f4 0x140a346e0
// BSTEventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent> >::UnregisterSink   bstevent.h:166
namespace f4m_140a346f0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_UnregisterSink_2(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_2(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a346f0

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

// @f4 0x142a7a020
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a7a030 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a7a030

// @f4 0x142a7a040
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a7a050 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a7a050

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

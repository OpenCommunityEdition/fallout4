#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140227020
// BGSTypedFormValuePair::ForEachPair<<lambda_6ce5cb09dd1a0b48004079e4ef2cf62c> >   tesform.h:1571
namespace f4m_140227030 {
struct TESForm;

struct ItemCount {
    TESForm* item;
    uint32_t count;
};

struct ItemCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    ItemCount* begin() const
    {
        ItemCount* first = 0;
        if (size)
            first = static_cast<ItemCount*>(data);
        return first;
    }
    ItemCount* end() const
    {
        ItemCount* last = 0;
        if (size)
            last = static_cast<ItemCount*>(data) + size;
        return last;
    }
};

struct ItemAdder {
    void* unk00;

    int lambda_0c7c8bb8_op_call(TESForm* item, uint32_t count);
    void BGSTypedFormValuePair_ForEachPair(const ItemCountArray* items);
};

// Passes every item/count pair of the list on, stopping at the first one that fails.
void ItemAdder::BGSTypedFormValuePair_ForEachPair(const ItemCountArray* items)
{
    if (items) {
        for (const ItemCount& entry : *items) {
            if (!lambda_0c7c8bb8_op_call(entry.item, entry.count))
                break;
        }
    }
}
}   // namespace f4m_140227030

// @f4 0x140227090
// BGSTypedFormValuePair::ForEachPair<<lambda_c8d4f21bd0f0d48425398a8baf0d9308> >   tesform.h:1571
namespace f4m_1402270a0 {
struct Target;
struct Entry {
    void* key;
    int32_t value;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

struct Source {
    EntryArray entries;
};

uint32_t lambda_c8d4f21b_op_call(Target* target, void* key, int32_t value);

// Passes each entry of the source to the target until one is refused.
void BGSTypedFormValuePair_ForEachPair_2(Target* target, Source* source)
{
    if (source) {
        for (Entry& entry : source->entries) {
            if (!lambda_c8d4f21b_op_call(target, entry.key, entry.value))
                break;
        }
    }
}
}   // namespace f4m_1402270a0

// @f4 0x140227100
// BGSTypedFormValuePair::ForEachPair<<lambda_ecc49ca65bc9bd9ec2d63ae357c96edf> >   tesform.h:1571
namespace f4m_140227110 {
class TESForm;

template <class T> class BSScrapArray;
template <class T1, class T2>
struct BSTTuple
{
    T1 first;    // 0x00
    T2 second;   // 0x08
};

namespace Workshop
{
    template <class T>
    void AggregateItemAndCount(BSScrapArray<BSTTuple<T*, unsigned int>>& arArray, T* pItem, unsigned int uiCount);
}

typedef BSTTuple<TESForm*, unsigned int> SharedValPair;

struct PairArray
{
    void* data;              // 0x00
    unsigned int capacity;   // 0x08
    char m_pad00c[4];
    unsigned int size;       // 0x10
};

struct Lambda
{
    BSScrapArray<BSTTuple<TESForm*, unsigned int>>* m_pArray;   // 0x00
};

struct PairRange
{
    SharedValPair* m_pBegin;   // 0x00
    SharedValPair* m_pEnd;     // 0x08
};

inline PairRange GetPairRange(PairArray const* apPairs)
{
    PairRange kRange;
    kRange.m_pEnd = NULL;
    kRange.m_pBegin = NULL;
    if (apPairs->size != 0)
    {
        kRange.m_pBegin = (SharedValPair*)apPairs->data;
        kRange.m_pEnd = kRange.m_pBegin + apPairs->size;
    }
    return kRange;
}

// src: PC_PDB_2019 0x140227110
extern "C" void BGSTypedFormValuePair_ForEachPair_3(Lambda const& arFunc, PairArray const* apPairs)
{
    if (apPairs == NULL)
        return;

    const PairRange kRange = GetPairRange(apPairs);
    for (SharedValPair* pPair = kRange.m_pBegin; pPair != kRange.m_pEnd; ++pPair)
        Workshop::AggregateItemAndCount<TESForm>(*arFunc.m_pArray, pPair->first, pPair->second);
}
}   // namespace f4m_140227110

// @f4 0x140227170
// Workshop::ExtraData::ForEachPowerGrid<<lambda_189f0dc7fb0c2c59444f8aa58c94de24> >   workshop.h:383
namespace f4m_140227180 {
struct ArrayElement_140227180;
struct Visitor_140227180;

int lambda_189f0dc7_op_call(Visitor_140227180* a_visitor, ArrayElement_140227180* a_element);

// An array of pointers: the heap block (data, capacity) and the count. begin() and end() are null when it is empty.
struct PointerArray_140227180
{
	BSTArrayHeapAllocator m_block;   // 00
	uint32_t m_size;                 // 10

	ArrayElement_140227180** begin() { if (!m_size) return 0; return static_cast<ArrayElement_140227180**>(m_block.data); }
	ArrayElement_140227180** end() { if (!m_size) return 0; return static_cast<ArrayElement_140227180**>(m_block.data) + m_size; }
};

struct ArrayOwner_140227180
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	PointerArray_140227180 m_elements;   // 20

	void Workshop_ExtraData_ForEachPowerGrid(Visitor_140227180* a_visitor);
};

// Offers every element to the visitor (lambda_189f0dc7_op_call) in order, stopping at the first one it declines.
void ArrayOwner_140227180::Workshop_ExtraData_ForEachPowerGrid(Visitor_140227180* a_visitor)
{
	ArrayElement_140227180** it = m_elements.begin();
	ArrayElement_140227180** last = m_elements.end();
	for (; it != last; ++it)
	{
		if (!lambda_189f0dc7_op_call(a_visitor, *it))
			break;
	}
}
}   // namespace f4m_140227180

// @f4 0x1402271d0
// Workshop::ExtraData::ForEachPowerGrid<<lambda_94b787967fe2d7d204d47a634238ce1f> >   workshop.h:383
namespace f4m_1402271e0 {
struct PowerGrid;
struct GridExporter;
int lambda_94b78796_op_call(GridExporter* exporter, PowerGrid* grid);

struct PowerGridCollection
{
    uint8_t collectionState[0x20];
    PowerGrid** entries;
    uint64_t capacity;
    uint32_t count;

    PowerGrid** Iterator(uint32_t index) const
    {
        PowerGrid** iterator = 0;
        if (count)
            iterator = entries + index;
        return iterator;
    }

    void Workshop_ExtraData_ForEachPowerGrid_2(GridExporter* exporter) const;
};

void PowerGridCollection::Workshop_ExtraData_ForEachPowerGrid_2(GridExporter* exporter) const
{
    PowerGrid** current = Iterator(0);
    PowerGrid** end = Iterator(count);
    for (; current != end; ++current)
    {
        if (!lambda_94b78796_op_call(exporter, *current))
            break;
    }
}
}   // namespace f4m_1402271e0

// @f4 0x140227230
// Workshop::ExtraData::ForEachPowerGrid<<lambda_9dd53f435761f75dd06d2f19eb9ccc45> >   workshop.h:383
namespace f4m_140227240 {
struct ArrayElement_140227240;
struct Visitor_140227240;

int lambda_9dd53f43_op_call(Visitor_140227240* a_visitor, ArrayElement_140227240* a_element);

// An array of pointers: the heap block (data, capacity) and the count. begin() and end() are null when it is empty.
struct PointerArray_140227240
{
	BSTArrayHeapAllocator m_block;   // 00
	uint32_t m_size;                 // 10

	ArrayElement_140227240** begin() { if (!m_size) return 0; return static_cast<ArrayElement_140227240**>(m_block.data); }
	ArrayElement_140227240** end() { if (!m_size) return 0; return static_cast<ArrayElement_140227240**>(m_block.data) + m_size; }
};

struct ArrayOwner_140227240
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	PointerArray_140227240 m_elements;   // 20

	void Workshop_ExtraData_ForEachPowerGrid_3(Visitor_140227240* a_visitor);
};

// Offers every element to the visitor (lambda_9dd53f43_op_call) in order, stopping at the first one it declines.
void ArrayOwner_140227240::Workshop_ExtraData_ForEachPowerGrid_3(Visitor_140227240* a_visitor)
{
	ArrayElement_140227240** it = m_elements.begin();
	ArrayElement_140227240** last = m_elements.end();
	for (; it != last; ++it)
	{
		if (!lambda_9dd53f43_op_call(a_visitor, *it))
			break;
	}
}
}   // namespace f4m_140227240

// @f4 0x1402272f0
// Workshop::ExtraData::ForEachPowerGrid<<lambda_de8d0b3865768fee91b4c3947348a755> >   workshop.h:383
namespace f4m_140227300 {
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
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

};

class TESObjectREFR;

// src: PC_PDB_2019 (TESForm::GetFormByNumericID)
class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

struct BSTObjectArenaScrapAlloc;

// src: PC_PDB_2019 (BSTBTreePolicy)
template <class Key, class Value, class Entry, class Allocator, int NODE_SIZE, int FLAGS>
class BSTBTreePolicy
{
public:
    bool SetAtImpl(const Key& arKey, const Value& arValue);
};

// A set of values in a scrap-heap B-tree.  src: PC_PDB_2019 (BSTScrapSet)
template <class T>
class BSTScrapSet
{
public:
    struct Entry;

    bool Insert(const T& arValue) { return kTree.SetAtImpl(arValue, arValue); }

    BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> kTree;
};

// src: PC_PDB_2019 (PowerUtils::PowerGrid: the form IDs of its references at 0x50)
namespace PowerUtils
{
    class PowerGrid
    {
    public:
        char cData[0x50];
        BSTArray<unsigned int> kRefIDs;
    };
}

namespace Workshop
{
    // src: PC_PDB_2019 (Workshop::ExtraData, 88 bytes)
    class ExtraData
    {
    public:
        template <class F>
        void ForEachPowerGrid(const F&& arVisitor);

        char cBSExtraData[0x18];
        PowerUtils::PowerGrid* pCurrentPowerGrid;
        BSTArray<PowerUtils::PowerGrid*> PowerGridA;
    };
}

// The lambda in Workshop.cpp that gathers the references of a power grid.
class lambda_de8d0b3865768fee91b4c3947348a755
{
public:
    void operator()(const PowerUtils::PowerGrid& arGrid) const
    {
        BSTScrapSet<TESObjectREFR*>& rkSet = rkRefs;
        for (BSTArray<unsigned int>::const_iterator it = arGrid.kRefIDs.begin(), itEnd = arGrid.kRefIDs.end(); it != itEnd; ++it)
        {
            TESObjectREFR* pRef = reinterpret_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(*it));
            if (pRef)
                rkSet.Insert(pRef);
        }
    }

    BSTScrapSet<TESObjectREFR*>& rkRefs;
};

// Calls the visitor for each power grid of the workshop.
// src: PC_PDB_2019 0x140227300
template <class F>
void Workshop::ExtraData::ForEachPowerGrid(const F&& arVisitor)
{
    for (BSTArray<PowerUtils::PowerGrid*>::const_iterator it = PowerGridA.begin(), itEnd = PowerGridA.end(); it != itEnd; ++it)
    {
        if (*it)
            arVisitor(**it);
    }
}

template void Workshop::ExtraData::ForEachPowerGrid<lambda_de8d0b3865768fee91b4c3947348a755>(const lambda_de8d0b3865768fee91b4c3947348a755&& arVisitor);
}   // namespace f4m_140227300

// @f4 0x1402273c0
// Workshop::ExtraData::ForEachPowerGrid<<lambda_fe03292a3be02f215083241fb3fdc48e> >   workshop.h:383
namespace f4m_1402273d0 {
class Visitor;

extern "C" void PowerUtils_PowerGrid_GatherAndCachePowered(void* element, Visitor* visitor);

class ObjectArray
{
public:
    void Workshop_ExtraData_ForEachPowerGrid_4(Visitor* const& visitor);

    uint8_t unknown000[0x20];
    void** items;
    uint8_t unknown028[0x8];
    uint32_t count;
};

void ObjectArray::Workshop_ExtraData_ForEachPowerGrid_4(Visitor* const& visitor)
{
    void** current = count == 0 ? 0 : items;
    void** end = count == 0 ? 0 : items + count;
    for (; current != end; ++current)
    {
        void* item = *current;
        if (item)
            PowerUtils_PowerGrid_GatherAndCachePowered(item, visitor);
    }
}
}   // namespace f4m_1402273d0

// @f4 0x140227980
// ExtraDataList::ForEachPowerLink<<lambda_8ba356dbbf18a838113817372862be6e> >   extradatalist.h:1266
namespace f4m_140227990 {
struct SpinLock
{
    uint32_t owner;
    uint32_t depth;
};

struct ExtraDataList
{
    void* first;
    void* presence;
    void* allocator;
};

struct ReferenceInventory
{
    void* methods;
    ExtraDataList extraData;
    SpinLock lock;
};

struct InventoryItem
{
    uint32_t formId;
    uint32_t count;
};

struct InventoryExtra
{
    uint8_t extraHeader[0x18];
    InventoryItem* items;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    InventoryItem* Iterator(uint32_t index) const
    {
        InventoryItem* iterator = 0;
        if (count)
            iterator = items + index;
        return iterator;
    }
};

struct InventoryVisitor;
struct Form;
struct FormHandle
{
    uint32_t value;

    FormHandle() {}
    explicit FormHandle(uint32_t id) : value(id) {}
};

extern uint32_t BSUntypedPointerHandle_hNull;
void BSReadWriteLock_LockForRead(SpinLock* lock);
void BSReadWriteLock_UnlockRead(SpinLock* lock);
InventoryExtra* BaseExtraList_GetExtraData(ExtraDataList* list, uint8_t type);
Form* TESForm_GetFormByNumericID(uint32_t formId);
const FormHandle* TESObjectREFR_GetHandle(Form* form, FormHandle* output);
uint32_t lambda_8ba356db_op_call(InventoryVisitor* visitor, const FormHandle* form, uint32_t count);

struct ReadGuard
{
    SpinLock* lock;

    void Enter(SpinLock* target)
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

void ExtraDataList_ForEachPowerLink_4(ReferenceInventory* inventory, InventoryVisitor* visitor)
{
    ReadGuard guard;
    guard.Enter(&inventory->lock);
    InventoryExtra* extra = BaseExtraList_GetExtraData(&inventory->extraData, 0xd0);
    guard.Leave();

    if (extra)
    {
        InventoryItem* item = extra->Iterator(0);
        InventoryItem* end = extra->Iterator(extra->count);
        for (; item != end; ++item)
        {
            Form* form = TESForm_GetFormByNumericID(item->formId);
            FormHandle resolved;
            const FormHandle& handle = form ? FormHandle(*TESObjectREFR_GetHandle(form, &resolved)) : FormHandle(BSUntypedPointerHandle_hNull);
            FormHandle argument(handle);
            if (lambda_8ba356db_op_call(visitor, &argument, item->count) != 1)
                break;
        }
    }
}
}   // namespace f4m_140227990

// @f4 0x140227f30
// BGSConstructibleObject::ForEachRequiredItem<<lambda_ecc49ca65bc9bd9ec2d63ae357c96edf> >   bgsconstructibleobject.h:103
namespace f4m_140227f40 {
class TESForm;

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T>
class BSScrapArray;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(this->data);
        }
        return first;
    }

    T* end()
    {
        T* last = nullptr;
        if (size) {
            last = static_cast<T*>(this->data) + size;
        }
        return last;
    }
};

namespace Workshop
{
template <class T>
void AggregateItemAndCount(BSScrapArray<BSTTuple<T*, uint32_t> >& items, T* item, uint32_t count);
}

typedef BSTTuple<TESForm*, uint32_t> ComponentEntry;

class BGSConstructibleObject
{
public:
    char base[0x50];
    BSTArray<ComponentEntry, BSTArrayHeapAllocator>* requiredItems;
};

struct ComponentGatherer
{
    BSScrapArray<ComponentEntry>* items;
};

void BGSConstructibleObject_ForEachRequiredItem(BGSConstructibleObject* object, ComponentGatherer& gatherer)
{
    if (object->requiredItems) {
        for (ComponentEntry& entry : *object->requiredItems) {
            Workshop::AggregateItemAndCount(*gatherer.items, entry.first, entry.second);
        }
    }
}
}   // namespace f4m_140227f40

// @f4 0x140227fa0
// BSTArray<unsigned int,BSScrapArrayAllocator>::ForEachReverse<<lambda_2bee559721ad5bbc999a8fee8f7b092c> >   bstarray.h:740
namespace f4m_140227fb0 {
// BSTArray_ForEachReverse: removes the referenced objects listed by the caller's slot array.
// src: reasoned name from the executable's control flow (slot list + refcounted entry table).

// A reference-counted object. The low half of refAndFlags is the count and the high half is a flag word.
struct F4RefObject {
    void* vtable;
    long refAndFlags;
};

// One 0x80-byte entry of the object table.
struct F4Entry {
    char reserved[0x50];
    F4RefObject* object;
    char tail[0x28];
};

struct F4Table {
    F4Entry* entries;
    int32_t count;
};

struct F4Holder {
    F4Table* table;
};

struct F4Remover {
    char reserved[8];
    int32_t* slots;
    char pad[8];
    int32_t count;
};

typedef void (*F4DestroyFn)(F4RefObject*);

int BSTArray_ForEachReverse(F4Remover* remover, F4Holder* holder)
{
    for (int32_t remaining = remover->count - 1; remaining >= 0; --remaining) {
        int32_t index = remover->slots[remaining];
        F4Table* table = holder->table;
        F4Entry* entries = table->entries;
        size_t byteOffset = (size_t)index * sizeof(F4Entry);

        F4RefObject* object = entries[index].object;
        if (object != nullptr && (uint16_t)(object->refAndFlags >> 16) != 0) {
            uint32_t oldValue, newValue;
            do {
                oldValue = (uint32_t)object->refAndFlags;
                newValue = (oldValue & 0xFFFF0000u) | ((oldValue - 1u) & 0xFFFFu);
            } while (_InterlockedCompareExchange(&object->refAndFlags,
                                                 (long)newValue, (long)oldValue) != (long)oldValue);
            if ((uint16_t)newValue == 0)
                ((F4DestroyFn)((void**)object->vtable)[3])(object);
        }

        entries[index].object = nullptr;
        --table->count;
        int32_t last = table->count;
        if (last != index) {
            uint64_t* src = (uint64_t*)&table->entries[last];
            uint64_t* dst = (uint64_t*)((char*)table->entries + byteOffset);
            for (uint32_t k = 0; k < 16; ++k)
                dst[k] = src[k];
        }
    }
    return 1;
}
}   // namespace f4m_140227fb0

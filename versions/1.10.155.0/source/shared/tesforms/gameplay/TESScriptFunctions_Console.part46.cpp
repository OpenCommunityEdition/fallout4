#include "f4_common.h"
#include <new>
#include "Actor.h"
#include "TESObjectREFR.h"
#include <stdint.h>
#include "TESForm.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"
#include "BSFixedString.h"
#include <type_traits>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <intrin.h>
#include "Setting.h"
#include "BSExtraData.h"
#include <float.h>
#include "BSTArray.h"
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include <functional>
#include <memory>
#include "BSScrapArray.h"
#include <atomic>
#include <xutility>
#include "NiObject.h"
#include <stdarg.h>
#include <stddef.h>
#include <emmintrin.h>
#include <algorithm>
#include <vector>

// @f4 0x14053c850
// ArrayPartitionRecursive<TESForm *,TESForm::FormSortFunc,BSTArrayHeapAllocator>   bstarrayalg.inl:49
namespace f4m_14053c860 {
class TESForm {
public:
    struct FormSortFunc {};
};

extern int TESForm_FormSortFunc_op_call(const void* self, const TESForm* ap1, const TESForm* ap2);

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

typedef TESForm* ItemPtr;
typedef TESForm::FormSortFunc ItemOrder;

template <>
// src: PC_PDB_2019 0x14053c860
unsigned ArrayPartitionRecursive<ItemPtr, ItemOrder, BSTArrayHeapAllocator>(
    BSTArray<ItemPtr,BSTArrayHeapAllocator>& arArray, const ItemOrder& arFunctor,
    unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ItemPtr& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && TESForm_FormSortFunc_op_call(&arFunctor, arArray[last], pivot) > 0)
            --last;
        while (left < last && TESForm_FormSortFunc_op_call(&arFunctor, arArray[left], pivot) <= 0)
            ++left;
        if (left < last) {
            ItemPtr* buffer = arArray.QBuffer();
            ItemPtr* lower = buffer + left;
            ItemPtr* upper = buffer + last;
            ItemPtr temp = *lower;
            *lower = *upper;
            *upper = temp;
        }
    }
    ItemPtr& first = arArray[aiLowIndex];
    ItemPtr& end = arArray[last];
    ItemPtr temp = first;
    first = end;
    end = temp;
    return last;
}
}   // namespace f4m_14053c860

// @f4 0x14053ca50
// ArrayPartitionRecursive<BSFixedString,int __cdecl(BSFixedString const &,BSFixedString const &),BSScrapArrayAllocator>   bstarrayalg.inl:49
namespace f4m_14053ca60 {
struct SortItem_14053ca60;

typedef int (*ItemCompare_14053ca60)(SortItem_14053ca60* const* a, SortItem_14053ca60* const* b);

struct SortArray_14053ca60
{
    void* allocator;            // 0x00
    SortItem_14053ca60** data;  // 0x08
};

static inline void SwapItems_14053ca60(SortItem_14053ca60** a, SortItem_14053ca60** b)
{
    SortItem_14053ca60* temp = *b;
    *b = *a;
    *a = temp;
}

uint32_t ArrayPartitionRecursive_f(SortArray_14053ca60* self, ItemCompare_14053ca60 compare, uint32_t low, uint32_t high)
{
    SortItem_14053ca60** pivot = &self->data[low];
    uint32_t i = low;
    uint32_t j = high;
    while (i < j)
    {
        while (i < j)
        {
            SortItem_14053ca60** items = self->data;
            if (compare(&items[j], pivot) <= 0)
                break;
            --j;
        }
        while (i < j)
        {
            SortItem_14053ca60** items = self->data;
            if (compare(&items[i], pivot) > 0)
                break;
            ++i;
        }
        if (i < j)
            SwapItems_14053ca60(&self->data[j], &self->data[i]);
    }
    SwapItems_14053ca60(&self->data[j], &self->data[low]);
    return j;
}
}   // namespace f4m_14053ca60

// @f4 0x14053cb20
// ArrayQuickSortRecursive<TESForm *,TESForm::FormSortFunc,BSTArrayHeapAllocator>   bstarrayalg.inl:75
namespace f4m_14053cb30 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive_2(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_f(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_2(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_f(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_14053cb30

// @f4 0x14053cc40
// ArrayQuickSortRecursive<BSFixedString,int __cdecl(BSFixedString const &,BSFixedString const &),BSScrapArrayAllocator>   bstarrayalg.inl:75
namespace f4m_14053cc50 {
struct Sorter {
    uint32_t field_00[6];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void ArrayQuickSortRecursive_3(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivot = ArrayPartitionRecursive_f(sorter, data, low, high);
            if (pivot != 0)
                ArrayQuickSortRecursive_3(sorter, data, low, pivot - 1);
            if (pivot >= sorter->count - 1)
                break;
            low = pivot + 1;
        } while (low < high);
    }
}
}   // namespace f4m_14053cc50

// @f4 0x14053cdb0
// BSTArray<BSScript::Variable,BSScrapArrayAllocator>::ConstructItems<BSScript::Variable const &>   bstarray.inl:1352
namespace f4m_14053cdc0 {
inline void* operator new(size_t, void* memory) { return memory; }
inline void operator delete(void*, void*) {}

namespace BSScript {

enum Type {
    kType_None,
    kType_Object
};

// An eight byte type descriptor: the type code and a reserved word.
union TypeDesc {
    uint64_t raw;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    explicit TypeDesc(Type code) {
        raw = 0;
        value.type = code;
    }
};

// A script variable: type descriptor and an eight byte value.
struct Variable {
    TypeDesc type;
    uint64_t data;

    Variable() : type(kType_None) { data = 0; }
};

}  // namespace BSScript

struct VariableArray {
    uint64_t field_00;
    BSScript::Variable* variables;
};

void BSScript_Variable_Assign(BSScript::Variable* variable, void* context);

// Constructs variables in place and sets each from context.
void BSTArray_ConstructItems(VariableArray* array, uint32_t first, uint32_t count, void* context)
{
    BSScript::Variable* slot = &array->variables[first];
    if (count != 0) {
        uint64_t remaining = count;
        do {
            if (slot) {
                new (slot) BSScript::Variable();
                BSScript_Variable_Assign(slot, context);
            }
            ++slot;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_14053cdc0

// @f4 0x14053d000
// UIMessageDataFactory::CreateT<ConsoleData>   iuimessagedata.h:32
namespace f4m_14053d010 {
struct Result1;
struct Object;

struct Result1
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
	char pad1c[0x4];
	unsigned __int64 u20;
	unsigned int u28;
	char pad2c[0x4];
	unsigned __int64 u30;
};

struct Object
{
	Result1* p0;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142c9c148[];
void MemoryManager_UpdateInitState(void*, void*);
void UIMessage_ctor(Result1*);

Object* UIMessageDataFactory_CreateT(Object* apThis)
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x38, 0, false));
	if (r1)
	{
	UIMessage_ctor(r1);
	r1->u18 = 5;
	r1->pVtable = DAT_142c9c148;
	apThis->p0 = r1;
	r1->u20 = 0;
	r1->u28 = 0;
	r1->u30 = 0;
	return apThis;
	}
	apThis->p0 = r1;
	return apThis;
}
}   // namespace f4m_14053d010

// @f4 0x140541070
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSFixedString,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStri   bstscattertable.h:962
namespace f4m_140541080 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* text;
};

struct Entry_140541080
{
    BSFixedString key;          // 0x00
    void* value;                // 0x08
};

typedef void (*Callback_140541080)(Entry_140541080* a, Entry_140541080* b);

struct Table_140541080
{
    uint32_t pad00;
    uint32_t count;             // 0x04
    uint32_t size;              // 0x08
    uint32_t freeCount;         // 0x0c
    char pad10[0x10];
    Entry_140541080* entries;   // 0x20

    void BSTScatterTableBase_KillTable_2(Callback_140541080 callback, bool freeMemory);
};

void Table_140541080::BSTScatterTableBase_KillTable_2(Callback_140541080 callback, bool freeMemory)
{
    Entry_140541080* entry = entries;
    if (entry)
    {
        uint32_t remaining = count;
        while (remaining)
        {
            --remaining;
            if (entry->value)
            {
                callback(entry, entry);
                entry->value = 0;
                entry->key.~BSFixedString();
            }
            ++entry;
        }
        if (freeMemory)
        {
            Entry_140541080* memory = entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(memory, false);
            count = 0;
            entries = 0;
        }
    }
    else
    {
        count = 0;
    }
    size = count;
    freeCount = count;
}
}   // namespace f4m_140541080

// @f4 0x140541130
// NiBinaryStreamSave<unsigned int>   nibinaryloadsave.h:92
namespace f4m_140541140 {
// A Gamebryo byte stream.  src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    // src: reasoned (stream slots 1-4)
    virtual bool IsValid() const;
    virtual void Seek(int offset);
    virtual uint32_t GetPosition() const;
    virtual void GetBufferInfo(void* info);
    // src: reasoned (reads or writes raw bytes and returns the count)
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t Read(void* buffer, uint64_t bytes)
    {
        uint64_t read = DoRead(buffer, bytes);
        absolutePosition += read;
        return read;
    }

    uint64_t Write(const void* buffer, uint64_t bytes)
    {
        uint64_t written = DoWrite(buffer, bytes);
        absolutePosition += written;
        return written;
    }

    uint64_t absolutePosition;
};

// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Writes count values as raw bytes.  src: modding community (Buffout 4 PDB)
template <>
void NiBinaryStreamSave<uint32_t>(NiBinaryStream& stream, uint32_t* values, uint32_t count)
{
    uint32_t elementSize = sizeof(uint32_t);
    stream.Write(values, count * elementSize);
}
}   // namespace f4m_140541140

// @f4 0x140541160
// NiStreamSaveBinary<unsigned int>   nistream.inl:48
namespace f4m_140541170 {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual uint64_t unknown030(void* context, int count);
    uint64_t total;
};

struct Object
{
    uint8_t unknown000[0x3a0];
    VirtualObject* unknown3a0;
};

void NiStreamSaveBinary_f(Object* object, void* context)
{
    VirtualObject* vo = object->unknown3a0;
    uint64_t value = vo->unknown030(context, 4);
    vo->total += value;
}
}   // namespace f4m_140541170

// @f4 0x140545ac0
// QuickSort<TESForm *,TESForm::FormSortFunc,BSTArrayHeapAllocator>   bstarrayalg.inl:99
namespace f4m_140545ad0 {
class SortCompare;

// src: reasoned name. An array sorted in place with a quicksort over index ranges.
class SortedArray {
public:
    uint32_t ArrayPartitionRecursive_2(SortCompare& compare, uint32_t low, uint32_t high);  // partitions [low, high], returns the pivot
    void ArrayQuickSortRecursive_f(SortCompare& compare, uint32_t low, uint32_t high);        // sorts [low, high] recursively
    void QuickSort_f(SortCompare& compare);

    void* data;         // 00
    uint32_t capacity;  // 08
    uint32_t pad0c;     // 0c
    uint32_t size;      // 10
};

// Sorts the whole array: the first quicksort step is done here, the halves recursively.
void SortedArray::QuickSort_f(SortCompare& compare)
{
    if (size > 1) {
        uint32_t last = size - 1;
        if (0 < last) {
            uint32_t pivot = ArrayPartitionRecursive_2(compare, 0, last);
            if (0 < pivot) {
                ArrayQuickSortRecursive_f(compare, 0, pivot - 1);
            }
            if (pivot < size - 1) {
                ArrayQuickSortRecursive_f(compare, pivot + 1, last);
            }
        }
    }
}
}   // namespace f4m_140545ad0

// @f4 0x140545bc0
// QuickSort<BSFixedString,int __cdecl(BSFixedString const &,BSFixedString const &),BSScrapArrayAllocator>   bstarrayalg.inl:99
namespace f4m_140545bd0 {
class ScrapListCompare;

// src: reasoned name. An array sorted in place with a quicksort over index ranges.
class SortedScrapList {
public:
    uint32_t ArrayPartitionRecursive_f(ScrapListCompare& compare, uint32_t low, uint32_t high);  // partitions [low, high], returns the pivot
    void ArrayQuickSortRecursive_3(ScrapListCompare& compare, uint32_t low, uint32_t high);        // sorts [low, high] recursively
    void QuickSort_3(ScrapListCompare& compare);

    void* heap;         // 00
    void* data;         // 08
    uint32_t capacity;  // 10
    uint32_t pad14;     // 14
    uint32_t size;      // 18
};

// Sorts the whole array: the first quicksort step is done here, the halves recursively.
void SortedScrapList::QuickSort_3(ScrapListCompare& compare)
{
    if (size > 1) {
        uint32_t last = size - 1;
        if (0 < last) {
            uint32_t pivot = ArrayPartitionRecursive_f(compare, 0, last);
            if (0 < pivot) {
                ArrayQuickSortRecursive_3(compare, 0, pivot - 1);
            }
            if (pivot < size - 1) {
                ArrayQuickSortRecursive_3(compare, pivot + 1, last);
            }
        }
    }
}
}   // namespace f4m_140545bd0

// @f4 0x140545e20
// SortedFind<BSFixedString,int __cdecl(BSFixedString const &,BSFixedString const &),BSScrapArrayAllocator,BSFixedString>   bstarrayalg.inl:372
namespace f4m_140545e30 {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(const_cast<BSTArray*>(this)->QBuffer())[auiIndex]; }
};

template <class Array, class K, class F>
static inline int SearchRange(const Array& array, const K& key, F& compare,
                              int low, int high, unsigned int& found, bool& foundExact)
{
    while (low <= high)
    {
        if (found != -1)
            return low;
        int mid = low + ((high - low) >> 1);
        int result = compare(key, array[mid]);
        if (result > 0)
            low = mid + 1;
        else if (result < 0)
            high = mid - 1;
        else
        {
            found = mid;
            foundExact = true;
        }
    }
    return low;
}

template <class T, class F, class Allocator, class K>
inline unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const K& arKey, F& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    unsigned int uiResult = (unsigned int)-1;
    int iLow = 0;
    int iHigh = arArray.size;
    if (!iHigh)
        uiResult = iLow;
    else {
        --iHigh;
        iLow = SearchRange(arArray, arKey, arFunctor, iLow, iHigh, uiResult, arbFoundExact);
        if (uiResult == -1)
            uiResult = iLow;
    }
    return uiResult;
}

template <class T, class F, class Allocator, class K>
unsigned int SortedFind(const BSTArray<T, Allocator>& arArray, const K& arValue, F& arFunctor);

// src: PC_PDB_2019 0x140545e30
template <>
unsigned int SortedFind<BSFixedString, int (const BSFixedString&, const BSFixedString&), BSScrapArrayAllocator, BSFixedString>(const BSTArray<BSFixedString, BSScrapArrayAllocator>& arArray, const BSFixedString& arValue, int (&arFunctor)(const BSFixedString&, const BSFixedString&))
{
    bool bFound;
    unsigned int uiIndex = FindFirstGreaterEqualSorted(arArray, arValue, arFunctor, bFound);
    return bFound ? uiIndex : (unsigned int)-1;
}
}   // namespace f4m_140545e30

// @f4 0x140546470
// TESTopic::VisitTopicInfos<enum BSContainer::ForEachResult __cdecl(TESTopicInfo *)>   testopic.h:254
namespace f4m_140546480 {
// src: reasoned name. A node with a BSTArray of child pointers at +0x50.
class ChildList {
public:
    typedef uint32_t (*ChildFunction)(void* child);

    uint32_t TESTopic_VisitTopicInfos(ChildFunction function);

    char unk00[0x50];
    void** children;         // 50
    uint32_t childCapacity;  // 58
    uint32_t pad5c;          // 5c
    uint32_t childCount;     // 60
};

// Calls the function on each child until it returns something other than 1, and returns the last result
// (1 when every child was visited).
uint32_t ChildList::TESTopic_VisitTopicInfos(ChildFunction function)
{
    uint32_t result = 1;
    uint32_t i = 0;
    do {
        if (i >= childCount) {
            break;
        }
        result = function(children[i]);
        ++i;
    } while (result == 1);
    return result;
}
}   // namespace f4m_140546480

// @f4 0x140547e30
// BSScrapArray<BSTriShape *>::BSScrapArray<BSTriShape *>   bsscraparray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_140547e40 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_140547e40
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140548060
// BSScrapArray<BSFixedString>::BSScrapArray<BSFixedString>   bsscraparray.inl:48
namespace f4m_140548070 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
    uint8_t unknown014[4];
    uint8_t unknown018;
};

void BSTArrayBase_ctor(void* field);
void BSTArray_InitialSetup(Object* object, uint32_t count, uint32_t flags);

Object* BSScrapArray_ctor_6(Object* object, uint32_t count, uint32_t flags)
{
    void* field = &object->unknown018;
    object->unknown000 = 0;
    object->unknown008 = 0;
    object->unknown010 = 0;
    BSTArrayBase_ctor(field);
    BSTArray_InitialSetup(object, count, flags);
    return object;
}
}   // namespace f4m_140548070

// @f4 0x1405480b0
// BSScrapArray<BSScript::Variable>::BSScrapArray<BSScript::Variable>   bsscraparray.inl:48
namespace f4m_1405480c0 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
    uint8_t unknown014[4];
    uint8_t unknown018;
};

void BSTArrayBase_ctor(void* field);
void BSTArray_InitialSetup_2(Object* object, uint32_t count, uint32_t flags);

Object* BSScrapArray_ctor_7(Object* object, uint32_t count, uint32_t flags)
{
    void* field = &object->unknown018;
    object->unknown000 = 0;
    object->unknown008 = 0;
    object->unknown010 = 0;
    BSTArrayBase_ctor(field);
    BSTArray_InitialSetup_2(object, count, flags);
    return object;
}
}   // namespace f4m_1405480c0

// @f4 0x140548190
// BSTArray<BSTriShape *,BSScrapArrayAllocator>::BSTArray<BSTriShape *,BSScrapArrayAllocator>   bstarray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_1405481a0 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_1405481a0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1405483c0
// BSTArray<BSTSmartPointer<BSScript::PropertyGroupInfo,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::BSTArray<BSTSmartPointer<BSScript::PropertyGroupInfo,BSTSmartPointerIntrusiveRefCount>,BS   bstarray.inl:43
namespace f4m_1405483d0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_6(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1405483d0

// @f4 0x1405483e0
// BSTArray<BSFixedString,BSScrapArrayAllocator>::BSTArray<BSFixedString,BSScrapArrayAllocator>   bstarray.inl:72
namespace f4m_1405483f0 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
    uint8_t unknown014[4];
    uint8_t unknown018;
};

void BSTArrayBase_ctor(void* field);
void BSTArray_InitialSetup(Object* object, uint32_t count, uint32_t flags);

Object* BSTArray_ctor_7(Object* object, uint32_t count, uint32_t flags)
{
    void* field = &object->unknown018;
    object->unknown000 = 0;
    object->unknown008 = 0;
    object->unknown010 = 0;
    BSTArrayBase_ctor(field);
    BSTArray_InitialSetup(object, count, flags);
    return object;
}
}   // namespace f4m_1405483f0

// @f4 0x140548430
// BSTArray<BSScript::Variable,BSScrapArrayAllocator>::BSTArray<BSScript::Variable,BSScrapArrayAllocator>   bstarray.inl:72
namespace f4m_140548440 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
    uint8_t unknown014[4];
    uint8_t unknown018;
};

void BSTArrayBase_ctor(void* field);
void BSTArray_InitialSetup_2(Object* object, uint32_t count, uint32_t flags);

Object* BSTArray_ctor_8(Object* object, uint32_t count, uint32_t flags)
{
    void* field = &object->unknown018;
    object->unknown000 = 0;
    object->unknown008 = 0;
    object->unknown010 = 0;
    BSTArrayBase_ctor(field);
    BSTArray_InitialSetup_2(object, count, flags);
    return object;
}
}   // namespace f4m_140548440

// @f4 0x140548540
// BSTObjectArena<BSInputEnableManager::ActiveDisableLayerInfo,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BSInputEnableManager::ActiveDisableLayerInfo,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_140548550 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_140548550

// @f4 0x140548580
// BSTScatterTable<BSFixedString,BSFixedString,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator,8>::BSTScatterTable<BSFixedString,BSFixedString,BSTSetKeyValuePolicy,BSTS   bstscattertable.h:1593
namespace f4m_140548590 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_140548590

// @f4 0x1405485a0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSFixedString,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStri   bstscattertable.h:1012
namespace f4m_1405485b0 {
struct HashEntry
{
    uint64_t key;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern char DAT_1436f1284;
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* heap, int* state);
extern void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// Initializes an empty scatter table with its capacity rounded up to a power of two and every entry marked free.
HashTable* BSTScatterTableBase_ctor(HashTable* table, uint32_t count)
{
    uint32_t capacity;
    if (count != 0) {
        capacity = 1;
        int bits = 31;
        while (capacity < count) {
            if (bits-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->capacity = capacity;
    table->freeCount = capacity;
    table->freeCursor = capacity;
    table->chainEnd = reinterpret_cast<HashEntry*>(&DAT_1436f1284);
    HashEntry* entries;
    if (count != 0) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        entries = static_cast<HashEntry*>(MemoryManager_Allocate(&DAT_1438cc980, size_t(capacity) << 4, 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (count != 0 && entries && table->capacity) {
        uint32_t remaining = table->capacity;
        for (HashEntry* entry = entries; remaining; --remaining, ++entry)
            entry->next = 0;
    }
    return table;
}
}   // namespace f4m_1405485b0

// @f4 0x140548710
// BSTSet<BSFixedString,BSTScatterTableDefaultHashPolicy>::BSTSet<BSFixedString,BSTScatterTableDefaultHashPolicy>   bstset.h:192
namespace f4m_140548720 {
void BSTScatterTableBase_ctor(void*);

void* BSTSet_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_140548720

// @f4 0x140548730
// BSTSetBase<BSTSetTraits<BSFixedString,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::BSTSetBase<BSTSetTraits<BSFixedString,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAlloca   bstset.h:60
namespace f4m_140548740 {
void BSTScatterTableBase_ctor(void*);

void* BSTSetBase_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_140548740

// @f4 0x140548750
// BSTSetKeyValuePolicy<BSFixedString,BSFixedString>::BSTSetKeyValuePolicy<BSFixedString,BSFixedString>   bstset.h:29
namespace f4m_140548760 {
void BSFixedString_ctor_3(void* apThis);

void* BSTSetKeyValuePolicy_ctor(void* apThis)
{
	BSFixedString_ctor_3(apThis);
	return apThis;
}
}   // namespace f4m_140548760

// @f4 0x140548860
// BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:116
namespace f4m_140548870 {
struct LockedRefObject;

void BSScript_Object_IncRef(LockedRefObject* object);  // takes a reference (spin-locked count at +0x28)

// reasoned name: a smart pointer whose constructor takes a reference on the pointee
struct LockedRefObjectPtr
{
    LockedRefObjectPtr(LockedRefObject* object);

    LockedRefObject* ptr;  // 00
};

LockedRefObjectPtr::LockedRefObjectPtr(LockedRefObject* object)
{
    ptr = object;
    if (object)
        BSScript_Object_IncRef(object);
}
}   // namespace f4m_140548870

// @f4 0x140549430
// std::function<enum BSContainer::ForEachResult __cdecl(BSScript::Object *)>::function<enum BSContainer::ForEachResult __cdecl(BSScript::Object *)>   functional:661
namespace f4m_140549440 {
void std_Func_class_Resetm(void* apThis);

void* std_function_ctor_2(void* apThis)
{
	std_Func_class_Resetm(apThis);
	return apThis;
}
}   // namespace f4m_140549440

// @f4 0x140549c60
// BSSimpleList<TESQuestStageItem *>::~BSSimpleList<TESQuestStageItem *>   bssimplelist.inl:40
namespace f4m_140549c70 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_dtor(node);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_140549c70

// @f4 0x140549d80
// BSTArray<BSTriShape *,BSScrapArrayAllocator>::~BSTArray<BSTriShape *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140549d90 {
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

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140549d90

// @f4 0x140549e90
// BSTArray<BSTSmartPointer<BSScript::PropertyGroupInfo,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::~BSTArray<BSTSmartPointer<BSScript::PropertyGroupInfo,BSTSmartPointerIntrusiveRefCount>,B   bstarray.inl:155
namespace f4m_140549ea0 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor_5(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace f4m_140549ea0

// @f4 0x140549ec0
// BSTArray<BSScript::Variable,BSScrapArrayAllocator>::~BSTArray<BSScript::Variable,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140549ed0 {
struct ResourceValue
{
    uint32_t type;
    uintptr_t payload;
};

struct ResourceValueArray;
void BSScript_Variable_Cleanup(ResourceValue* value);
void BSScrapArrayAllocator_Deallocate(ResourceValueArray* array);
void BSTArrayBase_dtor(uint32_t* count);

struct ResourceValueArray
{
    void* scrapHeap;
    ResourceValue* entries;
    size_t capacity;
    uint32_t count;

    void BSTArray_dtor_6();
};

void ResourceValueArray::BSTArray_dtor_6()
{
    ResourceValue* cursor = entries;
    if (cursor)
    {
        if (count)
        {
            size_t remaining = count;
            do
            {
                BSScript_Variable_Cleanup(cursor);
                ++cursor;
            }
            while (--remaining);
        }
        BSScrapArrayAllocator_Deallocate(this);
        count = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140549ed0

// @f4 0x14054a000
// BSTObjectArena<BSInputEnableManager::ActiveDisableLayerInfo,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<BSInputEnableManager::ActiveDisableLayerInfo,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:149
namespace f4m_14054a010 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item_14054a010 { uint64_t pad00; void* str; uint64_t pad10; ~Item_14054a010() { BSFixedString_dtor(&str); } };
struct Page_14054a010 { Item_14054a010 items[32]; Page_14054a010* next; };
struct ChunkQueue_14054a010 {
    uint64_t unk00; Page_14054a010* head; Page_14054a010** tailNext; Page_14054a010* tail;
    Page_14054a010* freeList; Item_14054a010* headPtr; Item_14054a010* curItem; uint32_t count;
    void PopFrontPage(Page_14054a010* cur, Page_14054a010* next) {
        if (cur == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur); head = next;
    }
    ~ChunkQueue_14054a010();
};

// Destroys remaining items and releases active and free-list pages.
// src: reasoned name
ChunkQueue_14054a010::~ChunkQueue_14054a010() {
    while (count != 0) { curItem->~Item_14054a010(); Page_14054a010* cur = head; ++curItem; if (curItem >= &cur->items[32]) PopFrontPage(cur, cur->next); --count; }
    while (head != NULL) { PopFrontPage(head, head->next); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page_14054a010* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_14054a010

// @f4 0x14054a200
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSFixedString,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStri   bstscattertable.h:1024
namespace f4m_14054a210 {
extern "C" void BSTScatterTableKernel_NoOpFunctor_2(void* a, void* b);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool a);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_14054a210 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* unk20;
};

struct Elem_14054a210 {
    uint8_t unk00[8];
    void* unk08;
};

extern "C" void BSTScatterTableBase_dtor(Cls_14054a210* self)
{
    void* rbx = self->unk20;
    if (rbx != nullptr) {
        uint32_t edi = self->unk04;
        if (edi != 0) {
            do {
                --edi;
                Elem_14054a210* elem = static_cast<Elem_14054a210*>(rbx);
                if (elem->unk08 != nullptr) {
                    BSTScatterTableKernel_NoOpFunctor_2(elem, elem);
                    elem->unk08 = nullptr;
                    BSFixedString_dtor(elem);
                }
                rbx = reinterpret_cast<uint8_t*>(rbx) + 0x10;
            } while (edi != 0);
        }
        void* blk = self->unk20;
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, blk, false);
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 4) = 0;
        self->unk20 = nullptr;
        self->unk0c = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 4) = 0;
    self->unk0c = 0;
}
}   // namespace f4m_14054a210

// @f4 0x14054a450
// BSTSmartPointer<BSScript::PropertyGroupInfo,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<BSScript::PropertyGroupInfo,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_14054a460 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};

void BSScript_PropertyGroupInfo_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void BSTSmartPointer_dtor(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    BSScript_PropertyGroupInfo_dtor(object);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, object, false);
}
}   // namespace f4m_14054a460

// @f4 0x14054a860
// std::_Func_class<enum BSContainer::ForEachResult,unsigned int,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Func_class<enum BSContainer::ForEachResult,unsigned int,float,std::_Nil,std::_   functional:516
namespace f4m_14054a870 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_14054a870

// @f4 0x14054a890
// std::_Func_class<void,Interface3D::Renderer *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Func_class<void,Interface3D::Renderer *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,   functional:515
namespace f4m_14054a8a0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_2(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_14054a8a0

// @f4 0x14054a8c0
// std::_Func_class<void,char const *,char const *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::~_Func_class<void,char const *,char const *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>   functional:516
namespace f4m_14054a8d0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_3(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_14054a8d0

// @f4 0x14054aaf0
// std::basic_stringbuf<char,std::char_traits<char>,std::allocator<char> >::~basic_stringbuf<char,std::char_traits<char>,std::allocator<char> >   sstream:76
namespace f4m_14054ab00 {
extern "C" {
    void std_basic_stringbuf_Tidy(void* self);
    void* DAT_142c175e8[];
}

extern "C" {
    void* DAT_142c9c088[];
}

void std_basic_stringbuf_dtor(void* self) {
    *(void**)self = DAT_142c9c088;
    std_basic_stringbuf_Tidy(self);
    void (*ctor)(void*) = (void (*)(void*))DAT_142c175e8[0];
    ctor(self);
}
}   // namespace f4m_14054ab00

// @f4 0x14054ab20
// std::basic_stringstream<char,std::char_traits<char>,std::allocator<char> >::~basic_stringstream<char,std::char_traits<char>,std::allocator<char> >   sstream:643
namespace f4m_14054ab30 {
extern "C" void std_basic_stringbuf_Tidy(void* self);
extern "C" void* DAT_142c9c7b0;
extern "C" void* DAT_142c9c088;
extern "C" void (*DAT_142c175e8)(void*);
extern "C" void (*DAT_142c17758)(void*);

extern "C" void std_basic_stringstream_dtor(void* self)
{
    uint8_t* rdi = static_cast<uint8_t*>(self);
    uint8_t* rcx = rdi - 0x80;
    void* rax = *reinterpret_cast<void**>(rdi - 0x98);
    int32_t off = *reinterpret_cast<int32_t*>(static_cast<uint8_t*>(rax) + 4);
    *reinterpret_cast<void**>(rcx + off - 0x18) = &DAT_142c9c7b0;
    void* rax2 = *reinterpret_cast<void**>(rcx - 0x18);
    int32_t off2 = *reinterpret_cast<int32_t*>(static_cast<uint8_t*>(rax2) + 4);
    *reinterpret_cast<int32_t*>(rcx + off2 - 0x1c) = off2 - 0x98;
    *reinterpret_cast<void**>(rcx) = &DAT_142c9c088;
    std_basic_stringbuf_Tidy(rcx);
    DAT_142c175e8(rdi - 0x80);
    DAT_142c17758(rdi - 0x78);
}
}   // namespace f4m_14054ab30

// @f4 0x14054ab90
// std::function<enum BSContainer::ForEachResult __cdecl(unsigned int,float)>::~function<enum BSContainer::ForEachResult __cdecl(unsigned int,float)>   functional:637
namespace f4m_14054aba0 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor();
};

void ObjectStub::std_function_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_14054aba0

// @f4 0x14054abe0
// std::function<void __cdecl(Interface3D::Renderer *)>::~function<void __cdecl(Interface3D::Renderer *)>   functional:637
namespace f4m_14054abf0 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor_2();
};

void ObjectStub::std_function_dtor_2()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_14054abf0

// @f4 0x14054ac30
// std::function<void __cdecl(char const *,char const *)>::~function<void __cdecl(char const *,char const *)>   functional:637
namespace f4m_14054ac40 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor_3();
};

void ObjectStub::std_function_dtor_3()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_14054ac40

// @f4 0x14054b1b0
// BSStaticStringT<1024>::operator=   bsstring.h:968
namespace f4m_14054b1c0 {
void BSStringT_Set_2(void*, void*, int);

void* BSStaticStringT_op_assign(void* apArg1, void* apArg2)
{
    BSStringT_Set_2(apArg1, apArg2, 0);
    return apArg1;
}
}   // namespace f4m_14054b1c0

// @f4 0x14054b1f0
// BSTSmartPointer<BSScript::IFunction,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_14054b200 {
// BSTSmartPointer_op_assign_2: smart pointer assignment. Takes a reference to the new object and releases the
// old one, deleting it with the last reference.

class RefCountedObject
{
public:
    virtual ~RefCountedObject();

    volatile long refCount;
};

struct RefCountedPtr
{
    RefCountedPtr& BSTSmartPointer_op_assign_2(const RefCountedPtr& a_rhs);

    RefCountedObject* object;
};

RefCountedPtr& RefCountedPtr::BSTSmartPointer_op_assign_2(const RefCountedPtr& a_rhs)
{
    RefCountedObject* newObject = a_rhs.object;
    RefCountedObject* oldObject = object;
    if (newObject != oldObject) {
        if (newObject) {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject && _InterlockedDecrement(&oldObject->refCount) == 0) {
            delete oldObject;
        }
    }
    return *this;
}
}   // namespace f4m_14054b200

// @f4 0x14054b2d0
// SettingT<INIPrefSettingCollection>::operator=   setting.h:1052
namespace f4m_14054b2e0 {
struct Object_14054b2e0
{
    uint64_t pad;
    uint32_t value;         // 0x08
};

void SettingHandlerMap_SettingUpdated(Object_14054b2e0* self, uint32_t value) throw();

Object_14054b2e0* SettingT_op_assign(Object_14054b2e0* self, uint32_t value)
{
    self->value = value;
    SettingHandlerMap_SettingUpdated(self, value);
    return self;
}
}   // namespace f4m_14054b2e0

// @f4 0x14054b2f0
// SettingT<INIPrefSettingCollection>::operator=   setting.h:1058
namespace f4m_14054b300 {
struct FloatHolder_14054b300 {
    void* unk00;   
    float value;   
};

void SettingHandlerMap_SettingUpdated(FloatHolder_14054b300* self);

FloatHolder_14054b300* SettingT_op_assign_2(FloatHolder_14054b300* self, float value)
{
    self->value = value;
    SettingHandlerMap_SettingUpdated(self);
    return self;
}
}   // namespace f4m_14054b300

// @f4 0x14054b310
// SettingT<INIPrefSettingCollection>::operator=   setting.h:1061
namespace f4m_14054b320 {
struct FloatHolder_14054b300;

struct FlaggedObject {
    void* unk00;
    uint8_t flag;
};
void SettingHandlerMap_SettingUpdated(FloatHolder_14054b300*);

FlaggedObject* SettingT_op_assign_3(FlaggedObject* self, bool value)
{
    self->flag = (uint8_t)value;
    SettingHandlerMap_SettingUpdated((FloatHolder_14054b300*)self);
    return self;
}
}   // namespace f4m_14054b320

// @f4 0x14054b780
// std::unique_ptr<ConsoleData,std::default_delete<ConsoleData> >::operator->   memory:1408
namespace f4m_14054b790 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14054b790 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t std_unique_ptr_op_arrow(Owner_14054b790* p) { return p->value; }
}   // namespace f4m_14054b790

// @f4 0x14054b790
// BSTArrayConstIterator<TESQuestTarget::REF_DATA *>::operator*   bstarray.inl:1602
namespace f4m_14054b7a0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14054b7a0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayConstIterator_op_times(Owner_14054b7a0* p) { return p->value; }
}   // namespace f4m_14054b7a0

// @f4 0x14054b7a0
// BSTArrayConstIterator<BSScript::Variable>::operator*   bstarray.inl:1602
namespace f4m_14054b7b0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14054b7b0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayConstIterator_op_times_2(Owner_14054b7b0* p) { return p->value; }
}   // namespace f4m_14054b7b0

// @f4 0x14054b7b0
// BSTArrayIterator<BGSLocation *>::operator*   bstarray.inl:1707
namespace f4m_14054b7c0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14054b7c0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayIterator_op_times(Owner_14054b7c0* p) { return p->value; }
}   // namespace f4m_14054b7c0

// @f4 0x14054b7c0
// BSTArrayIterator<TESQuestTarget *>::operator*   bstarray.inl:1707
namespace f4m_14054b7d0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14054b7d0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayIterator_op_times_2(Owner_14054b7d0* p) { return p->value; }
}   // namespace f4m_14054b7d0

// @f4 0x14054b800
// std::unique_ptr<ConsoleData,std::default_delete<ConsoleData> >::operator*   memory:1403
namespace f4m_14054b810 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14054b810 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t std_unique_ptr_op_times(Owner_14054b810* p) { return p->value; }
}   // namespace f4m_14054b810

// @f4 0x14054b890
// BSTArrayConstIterator<TESQuestTarget::REF_DATA *>::operator++   bstarray.inl:1627
namespace f4m_14054b8a0 {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayConstIterator_op_increment(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_14054b8a0

// @f4 0x14054b8a0
// BSTArrayConstIterator<BSScript::Variable>::operator++   bstarray.inl:1627
namespace f4m_14054b8b0 {
struct Obj {
    unsigned __int64 m_value;
};
Obj* BSTArrayConstIterator_op_increment_2(Obj* self) { self->m_value += 0x10; return self; }
}   // namespace f4m_14054b8b0

// @f4 0x14054b8b0
// BSTArrayIterator<BGSLocation *>::operator++   bstarray.inl:1729
namespace f4m_14054b8c0 {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayIterator_op_increment(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_14054b8c0

// @f4 0x14054b8c0
// BSTArrayIterator<TESQuestTarget *>::operator++   bstarray.inl:1729
namespace f4m_14054b8d0 {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayIterator_op_increment_2(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_14054b8d0

// @f4 0x14054b920
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFi   bstscattertable.h:829
namespace f4m_14054b930 {
struct Entry
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

struct Iterator
{
    uint8_t* current;
    uint8_t* end;
};

Iterator* BSTScatterTableBase_ConstIterator_op_increment_2(Iterator* object)
{
    uint8_t* end = object->end;
    do
    {
        object->current += 0x18;
    } while (object->current < end && ((Entry*)object->current)->unknown010 == 0);
    return object;
}
}   // namespace f4m_14054b930

// @f4 0x14054b960
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:829
namespace f4m_14054b970 {
struct Entry
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

struct Iterator
{
    uint8_t* current;
    uint8_t* end;
};

Iterator* BSTScatterTableBase_ConstIterator_op_increment_4(Iterator* object)
{
    uint8_t* end = object->end;
    do
    {
        object->current += 0x18;
    } while (object->current < end && ((Entry*)object->current)->unknown010 == 0);
    return object;
}
}   // namespace f4m_14054b970

// @f4 0x14054c2a0
// BSStaticStringT<512>::operator+=   bsstring.h:978
namespace f4m_14054c2b0 {
void BSStringT_op_add(void* apThis);

void* BSStaticStringT_op_add(void* apThis)
{
	BSStringT_op_add(apThis);
	return apThis;
}
}   // namespace f4m_14054c2b0

// @f4 0x14054c2c0
// BSStaticStringT<1024>::operator+=   bsstring.h:978
namespace f4m_14054c2d0 {
void BSStringT_op_add_2(void* apThis);

void* BSStaticStringT_op_add_2(void* apThis)
{
	BSStringT_op_add_2(apThis);
	return apThis;
}
}   // namespace f4m_14054c2d0

// @f4 0x14054c2e0
// BSStringT<char,512,FixedLengthMemoryManagementPol>::operator+=   bsstring.h:869
namespace f4m_14054c2f0 {
// A string with a 512-byte inline buffer: the text pointer, a cached length (0xFFFF when not known) and the
// capacity.
struct BufferedString {
    char buffer[0x200];   // 000
    char* text;           // 200
    uint16_t length;      // 208
    uint16_t capacity;    // 20A
};

void BSStringT_Set(BufferedString* string, const char* text, size_t size);  // sets the text with room for a size

// The string's length (counted when not cached).
inline uint32_t BufferedLength(const BufferedString* string)
{
    return string->length == 0xFFFF ? static_cast<uint32_t>(strlen(string->text)) : string->length;
}

// src: reasoned name (appends to a buffered string; the real name is not known yet).
// Appends text: grows the string when the result does not fit (cutting it to the new capacity), copies the text in
// (with an overlap-safe move when the text lies inside the string) and caches the new length. Returns the string.
BufferedString* BSStringT_op_add(BufferedString* string, const char* text)
{
    if (text) {
        size_t count = strlen(text);
        size_t total = BufferedLength(string) + count;
        size_t capacity = string->capacity;
        if (total >= capacity) {
            BSStringT_Set(string, string->text, total);
            capacity = string->capacity;
            const size_t last = capacity - 1;
            total = total < last ? total : last;
            count = total - BufferedLength(string);
        }
        if (string->text) {
            const uint32_t length = BufferedLength(string);
            char* end = string->text + length;
            const size_t room = capacity - length;
            const size_t copied = room < count ? room : count;
            if (text + count > end && string->text + copied > text) {
                memmove_s(end, copied, text, count);
            } else {
                memcpy_s(end, copied, text, count);
            }
            string->text[total] = 0;
            string->length = static_cast<uint16_t>(total <= 0xFFFF ? total : 0xFFFF);
        } else {
            BSStringT_Set(string, text, 0);
        }
    }
    return string;
}
}   // namespace f4m_14054c2f0

// @f4 0x14054c470
// BSStringT<char,1024,FixedLengthMemoryManagementPol>::operator+=   bsstring.h:869
namespace f4m_14054c480 {
// A string with a 1024-byte inline buffer: the text pointer, a cached length (0xFFFF when not known) and the
// capacity.
struct BufferedString1024 {
    char buffer[0x400];   // 000
    char* text;           // 400
    uint16_t length;      // 408
    uint16_t capacity;    // 40A
};

void BSStringT_Set_2(BufferedString1024* string, const char* text, size_t size);  // sets the text with room for a size

// The string's length (counted when not cached).
inline uint32_t BufferedLength1024(const BufferedString1024* string)
{
    return string->length == 0xFFFF ? static_cast<uint32_t>(strlen(string->text)) : string->length;
}

// src: reasoned name (appends to a 1024-byte buffered string; the real name is not known yet).
// Appends text: grows the string when the result does not fit (cutting it to the new capacity), copies the text in
// (with an overlap-safe move when the text lies inside the string) and caches the new length. Returns the string.
BufferedString1024* BSStringT_op_add_2(BufferedString1024* string, const char* text)
{
    if (text) {
        size_t count = strlen(text);
        size_t total = BufferedLength1024(string) + count;
        size_t capacity = string->capacity;
        if (total >= capacity) {
            BSStringT_Set_2(string, string->text, total);
            capacity = string->capacity;
            const size_t last = capacity - 1;
            total = total < last ? total : last;
            count = total - BufferedLength1024(string);
        }
        if (string->text) {
            const uint32_t length = BufferedLength1024(string);
            char* end = string->text + length;
            const size_t room = capacity - length;
            const size_t copied = room < count ? room : count;
            if (text + count > end && string->text + copied > text) {
                memmove_s(end, copied, text, count);
            } else {
                memcpy_s(end, copied, text, count);
            }
            string->text[total] = 0;
            string->length = static_cast<uint16_t>(total <= 0xFFFF ? total : 0xFFFF);
        } else {
            BSStringT_Set_2(string, text, 0);
        }
    }
    return string;
}
}   // namespace f4m_14054c480

// @f4 0x14054d840
// BSTSmartPointerIntrusiveRefCount<BSScript::Object>::Acquire   bstsmartpointer.h:416
namespace f4m_14054d850 {
void BSScript_Object_IncRef(void*);

void* BSTSmartPointerIntrusiveRefCount_Acquire(void* apArg1)
{
    if (apArg1 != 0)
    {
        BSScript_Object_IncRef(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14054d850

// @f4 0x14054d880
// BSTArray<BSTriShape *,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_14054d890 {
struct Object;
struct Arg1;
struct Elem2_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Arg1
{
	unsigned __int64 u0;
};

struct Elem2_8
{
	unsigned __int64 u0;
};



unsigned int BSTArray_Add_5(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, v0, 8);
	Elem2_8* v1 = (Elem2_8*)&((Elem2_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = apArg1->u0;
	}
	return r0;
}
}   // namespace f4m_14054d890

// @f4 0x14054da70
// BSTArray<std::unique_ptr<UIMessage,std::default_delete<UIMessage> >,BSTSmallArrayHeapAllocator<512> >::Add   bstarray.inl:602
namespace f4m_14054da80 {
// The inline-or-heap block of a BSTSmallArray: bit 31 of the capacity word says the items live in the local buffer.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* heap;
        char local[N];
    };
};

// An owning pointer that hands its object over when moved.
struct OwnedPointer {
    OwnedPointer(OwnedPointer& other) : object(other.Release()) {}

    void* Release()
    {
        void* released = object;
        object = 0;
        return released;
    }

    void* object;
};

struct OwnedPointerSmallArray : BSTSmallArrayHeapAllocator<0x200>, BSTArrayBase {
    OwnedPointer* GetData() { return (capacity & 0x80000000) ? reinterpret_cast<OwnedPointer*>(local) : static_cast<OwnedPointer*>(heap); }

    uint32_t BSTArray_Add_8(OwnedPointer& item);
};

// Appends an item, taking its object over, and returns the new item's index.
uint32_t OwnedPointerSmallArray::BSTArray_Add_8(OwnedPointer& item)
{
    uint32_t currentCapacity = capacity & 0x7FFFFFFF;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x200> > functor(this);
    uint32_t index = AddUninitialized(functor, currentCapacity, sizeof(OwnedPointer));
    new (GetData() + index) OwnedPointer(item);
    return index;
}
}   // namespace f4m_14054da80

// @f4 0x14054daf0
// BSTArray<BSScript::Variable,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_14054db00 {
extern void* DAT_142c49db8;
extern void* DAT_142c496c8;

extern uint32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);
extern void BSScript_Variable_Assign(void*, void*);

struct Functor_14054db00 {
    void* vftable;
    void* allocator;
};

struct Elem_14054db00 {
    uint64_t m_o0;
    uint64_t m_o8;
};

struct Obj_14054db00 {
    uint64_t m_o0;
    Elem_14054db00* m_o8;
    uint32_t m_o10;
    uint32_t m_o14;
    uint8_t m_o18[1];
};

uint32_t BSTArray_Add_9(Obj_14054db00* self, void* src) {
    Functor_14054db00 functor;
    functor.vftable = &DAT_142c49db8;
    functor.allocator = self;
    uint32_t idx = BSTArrayBase_AddUninitialized(self->m_o18, &functor, self->m_o10, 0x10);
    functor.vftable = &DAT_142c496c8;
    if (idx != 0xFFFFFFFF) {
        Elem_14054db00* elem = self->m_o8 + idx;
        if (elem) {
            elem->m_o0 = 0;
            *(uint32_t*)&elem->m_o0 = 0;
            elem->m_o8 = 0;
            BSScript_Variable_Assign(elem, src);
        }
    }
    return idx;
}
}   // namespace f4m_14054db00

// @f4 0x14054db90
// BSTArray<BSTriShape *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14054dba0 {
struct BSTriShape;  // BSTriShape
class ScrapHeap;

// BSTArray<BSTriShape*, BSScrapArrayAllocator>
struct BSTriShapePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTriShapePtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTriShape*));
}
}   // namespace f4m_14054dba0

// @f4 0x14054dcd0
// BSTArray<std::unique_ptr<UIMessage,std::default_delete<UIMessage> >,BSTSmallArrayHeapAllocator<512> >::AddUninitialized   bstarray.inl:731
namespace f4m_14054dce0 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x200>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x200> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_14054dce0

// @f4 0x14054dd10
// BSTArray<BSScript::Variable,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14054dd20 {
struct BSScript_Variable;  // BSScript::Variable
class ScrapHeap;

// BSTArray<BSScript::Variable, BSScrapArrayAllocator>
struct BSScript_VariableArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSScript_VariableArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSScript::Variable) */);
}
}   // namespace f4m_14054dd20

// @f4 0x14054dd50
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,BSFixedString,BSTSetKeyValuePolicy> >::Allocate   bstscattertable.h:1665
namespace f4m_14054dd60 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_14054dd60

// @f4 0x14054df10
// BSTArray<BSTriShape *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14054df20 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_2(bool enable);
};

void NiCamera::BSTArray_Clear_2(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14054df20

// @f4 0x14054e100
// BSTArray<BSTSmartPointer<BSScript::PropertyGroupInfo,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14054e110 {
// An array element carries its reference count at +0 and is destroyed by a
// plain (non-virtual) routine.  src: reasoned from the call site
class RefCountedElement {
public:
    volatile long refCount;   // +0x00
};

// Array header: block at +0, capacity at +8, element count at +0x10.
struct ElementArray : BSTArrayHeapAllocator, BSTArrayBase {};

void BSScript_PropertyGroupInfo_dtor(RefCountedElement* element);
extern void MemoryManager_UpdateInitState(unsigned char* heap, int* state);
extern void MemoryManager_Deallocate(unsigned char* heap, void* block, void* flags);
extern unsigned char DAT_1438cc980;
extern int DAT_1438cce00;

void BSTArray_Clear(ElementArray* self, bool freeMemory)
{
    RefCountedElement** items = static_cast<RefCountedElement**>(self->data);
    if (items != nullptr) {
        uint32_t count = self->size;
        if (count != 0) {
            uint64_t i = count;
            do {
                RefCountedElement* element = *items;
                if (element != nullptr) {
                    if (_InterlockedDecrement(&element->refCount) == 0) {
                        BSScript_PropertyGroupInfo_dtor(element);
                        if (DAT_1438cce00 != 2) {
                            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                        }
                        MemoryManager_Deallocate(&DAT_1438cc980, element, nullptr);
                    }
                }
                ++items;
            } while (--i != 0);
        }
        if (freeMemory) {
            self->Deallocate();
        }
        self->size = 0;
    }
}
}   // namespace f4m_14054e110

// @f4 0x14054e1b0
// BSTArray<BSScript::Variable,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14054e1c0 {
extern "C" void BSScript_Variable_Cleanup(void*);
extern "C" void BSScrapArrayAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
};
struct Arr {
    uint64_t u0;
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear_6(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSScript_Variable_Cleanup(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSScrapArrayAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_14054e1c0

// @f4 0x14054e220
// BSTObjectArena<BSInputEnableManager::ActiveDisableLayerInfo,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_14054e230 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Item_14054e230 {
    uint64_t unk00;
    void* str;
    uint64_t unk10;

    ~Item_14054e230() {
        BSFixedString_dtor(&str);
    }
};

struct Page_14054e230 {
    Item_14054e230 items[32];
    Page_14054e230* next;
};

struct ChunkQueue_14054e230 {
    uint64_t unk00;
    Page_14054e230* head;
    Page_14054e230** tailNext;
    Page_14054e230* tail;
    Page_14054e230* freeList;
    Item_14054e230* headPtr;
    Item_14054e230* curItem;
    uint32_t count;

    void PopFrontPage(Page_14054e230* cur, Page_14054e230* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys remaining items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue_14054e230::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_14054e230();
        Page_14054e230* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_14054e230* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_14054e230

// @f4 0x14054e380
// BSTObjectArena<BSInputEnableManager::ActiveDisableLayerInfo,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_14054e390 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSTObjectArena_RemoveHeadPage(void* self, uint8_t flag);

struct Cls_14054e390 {
    uint8_t unk00[8];
    void* f08;
    uint8_t unk10[0x20];
    void* f30;
    int32_t f38;
};

extern "C" void BSTObjectArena_ClearFront(Cls_14054e390* self, uint8_t flag)
{
    BSFixedString_dtor(static_cast<uint8_t*>(self->f30) + 8);
    uint8_t* end = static_cast<uint8_t*>(self->f08) + 0x300;
    self->f30 = static_cast<uint8_t*>(self->f30) + 0x18;
    if (self->f30 >= end) {
        BSTObjectArena_RemoveHeadPage(self, flag);
    }
    --self->f38;
}
}   // namespace f4m_14054e390

// @f4 0x14054e3e0
// BSTArray<BSFixedString,BSScrapArrayAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_14054e3f0 {
// BSFixedString (8 bytes)
struct BSFixedString {
    // BSFixedString::BSFixedString  // src: modding community (Buffout 4 PDB)
    void BSFixedString_ctor();

    uint8_t bytes[8];
};
class ScrapHeap;

// BSTArray<BSFixedString, BSScrapArrayAllocator>
struct BSFixedStringArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t start, uint32_t count);  // BSTArray::ConstructDefaultItems  // src: modding community (Buffout 4 PDB)
};

// Default-constructs count items from start, in place (placement new: the address is tested for null first).
void BSFixedStringArrayScrap::ConstructDefaultItems(uint32_t start, uint32_t count)
{
    BSFixedString* item = &static_cast<BSFixedString*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        if (item) {
            item->BSFixedString_ctor();
        }
        ++item;
    }
}
}   // namespace f4m_14054e3f0

// @f4 0x14054e460
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSFixedString,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedSt   bstscattertable.h:209
namespace f4m_14054e470 {
// The fixed-string copy constructor.  src: RTTI (BSFixedString)
extern "C" void BSFixedString_ctor_3(void* pDest, const void* pSource);

// The object holding a fixed string and a pointer.  src: reasoned name
struct Object {
    uint8_t m_kField00[0x08];   // +0x00
    void* m_pField08;           // +0x08
};

// Initialises the object when it is present.  src: reasoned name
void BSTScatterTableKernel_ConstructEntry(Object* self, void* pField08, const void* pName)
{
    if (self == NULL)
        return;

    BSFixedString_ctor_3(self->m_kField00, pName);
    self->m_pField08 = pField08;
}
}   // namespace f4m_14054e470

// @f4 0x14054e720
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,BSFixedString,BSTSetKeyValuePolicy> >::Deallocate   bstscattertable.h:1666
namespace f4m_14054e730 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14054e730

// @f4 0x14054e990
// BSTArray<BSTSmartPointer<BSScript::PropertyGroupInfo,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14054e9a0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The engine's heap, set up on first use.
inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct SharedData;
void BSScript_PropertyGroupInfo_dtor(SharedData* data);

// Shared, counted data kept on the engine's heap.
struct SharedData {
    ~SharedData() { BSScript_PropertyGroupInfo_dtor(this); }

    void operator delete(void* block) { MemoryManager_Deallocate(GetMemoryManager(), block, false); }

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            this->~SharedData();
            operator delete(this);
        }
    }

    volatile long refCount;
};

// Counted pointer to the shared data.
struct SharedDataPointer {
    ~SharedDataPointer()
    {
        if (data) {
            data->DecRef();
        }
    }

    SharedData* data;
};

// The storage of an array of the pointers.
struct SharedDataArray {
    void BSTArray_DestructItems_2(uint32_t index, uint32_t count);

    SharedDataPointer* data;
};

// Ends count elements starting at an index, dropping their references.
void SharedDataArray::BSTArray_DestructItems_2(uint32_t index, uint32_t count)
{
    SharedDataPointer* item = &data[index];
    for (uint32_t i = 0; i < count; ++i) {
        item->~SharedDataPointer();
        ++item;
    }
}
}   // namespace f4m_14054e9a0

// @f4 0x14054ea10
// BSTArray<BSScript::Variable,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14054ea20 {
// BSScript::Variable (16 bytes)
struct BSScript_Variable {
    // BSScript::Variable::~Variable  // src: modding community (Buffout 4 PDB)
    void BSScript_Variable_Cleanup();

    uint8_t bytes[16];
};
class ScrapHeap;

// BSTArray<BSScript::Variable, BSScrapArrayAllocator>
struct BSScript_VariableArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSScript_VariableArrayScrap::DestructItems(uint32_t start, uint32_t count)
{
    BSScript_Variable* item = &static_cast<BSScript_Variable*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->BSScript_Variable_Cleanup();
        ++item;
    }
}
}   // namespace f4m_14054ea20

// @f4 0x14054ed80
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> > >::FlushReleaseQueue   bsresourceentrydb.h:966
namespace f4m_14054ed90 {
extern "C" void BSResource_EntryBucketQueue_Process(void* arg1, void* arg2);

extern "C" void BSResource_EntryDBBase_FlushReleaseQueue(void* self)
{
    void* ptr = self;
    BSResource_EntryBucketQueue_Process((uint8_t*)self + 0x22600, &ptr);
}
}   // namespace f4m_14054ed90

// @f4 0x14054eda0
// BSResource::EntryDB<BSTextureDB::DBTraits>::FlushReleases   bsresourceentrydb.h:1700
namespace f4m_14054edb0 {
extern "C" void BSResource_EntryBucketQueue_Process(void* self, void* ptr);

extern "C" void BSResource_EntryDB_FlushReleases(void* self, uint8_t flag)
{
    if (flag) {
        uint8_t* base = reinterpret_cast<uint8_t*>(self) + 0x100;
        uint8_t* p = base + 0x22600;
        uint64_t count = 0x40;
        do {
            BSResource_EntryBucketQueue_Process(p, &base);
            --count;
        } while (count != 0);
    } else {
        uint8_t* base = reinterpret_cast<uint8_t*>(self) + 0x100;
        BSResource_EntryBucketQueue_Process(base + 0x22600, &base);
    }
}
}   // namespace f4m_14054edb0

// @f4 0x14054ef10
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,TESForm *,BSTDefaultScatterTable<BSFixedString,TESForm *> > >::GetAt   bsthashmap.h:388
namespace f4m_14054ef20 {
void BSFixedString_op_assign(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void BSTHashMapBase_GetAt(void* object, HandleData* handle, void* source, void** result)
{
    if (handle->target != NULL)
    {
        BSFixedString_op_assign(source, handle->target);
        *result = handle->target->unknown008;
    }
}
}   // namespace f4m_14054ef20

// @f4 0x14054ef50
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFi   bstscattertable.h:1406
namespace f4m_14054ef60 {
void BSFixedString_op_assign(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void BSTScatterTableBase_GetAtImpl(void* object, HandleData* handle, void* source, void** result)
{
    if (handle->target != NULL)
    {
        BSFixedString_op_assign(source, handle->target);
        *result = handle->target->unknown008;
    }
}
}   // namespace f4m_14054ef60

// @f4 0x14054f010
// BSSimpleList<TESQuestStageItem *>::GetItem   bssimplelist.inl:80
namespace f4m_14054f020 {
// Returns the object itself.
void* BSSimpleList_GetItem(void* self) { return self; }
}   // namespace f4m_14054f020

// @f4 0x14054f0a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSFixedString,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedSt   bstscattertable.h:236
namespace f4m_14054f0b0 {
struct FUN_14054f0b0_Entry {
    uint64_t key;
    uint64_t next;
};

struct FUN_14054f0b0_Table {
    uint32_t reserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// Takes a free slot from the table by walking its free cursor backwards; returns null when none are free.
FUN_14054f0b0_Entry* BSTScatterTableKernel_GetNewEntry(FUN_14054f0b0_Table* table, FUN_14054f0b0_Entry* entries)
{
    FUN_14054f0b0_Entry* result = 0;
    if (table->freeCount) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            FUN_14054f0b0_Entry* entry = &entries[table->freeCursor];
            if (entry->next == 0) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_14054f0b0

// @f4 0x14054f0f0
// BSSimpleList<TESQuestStageItem *>::GetNext   bssimplelist.inl:86
namespace f4m_14054f100 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSSimpleList_GetNext(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14054f100

// @f4 0x14054f120
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BS   bstscattertable.h:171
namespace f4m_14054f130 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* BSTScatterTableKernel_GetOccupied_2(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_14054f130

// @f4 0x14054f160
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:171
namespace f4m_14054f170 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* BSTScatterTableKernel_GetOccupied_4(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_14054f170

// @f4 0x14054f240
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSFixedString,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedSt   bstscattertable.h:217
namespace f4m_14054f250 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_14054f250

// @f4 0x14054f260
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSFixedString,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedSt   bstscattertable.h:213
namespace f4m_14054f270 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_14054f270

// @f4 0x14054f3b0
// BSTArray<BSTriShape *,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_14054f3c0 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray14054f3c0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray14054f3c0::BSTArray_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_14054f3c0

// @f4 0x14054f4f0
// BSTArray<BSScript::Variable,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_14054f500 {
struct DispatchView14054f500 { const void* dispatch; void* receiver; };
extern const char DAT_142c49db8[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView14054f500* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve_6(void* self, uint32_t index)
{
    DispatchView14054f500 view = { DAT_142c49db8, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x18, &view, index, 0x10);
}
}   // namespace f4m_14054f500

// @f4 0x14054f5d0
// BSTArray<BSScript::Variable,BSScrapArrayAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_14054f5e0 {
class BSScrapArrayAllocator {
public:
    void* unk0;
    void* data;
    uint32_t capacity;
};

union VariableValue {
    void* ptr;
    uint32_t num;
};

struct Variable {
    VariableValue value;
    void* next;
};

class BSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

bool BSTArrayBase_InitialReserve(void*, void*, int, int);

bool BSTArray_InitialSetup_2(BSTArray* self, unsigned int aiReserveSize, unsigned int aiInitialSize)
{
    unsigned int maxSize = aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize;
    self->size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(self);
    bool result = BSTArrayBase_InitialReserve(&self->size, &functor, maxSize, 16);
    if (result && aiInitialSize != 0)
    {
        Variable* p = (Variable*)self->data;
        uint64_t count = aiInitialSize;
        do
        {
            if (p != nullptr)
            {
                p->value.ptr = nullptr;
                (&p->value.num)[0] = 0;
                p->next = nullptr;
            }
            p = (Variable*)((uint8_t*)p + 16);
        } while (--count != 0);
        self->size = aiInitialSize;
    }
    return result;
}
}   // namespace f4m_14054f5e0

// @f4 0x14054f720
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSFixedString,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedSt   bstscattertable.h:148
namespace f4m_14054f730 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_14054f730

// @f4 0x14054f740
// SettingCollection<Setting>::Open   setting.h:387
namespace f4m_14054f750 {
extern "C" __declspec(dllimport) int __stdcall strcpy_s(char* dest, size_t destSize, const char* src);
extern "C" void* imp_strcpy_s;

struct Cls_14054f750 {
    void* vtable;
    char buf[0x104];
};

extern "C" void SettingCollection_Open(Cls_14054f750* self, const char* src, uint8_t flag)
{
    if (src != nullptr) {
        if (src != self->buf) {
            strcpy_s(self->buf, 0x104, src);
        }
    } else {
        self->buf[0] = 0;
    }
    void** vt = *reinterpret_cast<void***>(self);
    typedef void (*Fn)(Cls_14054f750*, uint8_t);
    Fn fn = reinterpret_cast<Fn>(vt[5]);
    fn(self, flag);
}
}   // namespace f4m_14054f750

// @f4 0x14054f950
// BSTObjectArena<BSInputEnableManager::ActiveDisableLayerInfo,BSTObjectArenaScrapAlloc,32>::QEmpty   bstobjectarena.h:157
namespace f4m_14054f960 {
class NiAVObject {
public:
    bool BSTObjectArena_QEmpty();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::BSTObjectArena_QEmpty()
{
    return flags == 0;
}
}   // namespace f4m_14054f960

// @f4 0x14054fac0
// BSTSingletonSDMBase<BSTSDMTraits<BGSLOSGenerator,BSTSingletonSDMOpStaticBuffer<BGSLOSGenerator> > >::QInitialized   bstsingleton.h:98
namespace f4m_14054fad0 {
extern void* DAT_1459da1f0;

bool BSTSingletonSDMBase_QInitialized()
{
    return DAT_1459da1f0 != 0;
}
}   // namespace f4m_14054fad0

// @f4 0x14054fad0
// BSTSingletonSDMBase<BSTSDMTraits<CombatDebugManager,BSTSingletonSDMOpStaticBuffer<CombatDebugManager> > >::QInitialized   bstsingleton.h:98
namespace f4m_14054fae0 {
extern void* DAT_1459da200;

bool BSTSingletonSDMBase_QInitialized_2()
{
    return DAT_1459da200 != 0;
}
}   // namespace f4m_14054fae0

// @f4 0x14054fae0
// BSTSingletonSDMBase<BSTSDMTraits<NavMeshCoverGenerator,BSTSingletonSDMOpStaticBuffer<NavMeshCoverGenerator> > >::QInitialized   bstsingleton.h:98
namespace f4m_14054faf0 {
extern void* DAT_1459da1f8;

bool BSTSingletonSDMBase_QInitialized_3()
{
    return DAT_1459da1f8 != 0;
}
}   // namespace f4m_14054faf0

// @f4 0x14054faf0
// BSTSingletonSDM<BGSLOSGenerator,BSTSingletonSDMOpStaticBuffer>::QInstance   bstsingleton.h:200
namespace f4m_14054fb00 {
extern void* DAT_1459da1f0;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da1f0.
void* BSTSingletonSDM_QInstance()
{
    return DAT_1459da1f0;
}
}   // namespace f4m_14054fb00

// @f4 0x14054fb00
// BSTSingletonSDM<CombatDebugManager,BSTSingletonSDMOpStaticBuffer>::QInstance   bstsingleton.h:200
namespace f4m_14054fb10 {
extern void* DAT_1459da200;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da200.
void* BSTSingletonSDM_QInstance_2()
{
    return DAT_1459da200;
}
}   // namespace f4m_14054fb10

// @f4 0x14054fb10
// BSTSingletonSDM<ControlMap,BSTSingletonSDMOpStaticBuffer>::QInstance   bstsingleton.h:200
namespace f4m_14054fb20 {
extern void* DAT_1459da210;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da210.
void* BSTSingletonSDM_QInstance_3()
{
    return DAT_1459da210;
}
}   // namespace f4m_14054fb20

// @f4 0x14054fb20
// BSTSingletonSDM<GameScript::DistanceEventHandler,BSTSingletonSDMOpStaticBuffer>::QInstance   bstsingleton.h:200
namespace f4m_14054fb30 {
extern void* DAT_1459da220;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da220.
void* BSTSingletonSDM_QInstance_4()
{
    return DAT_1459da220;
}
}   // namespace f4m_14054fb30

// @f4 0x14054fb30
// BSTSingletonSDM<GameScript::LOSEventHandler,BSTSingletonSDMOpStaticBuffer>::QInstance   bstsingleton.h:200
namespace f4m_14054fb40 {
extern void* DAT_1459da228;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da228.
void* BSTSingletonSDM_QInstance_5()
{
    return DAT_1459da228;
}
}   // namespace f4m_14054fb40

// @f4 0x14054fb40
// BSTSingletonSDM<NavMeshCoverGenerator,BSTSingletonSDMOpStaticBuffer>::QInstance   bstsingleton.h:200
namespace f4m_14054fb50 {
extern void* DAT_1459da1f8;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da1f8.
void* BSTSingletonSDM_QInstance_6()
{
    return DAT_1459da1f8;
}
}   // namespace f4m_14054fb50

// @f4 0x14054fb50
// BSTSingletonSDM<PlayerControls,BSTSingletonSDMOpStaticBuffer>::QInstance   bstsingleton.h:200
namespace f4m_14054fb60 {
extern void* DAT_1459da218;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da218.
void* BSTSingletonSDM_QInstance_7()
{
    return DAT_1459da218;
}
}   // namespace f4m_14054fb60

// @f4 0x14054fb60
// BSTSingletonSDM<GameScript::TimerEventHandler,BSTSingletonSDMOpStaticBuffer>::QInstance   bstsingleton.h:200
namespace f4m_14054fb70 {
extern void* DAT_1459da230;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da230.
void* BSTSingletonSDM_QInstance_8()
{
    return DAT_1459da230;
}
}   // namespace f4m_14054fb70

// @f4 0x14054fb70
// BSTSingletonSDM<UISaveLoadManager,BSTSingletonSDMOpStaticBuffer>::QInstance   bstsingleton.h:200
namespace f4m_14054fb80 {
extern void* DAT_1459da208;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da208.
void* BSTSingletonSDM_QInstance_9()
{
    return DAT_1459da208;
}
}   // namespace f4m_14054fb80

// @f4 0x14054fb80
// BSTSingletonSDMBase<BSTSDMTraits<BGSLOSGenerator,BSTSingletonSDMOpStaticBuffer<BGSLOSGenerator> > >::QInstance   bstsingleton.h:138
namespace f4m_14054fb90 {
extern void* DAT_1459da1f0;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da1f0.
void* BSTSingletonSDMBase_QInstance()
{
    return DAT_1459da1f0;
}
}   // namespace f4m_14054fb90

// @f4 0x14054fb90
// BSTSingletonSDMBase<BSTSDMTraits<CombatDebugManager,BSTSingletonSDMOpStaticBuffer<CombatDebugManager> > >::QInstance   bstsingleton.h:138
namespace f4m_14054fba0 {
extern void* DAT_1459da200;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da200.
void* BSTSingletonSDMBase_QInstance_2()
{
    return DAT_1459da200;
}
}   // namespace f4m_14054fba0

// @f4 0x14054fba0
// BSTSingletonSDMBase<BSTSDMTraits<ControlMap,BSTSingletonSDMOpStaticBuffer<ControlMap> > >::QInstance   bstsingleton.h:138
namespace f4m_14054fbb0 {
extern void* DAT_1459da210;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da210.
void* BSTSingletonSDMBase_QInstance_3()
{
    return DAT_1459da210;
}
}   // namespace f4m_14054fbb0

// @f4 0x14054fbb0
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::DistanceEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::DistanceEventHandler> > >::QInstance   bstsingleton.h:138
namespace f4m_14054fbc0 {
extern void* DAT_1459da220;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da220.
void* BSTSingletonSDMBase_QInstance_4()
{
    return DAT_1459da220;
}
}   // namespace f4m_14054fbc0

// @f4 0x14054fbc0
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::LOSEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::LOSEventHandler> > >::QInstance   bstsingleton.h:138
namespace f4m_14054fbd0 {
extern void* DAT_1459da228;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da228.
void* BSTSingletonSDMBase_QInstance_5()
{
    return DAT_1459da228;
}
}   // namespace f4m_14054fbd0

// @f4 0x14054fbd0
// BSTSingletonSDMBase<BSTSDMTraits<NavMeshCoverGenerator,BSTSingletonSDMOpStaticBuffer<NavMeshCoverGenerator> > >::QInstance   bstsingleton.h:138
namespace f4m_14054fbe0 {
extern void* DAT_1459da1f8;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da1f8.
void* BSTSingletonSDMBase_QInstance_6()
{
    return DAT_1459da1f8;
}
}   // namespace f4m_14054fbe0

// @f4 0x14054fbe0
// BSTSingletonSDMBase<BSTSDMTraits<PlayerControls,BSTSingletonSDMOpStaticBuffer<PlayerControls> > >::QInstance   bstsingleton.h:138
namespace f4m_14054fbf0 {
extern void* DAT_1459da218;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da218.
void* BSTSingletonSDMBase_QInstance_7()
{
    return DAT_1459da218;
}
}   // namespace f4m_14054fbf0

// @f4 0x14054fbf0
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::TimerEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::TimerEventHandler> > >::QInstance   bstsingleton.h:138
namespace f4m_14054fc00 {
extern void* DAT_1459da230;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da230.
void* BSTSingletonSDMBase_QInstance_8()
{
    return DAT_1459da230;
}
}   // namespace f4m_14054fc00

// @f4 0x14054fc00
// BSTSingletonSDMBase<BSTSDMTraits<UISaveLoadManager,BSTSingletonSDMOpStaticBuffer<UISaveLoadManager> > >::QInstance   bstsingleton.h:138
namespace f4m_14054fc10 {
extern void* DAT_1459da208;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da208.
void* BSTSingletonSDMBase_QInstance_9()
{
    return DAT_1459da208;
}
}   // namespace f4m_14054fc10

// @f4 0x14054fc10
// BSTSingletonSDMBase<BSTSDMTraits<BGSLOSGenerator,BSTSingletonSDMOpStaticBuffer<BGSLOSGenerator> > >::QInstancePtr   bstsingleton.h:81
namespace f4m_14054fc20 {
extern void* DAT_1459da1f0;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459da1f0.
void* BSTSingletonSDMBase_QInstancePtr()
{
    return &DAT_1459da1f0;
}
}   // namespace f4m_14054fc20

// @f4 0x14054fc20
// BSTSingletonSDMBase<BSTSDMTraits<CombatDebugManager,BSTSingletonSDMOpStaticBuffer<CombatDebugManager> > >::QInstancePtr   bstsingleton.h:81
namespace f4m_14054fc30 {
extern void* DAT_1459da200;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459da200.
void* BSTSingletonSDMBase_QInstancePtr_2()
{
    return &DAT_1459da200;
}
}   // namespace f4m_14054fc30

// @f4 0x14054fc30
// BSTSingletonSDMBase<BSTSDMTraits<ControlMap,BSTSingletonSDMOpStaticBuffer<ControlMap> > >::QInstancePtr   bstsingleton.h:81
namespace f4m_14054fc40 {
extern void* DAT_1459da210;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459da210.
void* BSTSingletonSDMBase_QInstancePtr_3()
{
    return &DAT_1459da210;
}
}   // namespace f4m_14054fc40

// @f4 0x14054fc40
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::DistanceEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::DistanceEventHandler> > >::QInstancePtr   bstsingleton.h:81
namespace f4m_14054fc50 {
extern void* DAT_1459da220;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459da220.
void* BSTSingletonSDMBase_QInstancePtr_4()
{
    return &DAT_1459da220;
}
}   // namespace f4m_14054fc50

// @f4 0x14054fc50
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::LOSEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::LOSEventHandler> > >::QInstancePtr   bstsingleton.h:81
namespace f4m_14054fc60 {
extern void* DAT_1459da228;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459da228.
void* BSTSingletonSDMBase_QInstancePtr_5()
{
    return &DAT_1459da228;
}
}   // namespace f4m_14054fc60

// @f4 0x14054fc60
// BSTSingletonSDMBase<BSTSDMTraits<NavMeshCoverGenerator,BSTSingletonSDMOpStaticBuffer<NavMeshCoverGenerator> > >::QInstancePtr   bstsingleton.h:81
namespace f4m_14054fc70 {
extern void* DAT_1459da1f8;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459da1f8.
void* BSTSingletonSDMBase_QInstancePtr_6()
{
    return &DAT_1459da1f8;
}
}   // namespace f4m_14054fc70

// @f4 0x14054fc70
// BSTSingletonSDMBase<BSTSDMTraits<PlayerControls,BSTSingletonSDMOpStaticBuffer<PlayerControls> > >::QInstancePtr   bstsingleton.h:81
namespace f4m_14054fc80 {
extern void* DAT_1459da218;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459da218.
void* BSTSingletonSDMBase_QInstancePtr_7()
{
    return &DAT_1459da218;
}
}   // namespace f4m_14054fc80

// @f4 0x14054fc80
// BSTSingletonSDMBase<BSTSDMTraits<GameScript::TimerEventHandler,BSTSingletonSDMOpStaticBuffer<GameScript::TimerEventHandler> > >::QInstancePtr   bstsingleton.h:81
namespace f4m_14054fc90 {
extern void* DAT_1459da230;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459da230.
void* BSTSingletonSDMBase_QInstancePtr_8()
{
    return &DAT_1459da230;
}
}   // namespace f4m_14054fc90

// @f4 0x14054fc90
// BSTSingletonSDMBase<BSTSDMTraits<UISaveLoadManager,BSTSingletonSDMOpStaticBuffer<UISaveLoadManager> > >::QInstancePtr   bstsingleton.h:81
namespace f4m_14054fca0 {
extern void* DAT_1459da208;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459da208.
void* BSTSingletonSDMBase_QInstancePtr_9()
{
    return &DAT_1459da208;
}
}   // namespace f4m_14054fca0

// @f4 0x14054fce0
// BSTScatterTableDefaultKVStorage<unsigned __int64,BSFixedString>::QKey   bstscattertable.h:1615
namespace f4m_14054fcf0 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey_3(void* self) { return self; }
}   // namespace f4m_14054fcf0

// @f4 0x14054fd10
// BSTScatterTableEntry<BSFixedString,BSFixedString,BSTSetKeyValuePolicy>::QKey   bstscattertable.h:77
namespace f4m_14054fd20 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_3(void* self) { return self; }
}   // namespace f4m_14054fd20

// @f4 0x14054fd30
// BSTScatterTableEntry<unsigned __int64,BSFixedString,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_14054fd40 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_5(void* self) { return self; }
}   // namespace f4m_14054fd40

// @f4 0x14054fd40
// BSTSetKeyValuePolicy<BSFixedString,BSFixedString>::QKey   bstset.h:32
namespace f4m_14054fd50 {
// Returns the object itself.
void* BSTSetKeyValuePolicy_QKey(void* self) { return self; }
}   // namespace f4m_14054fd50

// @f4 0x14054fd90
// BSStringT<char,512,FixedLengthMemoryManagementPol>::QLength   bsstring.h:514
namespace f4m_14054fda0 {
// src: reasoned — uses a cached length unless the word contains the scan
// sentinel.
uint64_t GetCachedTextLength256(const void *buffer) {
  const uint8_t *data = static_cast<const uint8_t *>(buffer);
  uint16_t length = *reinterpret_cast<const uint16_t *>(data + 0x208);
  if (length == 0xFFFF) {
    return static_cast<uint32_t>(
        strlen(*reinterpret_cast<const char *const *>(data + 0x200)));
  }
  return length;
}
}   // namespace f4m_14054fda0

// @f4 0x14054fdc0
// BSStringT<char,1024,FixedLengthMemoryManagementPol>::QLength   bsstring.h:514
namespace f4m_14054fdd0 {
// src: reasoned — uses a cached length unless the word contains the scan
// sentinel.
uint64_t GetCachedTextLength512(const void *buffer) {
  const uint8_t *data = static_cast<const uint8_t *>(buffer);
  uint16_t length = *reinterpret_cast<const uint16_t *>(data + 0x408);
  if (length == 0xFFFF) {
    return static_cast<uint32_t>(
        strlen(*reinterpret_cast<const char *const *>(data + 0x400)));
  }
  return length;
}
}   // namespace f4m_14054fdd0

// @f4 0x14054fdf0
// BSStringT<char,512,FixedLengthMemoryManagementPol>::QMaxLength   bsstring.h:516
namespace f4m_14054fe00 {
// src: REASONED reads an unsigned field at a fixed offset.
uint16_t ReadWordAt20A(const uint16_t* fields) {
    return fields[261];
}
}   // namespace f4m_14054fe00

// @f4 0x14054fe00
// BSStringT<char,1024,FixedLengthMemoryManagementPol>::QMaxLength   bsstring.h:516
namespace f4m_14054fe10 {
// src: REASONED reads an unsigned field at a fixed offset.
uint16_t ReadWordAt40A(const uint16_t* fields) {
    return fields[517];
}
}   // namespace f4m_14054fe10

// @f4 0x14054ffd0
// BSTObjectArena<BSInputEnableManager::ActiveDisableLayerInfo,BSTObjectArenaScrapAlloc,32>::QSize   bstobjectarena.h:154
namespace f4m_14054ffe0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14054ffe0 {
    uint8_t unknown0[56];
    int value;
};

// Reads the value through argument 1.
int BSTObjectArena_QSize(Owner_14054ffe0* p) { return p->value; }
}   // namespace f4m_14054ffe0

// @f4 0x140550050
// BSStringT<char,512,FixedLengthMemoryManagementPol>::QString   bsstring.h:698
namespace f4m_140550060 {
extern unsigned char DAT_142c4bb83[];

uint64_t BSStringT_QString(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x200);
    return (value1 != 0) ? value1 : reinterpret_cast<uintptr_t>(DAT_142c4bb83);
}
}   // namespace f4m_140550060

// @f4 0x140550070
// BSStringT<char,1024,FixedLengthMemoryManagementPol>::QString   bsstring.h:698
namespace f4m_140550080 {
extern unsigned char DAT_142c4bb83[];

uint64_t BSStringT_QString_2(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x400);
    return (value1 != 0) ? value1 : reinterpret_cast<uintptr_t>(DAT_142c4bb83);
}
}   // namespace f4m_140550080

// @f4 0x1405500a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSFixedString,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedSt   bstscattertable.h:163
namespace f4m_1405500b0 {
extern void* DAT_1436f1284;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f1284.
void* BSTScatterTableKernel_QTerminatorAddr()
{
    return &DAT_1436f1284;
}
}   // namespace f4m_1405500b0

// @f4 0x1405501f0
// BSTScatterTableDefaultKVStorage<unsigned __int64,BSFixedString>::QValue   bstscattertable.h:1616
namespace f4m_140550200 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140550200

// @f4 0x140550220
// BSTScatterTableEntry<BSFixedString,BSFixedString,BSTSetKeyValuePolicy>::QValue   bstscattertable.h:78
namespace f4m_140550230 {
// Returns the object itself.
void* BSTScatterTableEntry_QValue_3(void* self) { return self; }
}   // namespace f4m_140550230

// @f4 0x140550240
// BSTScatterTableEntry<unsigned __int64,BSFixedString,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140550250 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_5(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140550250

// @f4 0x140550250
// BSTSetKeyValuePolicy<BSFixedString,BSFixedString>::QValue   bstset.h:33
namespace f4m_140550260 {
// Returns the object itself.
void* BSTSetKeyValuePolicy_QValue(void* self) { return self; }
}   // namespace f4m_140550260

// @f4 0x140550850
// BSSimpleList<TESQuestStageItem *>::RemoveAll   bssimplelist.inl:19
namespace f4m_140550860 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int32_t* a_state);

struct ListNode_140550860
{
    void* item;      // 00
    ListNode_140550860* next;  // 08

    void BSSimpleList_RemoveAll(void (*a_func)(ListNode_140550860*, void*), void* a_context);
};

void ListNode_140550860::BSSimpleList_RemoveAll(void (*a_func)(ListNode_140550860*, void*), void* a_context)
{
    while (next) {
        ListNode_140550860* node = next;
        ListNode_140550860* following = node->next;
        node->next = 0;
        if (a_func) {
            a_func(next, a_context);
        } else if (ListNode_140550860* doomed = next) {
            doomed->BSSimpleList_RemoveAll(0, 0);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(doomed, false);
        }
        next = following;
    }
    item = 0;
}
}   // namespace f4m_140550860

// @f4 0x140550920
// NiTPointerListBase<NiTPointerAllocator<unsigned __int64>,BSOcclusionShape *>::RemoveAll   nitpointerlistbase.inl:16
namespace f4m_140550930 {
struct ListNode
{
    ListNode* next;
    uint8_t unknown008[0x8];
    uint64_t unknown010;
};

struct Object
{
    ListNode* first;
    uint64_t unknown008;
    uint32_t unknown010;
};

void BSPointerAllocator_Deallocate(uint32_t* value, ListNode* node);

void NiTPointerListBase_RemoveAll(Object* object)
{
    ListNode* node = object->first;
    while (node)
    {
        ListNode* current = node;
        node = current->next;
        current->unknown010 = 0;
        BSPointerAllocator_Deallocate(&object->unknown010, current);
    }
    object->unknown010 = 0;
    object->first = nullptr;
    object->unknown008 = 0;
}
}   // namespace f4m_140550930

// @f4 0x1405509e0
// BSTObjectArena<BSInputEnableManager::ActiveDisableLayerInfo,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1405509f0 {
struct Node
{
    uint8_t unknown000[0x300];
    Node* unknown300;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* head;
    Node** headLink;
    Node* tail;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage(Object* object, bool removeNow)
{
    Node* node = object->head;
    Node* next = node->unknown300;
    if (node == object->tail)
    {
        object->headLink = &object->head;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->tail = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (removeNow)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->head = next;
    }
    else
    {
        node->unknown300 = object->unknown020;
        Node* previousHead = object->head;
        object->head = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace f4m_1405509f0

// @f4 0x140550a90
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSFixedString,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedSt   bstscattertable.h:151
namespace f4m_140550aa0 {
uint32_t BSTScatterTableKernel_RoundUp(uint32_t count)
{
    uint32_t result = 1;
    uint32_t attempts = result + 30;
    if (count > result)
    {
        while (attempts-- != 0 && (result += result) < count)
        {
        }
    }
    return result;
}
}   // namespace f4m_140550aa0

// @f4 0x140550ac0
// BSStringT<char,512,FixedLengthMemoryManagementPol>::SPrintF   bsstring.h:813
namespace f4m_140550ad0 {
void BSStringT_VSPrintF(void* target, const char* format, va_list args);

// src: reasoned name (the variadic front end of BSStringT_VSPrintF: it packs its arguments into a va_list and forwards them).
void BSStringT_SPrintF_2(void* target, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    BSStringT_VSPrintF(target, format, args);
    va_end(args);
}
}   // namespace f4m_140550ad0

// @f4 0x140550af0
// BSStringT<char,1024,FixedLengthMemoryManagementPol>::SPrintF   bsstring.h:813
namespace f4m_140550b00 {
void BSStringT_VSPrintF_2(void* target, const char* format, va_list args);

// src: reasoned name (the variadic front end of BSStringT_VSPrintF_2: it packs its arguments into a va_list and forwards them).
void BSStringT_SPrintF_4(void* target, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    BSStringT_VSPrintF_2(target, format, args);
    va_end(args);
}
}   // namespace f4m_140550b00

// @f4 0x140550bc0
// BSStringT<char,512,FixedLengthMemoryManagementPol>::Set   bsstring.h:717
namespace f4m_140550bd0 {
// src: PC_PDB_2019 0x140550bd0
template <class T, int N>
struct FixedLengthMemoryManagementPol {
    T cBuffer[N];
};

template <class T, int N, template <class, int> class Policy>
struct BSStringT : Policy<T, N> {
    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;

    bool Set(const T* apString, unsigned __int64 auiMaxLen);
};

template <class T, int N, template <class, int> class Policy>
bool BSStringT<T, N, Policy>::Set(const T* apString, unsigned __int64 auiMaxLen)
{
    unsigned __int64 len = apString ? strlen(apString) : 0;
    if (auiMaxLen == 0)
        auiMaxLen = len + 1;
    else
        ++auiMaxLen;
    if (auiMaxLen > sMaxLen) {
        pString = this->cBuffer;
        sMaxLen = N;
        if (auiMaxLen > N)
            auiMaxLen = N;
    }
    if (auiMaxLen <= len)
        len = auiMaxLen - 1;
    if (pString) {
        if (apString) {
            if (sMaxLen >= 1) {
                unsigned __int64 count = len;
                if (sMaxLen < count)
                    count = sMaxLen;
                if (apString + len > pString && pString + count > apString)
                    memmove_s(pString, count, apString, len);
                else
                    memcpy_s(pString, count, apString, len);
                pString[len] = 0;
                unsigned short shortLen = 0xFFFF;
                if (len <= shortLen)
                    shortLen = (unsigned short)len;
                sLen = shortLen;
            } else {
                sLen = 0;
            }
        } else if (auiMaxLen) {
            pString[0] = 0;
            sLen = 0;
        } else {
            pString = 0;
            sLen = 0;
            sMaxLen = 0;
        }
    }
    return len != 0;
}

template bool BSStringT<char, 512, FixedLengthMemoryManagementPol>::Set(const char* apString, unsigned __int64 auiMaxLen);
}   // namespace f4m_140550bd0

// @f4 0x140550ce0
// BSStringT<char,1024,FixedLengthMemoryManagementPol>::Set   bsstring.h:717
namespace f4m_140550cf0 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* apDest, size_t auiDestSize, const void* apSrc,
    size_t auiCount);
extern "C" __declspec(dllimport) int __cdecl memmove_s(void* apDest, size_t auiDestSize, const void* apSrc,
    size_t auiCount);

template <class T, unsigned int SIZE>
class FixedLengthMemoryManagementPol
{
public:
    T Buffer[SIZE];  // +0x000
};

template <class T, unsigned int SIZE, template <class, unsigned int> class MemPol>
class BSStringT : public MemPol<T, SIZE>
{
public:
    bool Set(const T* apString, unsigned __int64 auiMaxLen);

    T* pString;       // +0x400
    uint16_t sLen;    // +0x408
    uint16_t sMaxLen; // +0x40a
};

// src: PC_PDB_2019 0x140550cf0
template <>
bool BSStringT<char, 1024, FixedLengthMemoryManagementPol>::Set(const char* apString, unsigned __int64 auiMaxLen)
{
    unsigned __int64 uiLen = apString ? strlen(apString) : 0;
    // auiMaxLen becomes the buffer size needed, terminator included
    if (auiMaxLen == 0)
        auiMaxLen = uiLen + 1;
    else
        ++auiMaxLen;

    if (auiMaxLen > sMaxLen)
    {
        pString = Buffer;
        sMaxLen = 1024;
        if (auiMaxLen > 1024)
            auiMaxLen = 1024;
    }
    if (auiMaxLen <= uiLen)
        uiLen = auiMaxLen - 1;

    if (pString)
    {
        if (apString)
        {
            if (sMaxLen >= 1)
            {
                unsigned __int64 uiDestSize = sMaxLen < uiLen ? sMaxLen : uiLen;
                if (apString + uiLen > pString && pString + uiDestSize > apString)
                    memmove_s(pString, uiDestSize, apString, uiLen);
                else
                    memcpy_s(pString, uiDestSize, apString, uiLen);
                pString[uiLen] = 0;
                uint16_t usLen = 0xFFFF;
                if (uiLen <= 0xFFFF)
                    usLen = (uint16_t)uiLen;
                sLen = usLen;
            }
            else
            {
                sLen = 0;
            }
        }
        else if (auiMaxLen)
        {
            pString[0] = 0;
            sLen = 0;
        }
        else
        {
            pString = 0;
            sLen = 0;
            sMaxLen = 0;
        }
    }
    return uiLen != 0;
}
}   // namespace f4m_140550cf0

// @f4 0x140550e20
// BSTArray<BSScript::Variable,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140550e30 {
struct BSScript_Variable;  // BSScript::Variable
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSScript::Variable, BSScrapArrayAllocator>
struct BSScript_VariableArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSScript_VariableArrayScrap::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 16  /* sizeof(BSScript::Variable) */);
}
}   // namespace f4m_140550e30

// @f4 0x140550e60
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSFixedString,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedSt   bstscattertable.h:370
namespace f4m_140550e70 {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_2(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_140550e70

// @f4 0x140551000
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSFixedString,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStri   bstscattertable.h:1077
namespace f4m_140551010 {
struct HashMap_140551010
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140551010* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_140551010* map);

void BSTScatterTableBase_SetAtImpl(HashMap_140551010* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_140551010

// @f4 0x140551430
// BSTArray<BSScript::Variable,BSScrapArrayAllocator>::SetSize   bstarray.inl:380
namespace f4m_140551440 {
namespace BSScript
{
    struct TypeInfo
    {
        union
        {
            uint64_t raw;
            uint32_t type;
        };

        explicit TypeInfo(uint32_t rawType) : raw(0) { type = rawType; }
    };

    struct Variable
    {
        Variable() : type(0), value(0) {}

        TypeInfo type;      // 0x00
        uint64_t value;     // 0x08
    };
}

void BSScript_Variable_Cleanup(BSScript::Variable* variable);
bool BSScrapArrayAllocator_Allocate(void* allocator, uint32_t count, uint32_t itemSize);
bool BSScrapArrayAllocator_Reallocate(void* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount,
                   uint32_t itemSize);

// Scrap-heap array of script variables.
class BSScript_VariableArrayScrap
{
public:
    bool BSTArray_SetSize(uint32_t newSize);
    void DestructItems(uint32_t index, uint32_t count);
    void ConstructItems(uint32_t index, uint32_t count)
    {
        BSScript::Variable* item = data + index;
        if (count)
        {
            uint64_t i = count;
            do
            {
                new (item) BSScript::Variable();
                ++item;
            } while (--i);
        }
    }
    void* scrapHeap;                // 0x00
    BSScript::Variable* data;       // 0x08
    uint32_t capacity;              // 0x10
    uint32_t pad14;
    uint32_t size;                  // 0x18
};

bool BSScript_VariableArrayScrap::BSTArray_SetSize(uint32_t newSize)
{
    bool ok = true;
    if (newSize == 0)
    {
        if (data)
        {
            BSScript::Variable* item = data;
            uint32_t count = size;
            if (count)
            {
                uint64_t i = count;
                do
                {
                    BSScript_Variable_Cleanup(item);
                    ++item;
                } while (--i);
            }
            size = 0;
        }
    }
    else
    {
        uint32_t cur = size;
        if (newSize == cur)
        {
            ok = true;
        }
        else if (newSize > capacity)
        {
            if (capacity == 0)
                ok = BSScrapArrayAllocator_Allocate(this, newSize, sizeof(BSScript::Variable));
            else
                ok = BSScrapArrayAllocator_Reallocate(this, newSize, cur, 0, 0, sizeof(BSScript::Variable));
            if (ok)
                ConstructItems(size, newSize - size);
        }
        else if (newSize < cur)
        {
            DestructItems(newSize, cur - newSize);
        }
        else
        {
            ConstructItems(cur, newSize - cur);
        }
    }
    if (ok)
        size = newSize;
    return ok;
}
}   // namespace f4m_140551440

// @f4 0x140551620
// BSTScatterTableEntry<BSFixedString,BSFixedString,BSTSetKeyValuePolicy>::SetValue   bstscattertable.h:79
namespace f4m_140551630 {
// Does nothing (an empty override or callback).
void BSTScatterTableEntry_SetValue()
{
}
}   // namespace f4m_140551630

// @f4 0x140551630
// BSTSetKeyValuePolicy<BSFixedString,BSFixedString>::SetValue   bstset.h:34
namespace f4m_140551640 {
// Does nothing (an empty override or callback).
void BSTSetKeyValuePolicy_SetValue()
{
}
}   // namespace f4m_140551640

// @f4 0x140551680
// SettingCollection<Setting>::SettingFile   setting.h:366
namespace f4m_140551690 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* SettingCollection_SettingFile(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140551690

// @f4 0x1405516b0
// BSTArray<BSFixedString,BSScrapArrayAllocator>::Swap   bstarray.inl:1300
namespace f4m_1405516c0 {
struct PointerArray_1405516c0 {
    void* unk00;
    void** data;
};

void BSTArray_Swap_2(PointerArray_1405516c0* array, uint32_t firstIndex, uint32_t secondIndex)
{
    void** items = array->data;

    void** firstSlot = &items[firstIndex];
    void** secondSlot = &items[secondIndex];

    void* firstValue = *firstSlot;
    void* secondValue = *secondSlot;

    *firstSlot = secondValue;
    *secondSlot = firstValue;
}
}   // namespace f4m_1405516c0

// @f4 0x1405517d0
// BSStringT<char,512,FixedLengthMemoryManagementPol>::VSPrintF   bsstring.h:779
namespace f4m_1405517e0 {
struct _1405517e0_BSString {
    uint8_t inlineBuf[0x200];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Formats into a stack buffer, truncating oversized format strings, and assigns into inline or heap storage.
    // src: reasoned name
    int Format_1405517e0(char* fmt, va_list args);
};

int _1405517e0_BSString::Format_1405517e0(char* fmt, va_list args) {
    char buf[0x1000];
    if (strlen(fmt) > 0x1000) {
        fmt[0xfff] = '\0';
    }
    int r = vsprintf_s(buf, 0x1000, fmt, args);
    size_t slen = strlen(buf);
    size_t needed = slen + 1;
    if (needed > cap) {
        size_t target = 0x200;
        data = (char*)this;
        cap = (uint16_t)target;
        if (needed > target) {
            needed = target;
        }
    }
    if (needed <= slen) {
        slen = needed - 1;
    }
    if (data) {
        if (cap >= 1) {
            size_t dstSize = (cap < slen) ? cap : slen;
            if (buf + slen > data && data + dstSize > buf) {
                memmove_s(data, dstSize, buf, slen);
            } else {
                memcpy_s(data, dstSize, buf, slen);
            }
            data[slen] = '\0';
            len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
        } else {
            len = 0;
        }
    }
    return r;
}
}   // namespace f4m_1405517e0

// @f4 0x140551900
// BSStringT<char,1024,FixedLengthMemoryManagementPol>::VSPrintF   bsstring.h:779
namespace f4m_140551910 {
struct _140551910_BSString {
    uint8_t inlineBuf[0x400];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Formats into a stack buffer, truncating oversized format strings, and assigns into inline or heap storage.
    // src: reasoned name
    int Format_140551910(char* fmt, va_list args);
};

int _140551910_BSString::Format_140551910(char* fmt, va_list args) {
    char buf[0x1000];
    if (strlen(fmt) > 0x1000) {
        fmt[0xfff] = '\0';
    }
    int r = vsprintf_s(buf, 0x1000, fmt, args);
    size_t slen = strlen(buf);
    size_t needed = slen + 1;
    if (needed > cap) {
        size_t target = 0x400;
        data = (char*)this;
        cap = (uint16_t)target;
        if (needed > target) {
            needed = target;
        }
    }
    if (needed <= slen) {
        slen = needed - 1;
    }
    if (data) {
        if (cap >= 1) {
            size_t dstSize = (cap < slen) ? cap : slen;
            if (buf + slen > data && data + dstSize > buf) {
                memmove_s(data, dstSize, buf, slen);
            } else {
                memcpy_s(data, dstSize, buf, slen);
            }
            data[slen] = '\0';
            len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
        } else {
            len = 0;
        }
    }
    return r;
}
}   // namespace f4m_140551910

// @f4 0x140551a30
// SettingCollection<Setting>::WriteSettingsToFile   setting.h:448
namespace f4m_140551a40 {
struct NamedObject {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual bool Begin(bool flag);
    virtual void End();
    virtual void Slot7();
    virtual bool Run();

    char name[0x104];
};

bool SettingCollection_WriteSettingsToFile(NamedObject* self, const char* text) {
    if (text) {
        if (text != self->name)
            strcpy_s(self->name, 0x104, text);
    } else {
        self->name[0] = 0;
    }
    bool ok = self->Begin(true);
    if (ok) {
        ok = self->Run();
        self->End();
    }
    return ok;
}
}   // namespace f4m_140551a40

// @f4 0x140551ac0
// std::_Func_impl<std::_Callable_fun<bool (__cdecl*const)(BSScrapArray<BSScript::Variable> &),0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,st   functional:239
namespace f4m_140551c60 {
// vtable of std::_Func_impl<_Callable_obj<lambda>, BSTThreadScrapSTLAllocator<void>, bool,
// BSScrapArray<BSScript::Variable>&> for this lambda
extern const void* const DAT_142ca2388;

// The stored function object: the vtable followed by the lambda's capture.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

struct ScriptArrayCallbackImpl {
    const void* vtable;
    void* capture;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<...lambda..., BSTThreadScrapSTLAllocator<void>, ...>::_Copy): copies the stored lambda
// into the given storage, or into a block from the thread's scrap heap
ScriptArrayCallbackImpl* std_Func_impl_Copy(const ScriptArrayCallbackImpl* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl* copy = static_cast<ScriptArrayCallbackImpl*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl)));
    }
    if (copy) {
        copy->vtable = &DAT_142ca2388;
        copy->capture = impl->capture;
    }
    return copy;
}
}   // namespace f4m_140551c60

// @f4 0x1405537a0
// std::_Func_impl<std::_Callable_fun<bool (__cdecl*const)(BSScrapArray<BSScript::Variable> &),0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,st   functional:239
namespace f4m_1405537b0 {
// src: RTTI -- std::_Func_impl<std::_Callable_fun<bool (*)(BSScrapArray<BSScript::Variable>&)>,
// BSTThreadScrapSTLAllocator, ...>::_Copy, virtual function slot 1.
extern "C" {
extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980[];
extern char DAT_142ca2408[];   // vtable of this _Func_impl (src: executable RTTI)
void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* allocator, uint32_t bytes, uint32_t alignment);
}

struct FuncImpl {
    void* vtable;
    uint64_t callable;
    uint64_t allocator;
};

typedef volatile uint32_t shared_word;

FuncImpl* std_Func_impl_Move(FuncImpl* self, FuncImpl* where)
{
    uint32_t scratch = 0;
    *(shared_word*)&scratch = 0;
    if (where == nullptr) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        void* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
        where = static_cast<FuncImpl*>(ScrapHeap_Allocate(heap, sizeof(FuncImpl), 8));
    }
    if (where) {
        where->vtable = DAT_142ca2408;
        where->callable = self->callable;
    }
    (void)scratch;
    return where;
}
}   // namespace f4m_1405537b0

// @f4 0x1405542d0
// std::_Func_class<enum BSContainer::ForEachResult,BSScript::Object *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Resetm   functional:515
namespace f4m_1405542e0 {
struct FunctionStorage
{
    typedef std::_Get_function_impl<void()>::type::_Ptrt Callable;

    uintptr_t inlineStorage[3];
    Callable* implementation;

    bool IsLocal() const
    {
        return static_cast<const void*>(implementation) == inlineStorage;
    }

    void Clear()
    {
        if (implementation)
        {
            implementation->_Delete_this(!IsLocal());
            implementation = 0;
        }
    }

    void std_Func_class_Resetm(FunctionStorage&& source);
};

void FunctionStorage::std_Func_class_Resetm(FunctionStorage&& source)
{
    if (!source.implementation)
        implementation = 0;
    else if (source.IsLocal())
    {
        implementation = source.implementation->_Move(inlineStorage);
        source.Clear();
    }
    else
    {
        implementation = source.implementation;
        source.implementation = 0;
    }
}
}   // namespace f4m_1405542e0

// @f4 0x140554500
// std::_Func_class<enum BSContainer::ForEachResult,unsigned int,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tidy   functional:516
namespace f4m_140554510 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140554510

// @f4 0x140554530
// std::_Func_class<void,Interface3D::Renderer *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tidy   functional:515
namespace f4m_140554540 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_2(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140554540

// @f4 0x140554560
// std::_Func_class<void,char const *,char const *,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Tidy   functional:516
namespace f4m_140554570 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_3(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140554570

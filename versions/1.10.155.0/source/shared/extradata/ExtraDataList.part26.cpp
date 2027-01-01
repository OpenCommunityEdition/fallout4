#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "Setting.h"
#include <string.h>
#include "BSExtraData.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "BSSimpleList.h"
#include <type_traits>
#include "TESObjectREFR.h"
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include <stddef.h>
#include <cstdint>
#include <atomic>
#include "BSTSmallArrayHeapAllocator_16.h"
#include "BSTSmallArrayHeapAllocator_8.h"
#include "BSFixedString.h"
#include <emmintrin.h>

// @f4 0x1400a3ae0
// AddUnique<BGSLocationRefType *,BSTArrayHeapAllocator>   bstarrayalg.h:351
namespace f4m_1400a3ae0 {
struct Element;

// An engine array of pointers laid out as the engine's arrays are.
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends the element unless an equal pointer is already present; returns its index.
uint32_t AddUnique_f(ElementArray* array, Element* const& element)
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<Element**>(array->allocator.data)[i] == element) {
            index = i;
        }
    }
    uint32_t result = index;
    if (index == 0xFFFFFFFF) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
        uint32_t slot = array->base.AddUninitialized(functor, array->allocator.capacity, sizeof(Element*));
        if (slot != 0xFFFFFFFF) {
            Element** entry = &static_cast<Element**>(array->allocator.data)[slot];
            if (entry) {
                *entry = element;
            }
        }
        result = slot;
    }
    return result;
}
}   // namespace f4m_1400a3ae0

// @f4 0x1400a3b90
// AddUnique<TESForm *,BSTArrayHeapAllocator>   bstarrayalg.h:351
namespace f4m_1400a3b90 {
struct Element;

// An engine array of pointers laid out as the engine's arrays are.
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends the element unless an equal pointer is already present; returns its index.
uint32_t AddUnique_3(ElementArray* array, Element* const& element)
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<Element**>(array->allocator.data)[i] == element) {
            index = i;
        }
    }
    uint32_t result = index;
    if (index == 0xFFFFFFFF) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
        uint32_t slot = array->base.AddUninitialized(functor, array->allocator.capacity, sizeof(Element*));
        if (slot != 0xFFFFFFFF) {
            Element** entry = &static_cast<Element**>(array->allocator.data)[slot];
            if (entry) {
                *entry = element;
            }
        }
        result = slot;
    }
    return result;
}
}   // namespace f4m_1400a3b90

// @f4 0x1400a3c40
// AddUnique<BGSKeyword const *,BSTArrayHeapAllocator>   bstarrayalg.h:351
namespace f4m_1400a3c40 {
struct Element;

// An engine array of pointers laid out as the engine's arrays are.
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends the element unless an equal pointer is already present; returns its index.
uint32_t AddUnique_2(ElementArray* array, Element* const& element)
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<Element**>(array->allocator.data)[i] == element) {
            index = i;
        }
    }
    uint32_t result = index;
    if (index == 0xFFFFFFFF) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
        uint32_t slot = array->base.AddUninitialized(functor, array->allocator.capacity, sizeof(Element*));
        if (slot != 0xFFFFFFFF) {
            Element** entry = &static_cast<Element**>(array->allocator.data)[slot];
            if (entry) {
                *entry = element;
            }
        }
        result = slot;
    }
    return result;
}
}   // namespace f4m_1400a3c40

// @f4 0x1400a3f80
// BSTArray<BSFixedString,BSTArrayHeapAllocator>::AppendTo<BSFixedString,BSTObjectArenaScrapAlloc,32>   bstarray.inl:238
namespace f4m_1400a3f80 {
class ScrapHeap; // src: reasoned name for the arena's backing heap

// src: PC_PDB_2019 0x141b41d70
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) throw(); // Q14: The copy constructor cannot throw.

private:
    const char* text; // src: reasoned name for the interned string pointer
};

// src: PC_PDB_2019 0x141b138a0
struct BSTObjectArenaScrapAlloc {
    void* Allocate(unsigned int size) const;

    ScrapHeap* heap; // src: reasoned name for the arena's backing heap
};

// src: PC_PDB_2019 0x1400a3f80
template <class T, class Allocator, unsigned int PageSize>
class BSTObjectArena : private Allocator {
    struct Page {
        T items[PageSize]; // src: reasoned name for the page's object storage
        Page* next;        // src: reasoned name for the page link
    };

public:
    unsigned int Add(const T& item) // src: PC_PDB_2019, member symbols
    {
        const unsigned int index = Size;
        new (Reserve()) T(item);
        return index;
    }

private:
    void* Reserve() // src: PC_PDB_2019, member symbol
    {
        if (!pCurr || pCurrAddPos == reinterpret_cast<char*>(pCurr->items + PageSize)) {
            Page* page = pAvail;
            if (page) {
                pAvail = page->next;
            } else {
                page = static_cast<Page*>(this->Allocate(sizeof(Page)));
            }

            if (page) {
                page->next = nullptr;
                *ppTail = page;
                ppTail = &page->next;
            } else {
                // Q14: Preserve the explicit null result when no page is available.
                page = nullptr;
            }

            pCurr = page;
            pCurrAddPos = reinterpret_cast<char*>(page);
            if (!pCurrHeadPos) {
                pCurrHeadPos = pCurrAddPos;
            }
        }

        char* position = pCurrAddPos;
        ++Size;
        pCurrAddPos += sizeof(T);
        return position;
    }

    // src: PC_PDB_2019 0x1400a3f80
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PC_PDB_2019, const return type of BSTArray::begin and BSTArray::end
template <class T>
class BSTArrayConstIterator {
public:
    explicit BSTArrayConstIterator(const T* item = nullptr) : item(item) {}

    const T& operator*() const { return *item; }
    bool operator!=(const BSTArrayConstIterator& other) const { return item != other.item; }

    BSTArrayConstIterator& operator++()
    {
        ++item;
        return *this;
    }

private:
    const T* item; // src: reasoned name for the current array element
};

// src: PC_PDB_2019 0x1400a3f80
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const
    {
        BSTArrayConstIterator<T> first;
        if (size) {
            first = BSTArrayConstIterator<T>(static_cast<const T*>(data));
        }
        return first;
    }

    BSTArrayConstIterator<T> end() const
    {
        // Q14: Choose the past-the-end pointer before constructing the iterator.
        const T* last;
        if (!size) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(data) + size;
        }
        return BSTArrayConstIterator<T>(last);
    }

    template <class U, class ArenaAllocator, unsigned int PageSize>
    bool AppendTo(BSTObjectArena<U, ArenaAllocator, PageSize>& arDestObjectArena) const;
};

// src: PC_PDB_2019 0x1400a3f80
template <>
template <>
bool BSTArray<BSFixedString, BSTArrayHeapAllocator>::AppendTo(
    BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arDestObjectArena) const
{
    BSTArrayConstIterator<BSFixedString> item = begin();
    const BSTArrayConstIterator<BSFixedString> last = end();

    for (; item != last; ++item) {
        arDestObjectArena.Add(*item);
    }

    return true;
}
}   // namespace f4m_1400a3f80

// @f4 0x1400a4820
// BSTArray<float,BSTArrayHeapAllocator>::ConstructItems<float const &>   bstarray.inl:1352
namespace f4m_1400a4820 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template <class Arg>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, Arg aP0);
};

template <>
template <>
// src: PC_PDB_2019 0x1400a4820
void BSTArray<float, BSTArrayHeapAllocator>::ConstructItems<const float&>(
    unsigned aiStartIndex, unsigned aiCount, const float& aP0)
{
    float* next = static_cast<float*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) float(aP0);
}
}   // namespace f4m_1400a4820

// @f4 0x1400a48b0
// BSTArray<BGSLocationRefType *,BSTArrayHeapAllocator>::ConstructItems<BGSLocationRefType * const &>   bstarray.inl:1352
namespace f4m_1400a48b0 {
struct PointerEntry {
    PointerEntry(const PointerEntry& source) : value(source.value) {}
    void* value;
};

void BSTArray_ConstructItems(BSTArrayHeapAllocator* allocator, uint32_t start, uint32_t count, const PointerEntry* value)
{
    PointerEntry* destination = static_cast<PointerEntry*>(allocator->data) + start;
    if (count) {
        uint64_t remaining = count;
        do {
            new (destination) PointerEntry(*value);
            ++destination;
        } while (--remaining);
    }
}
}   // namespace f4m_1400a48b0

// @f4 0x1400a4910
// BSTArray<TESForm *,BSTArrayHeapAllocator>::ConstructItems<TESForm * const &>   bstarray.inl:1352
namespace f4m_1400a4910 {
struct PointerEntry {
    PointerEntry(const PointerEntry& source) : value(source.value) {}
    void* value;
};

void BSTArray_ConstructItems_3(BSTArrayHeapAllocator* allocator, uint32_t start, uint32_t count, const PointerEntry* value)
{
    PointerEntry* destination = static_cast<PointerEntry*>(allocator->data) + start;
    if (count) {
        uint64_t remaining = count;
        do {
            new (destination) PointerEntry(*value);
            ++destination;
        } while (--remaining);
    }
}
}   // namespace f4m_1400a4910

// @f4 0x1400a4940
// BSTArray<BGSKeyword const *,BSTArrayHeapAllocator>::ConstructItems<BGSKeyword const * const &>   bstarray.inl:1352
namespace f4m_1400a4940 {
struct PointerEntry {
    PointerEntry(const PointerEntry& source) : value(source.value) {}
    void* value;
};

void BSTArray_ConstructItems_4(BSTArrayHeapAllocator* allocator, uint32_t start, uint32_t count, const PointerEntry* value)
{
    PointerEntry* destination = static_cast<PointerEntry*>(allocator->data) + start;
    if (count) {
        uint64_t remaining = count;
        do {
            new (destination) PointerEntry(*value);
            ++destination;
        } while (--remaining);
    }
}
}   // namespace f4m_1400a4940

// @f4 0x1400a4d20
// BSTArray<SubGraphData,BSTSmallArrayHeapAllocator<112> >::CopyTo<SubGraphData,BSTObjectArenaScrapAlloc,32>   bstarray.inl:208
namespace f4m_1400a4d20 {
void BSTArray_AppendTo(void*, void*);
void BSTObjectArena_Clear(void*, int);

void BSTArray_CopyTo_4(void* apArg1, void* apArg2)
{
    BSTObjectArena_Clear(apArg2, 0);
    BSTArray_AppendTo(apArg1, apArg2);
}
}   // namespace f4m_1400a4d20

// @f4 0x1400a4ed0
// BSTArray<BSFixedString,BSTArrayHeapAllocator>::CopyTo<BSFixedString,BSTObjectArenaScrapAlloc,32>   bstarray.inl:208
namespace f4m_1400a4ed0 {
// src: PC_PDB_2019 0x1400a4ed0
// BSTArray<BSFixedString, BSTArrayHeapAllocator>::CopyTo<BSFixedString, BSTObjectArenaScrapAlloc, 32>
// (Shared/ExtraData/ExtraDataList.cpp): empties the destination arena, then appends this array's strings to it.

// src: modding community (BSFixedString)
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

// src: PC_PDB_2019 (BSTObjectArenaScrapAlloc)
struct BSTObjectArenaScrapAlloc
{
    void* pScrapHeap;   // 00
};

// src: PC_PDB_2019 (BSTObjectArena<T, Allocator, N>: a queue of T kept in pages of N items)
template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T Items[N];      // 000
        Page* pNext;     // N * sizeof(T)
    };

    __forceinline void Clear()
    {
        while (Size) {
            ((T*)pCurrHeadPos)->~T();
            Page* pPage = pHead;
            pCurrHeadPos += sizeof(T);
            if (pCurrHeadPos >= (char*)&pPage->pNext)
                ReleaseHeadPage(pPage);
            --Size;
        }
        while (pHead)
            ReleaseHeadPage(pHead, pHead->pNext);
        ppTail = &pHead;
        pCurr = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
    }

private:
    void ReleaseHeadPage(Page* pPage)
    {
        ReleaseHeadPage(pPage, pPage->pNext);
    }

    void ReleaseHeadPage(Page* pPage, Page* pNext)
    {
        if (pPage == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = (char*)pNext;
        }
        pPage->pNext = pAvail;
        pAvail = pHead;
        pHead = pNext;
    }

public:
    Page* pHead;            // 08
    Page** ppTail;          // 10
    Page* pCurr;            // 18
    Page* pAvail;           // 20
    char* pCurrAddPos;      // 28
    char* pCurrHeadPos;     // 30
    unsigned int Size;      // 38
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>, reduced)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class U, class ArenaAllocator, unsigned int N>
    bool AppendTo(BSTObjectArena<U, ArenaAllocator, N>& arDestObjectArena) const;

    template <class U, class ArenaAllocator, unsigned int N>
    bool CopyTo(BSTObjectArena<U, ArenaAllocator, N>& arDestObjectArena) const
    {
        arDestObjectArena.Clear();
        return AppendTo(arDestObjectArena);
    }
};

template bool BSTArray<BSFixedString, BSTArrayHeapAllocator>::CopyTo<BSFixedString, BSTObjectArenaScrapAlloc, 32>(
    BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arDestObjectArena) const;
}   // namespace f4m_1400a4ed0

// @f4 0x1400a5250
// Find<BGSLocationRefType *,ArrayEqualFunctor<BGSLocationRefType *,BGSLocationRefType *>,BSTArrayHeapAllocator,BGSLocationRefType *>   bstarrayalg.h:197
namespace f4m_1400a5250 {
struct BGSLocationRefType;  // BGSLocationRefType

// BSTArray<BGSLocationRefType*, BSTArrayHeapAllocator>
struct BGSLocationRefTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BGSLocationRefType*, BGSLocationRefType*>: tells whether two items are the same.
struct BGSLocationRefTypeEqualFunctor {
    bool operator()(const BGSLocationRefType* a, const BGSLocationRefType* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_f(BGSLocationRefTypePtrArray& array, BGSLocationRefType*& key, uint32_t start, BGSLocationRefTypeEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BGSLocationRefType**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1400a5250

// @f4 0x1400a52a0
// Find<BGSLocationRefType *,ArrayEqualFunctor<BGSLocationRefType *,BGSLocationRefType const *>,BSTArrayHeapAllocator,BGSLocationRefType const *>   bstarrayalg.h:197
namespace f4m_1400a52a0 {
struct BGSLocationRefType;  // BGSLocationRefType

// BSTArray<BGSLocationRefType*, BSTArrayHeapAllocator>
struct BGSLocationRefTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BGSLocationRefType*, BGSLocationRefType*>: tells whether two items are the same.
struct BGSLocationRefTypeEqualFunctor {
    bool operator()(const BGSLocationRefType* a, const BGSLocationRefType* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_2(BGSLocationRefTypePtrArray& array, BGSLocationRefType*& key, uint32_t start, BGSLocationRefTypeEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BGSLocationRefType**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1400a52a0

// @f4 0x1400a52f0
// Find<BGSLocationRefType *,BSTArrayHeapAllocator,BGSLocationRefType *>   bstarrayalg.h:220
namespace f4m_1400a52f0 {
struct BGSLocationRefType;  // BGSLocationRefType

// BSTArray<BGSLocationRefType*, BSTArrayHeapAllocator>
struct BGSLocationRefTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_3(BGSLocationRefTypePtrArray& array, BGSLocationRefType*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BGSLocationRefType**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1400a52f0

// @f4 0x1400a5340
// Find<BGSLocationRefType *,BSTArrayHeapAllocator,BGSLocationRefType const *>   bstarrayalg.h:220
namespace f4m_1400a5340 {
struct BGSLocationRefType;  // BGSLocationRefType

// BSTArray<BGSLocationRefType*, BSTArrayHeapAllocator>
struct BGSLocationRefTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_4(BGSLocationRefTypePtrArray& array, BGSLocationRefType*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BGSLocationRefType**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1400a5340

// @f4 0x1400a5390
// Find<TESForm *,ArrayEqualFunctor<TESForm *,TESForm *>,BSTArrayHeapAllocator,TESForm *>   bstarrayalg.h:197
namespace f4m_1400a5390 {
struct TESForm;  // TESForm

// BSTArray<TESForm*, BSTArrayHeapAllocator>
struct TESFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<TESForm*, TESForm*>: tells whether two items are the same.
struct TESFormEqualFunctor {
    bool operator()(const TESForm* a, const TESForm* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_5(TESFormPtrArray& array, TESForm*& key, uint32_t start, TESFormEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<TESForm**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1400a5390

// @f4 0x1400a53e0
// Find<TESForm *,BSTArrayHeapAllocator,TESForm *>   bstarrayalg.h:220
namespace f4m_1400a53e0 {
struct TESForm;  // TESForm

// BSTArray<TESForm*, BSTArrayHeapAllocator>
struct TESFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_6(TESFormPtrArray& array, TESForm*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<TESForm**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1400a53e0

// @f4 0x1400a5430
// Find<BGSKeyword const *,ArrayEqualFunctor<BGSKeyword const *,BGSKeyword const *>,BSTArrayHeapAllocator,BGSKeyword const *>   bstarrayalg.h:197
namespace f4m_1400a5430 {
struct BGSKeyword;  // BGSKeyword

// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BGSKeyword*, BGSKeyword*>: tells whether two items are the same.
struct BGSKeywordEqualFunctor {
    bool operator()(const BGSKeyword* a, const BGSKeyword* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_7(BGSKeywordPtrArray& array, BGSKeyword*& key, uint32_t start, BGSKeywordEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BGSKeyword**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1400a5430

// @f4 0x1400a5480
// Find<BGSKeyword const *,BSTArrayHeapAllocator,BGSKeyword const *>   bstarrayalg.h:220
namespace f4m_1400a5480 {
struct BGSKeyword;  // BGSKeyword

// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_8(BGSKeywordPtrArray& array, BGSKeyword*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BGSKeyword**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1400a5480

// @f4 0x1400a63b0
// TESForm::InitItemTT<BGSGodRays,TESForm::DefaultFormIDResolver<BGSGodRays> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSGodRays_DEFINED")
namespace f4m_1400a63b0 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSGodRays_DEFINED
#define F4_FORM_REFERENCE_BGSGodRays_DEFINED
class BGSGodRays : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_2(FormReference<BGSGodRays>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<BGSGodRays*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_1400a63b0
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSGodRays_DEFINED")

// @f4 0x1400a64b0
// TESForm::InitItemTT<TESWorldSpace,TESForm::DefaultFormIDResolver<TESWorldSpace> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESWorldSpace_DEFINED")
namespace f4m_1400a64b0 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESWorldSpace_DEFINED
#define F4_FORM_REFERENCE_TESWorldSpace_DEFINED
class TESWorldSpace : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_3(FormReference<TESWorldSpace>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<TESWorldSpace*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_1400a64b0
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESWorldSpace_DEFINED")

// @f4 0x1400a6990
// IsInArray<BGSKeyword const *,ArrayEqualFunctor<BGSKeyword const *,BGSKeyword const *>,BSTArrayHeapAllocator,BGSKeyword const *>   bstarrayalg.h:305
namespace f4m_1400a6990 {
struct BGSKeyword;  // BGSKeyword

// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BGSKeyword*, BGSKeyword*>: tells whether two items are the same.
struct BGSKeywordEqualFunctor {
    bool operator()(const BGSKeyword* a, const BGSKeyword* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_f(BGSKeywordPtrArray& array, BGSKeyword*& key, BGSKeywordEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BGSKeyword**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1400a6990

// @f4 0x1400a69f0
// IsInArray<BGSKeyword const *,BSTArrayHeapAllocator,BGSKeyword const *>   bstarrayalg.h:310
namespace f4m_1400a69f0 {
struct BGSKeyword;  // BGSKeyword

// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_2(BGSKeywordPtrArray& array, BGSKeyword*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BGSKeyword**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1400a69f0

// @f4 0x1400a6b10
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned int,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,u   bstscattertable.h:962
namespace f4m_1400a6b10 {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_1400a6b10

// @f4 0x1400a6f30
// BGSLoadGameBuffer::LoadFormID<BGSSoundCategory const >   bgsloadgamebuffer.h:123
namespace f4m_1400a6f30 {
extern "C" bool BGSLoadGameBuffer_LoadFormID(void* self, int* out);
extern "C" void* TESForm_GetFormByNumericID(int x);
extern "C" void* __RTDynamicCast(void* p, long off, void* src, void* dst, int flags);
extern "C" char DAT_1436cb140;
extern "C" char DAT_1436d14d8;
uint8_t BGSLoadGameBuffer_LoadFormID_2(void* self, void** out)
{
    int x = 0;
    bool ok = BGSLoadGameBuffer_LoadFormID(self, &x);
    void* p = TESForm_GetFormByNumericID(x);
    void* r = __RTDynamicCast(p, 0, &DAT_1436cb140, &DAT_1436d14d8, 0);
    *out = r;
    return ok;
}
}   // namespace f4m_1400a6f30

// @f4 0x1400a6f90
// BGSLoadGameBuffer::LoadFormID<BGSSoundOutput const >   bgsloadgamebuffer.h:123
namespace f4m_1400a6f90 {
extern "C" bool BGSLoadGameBuffer_LoadFormID(void* self, int* out);
extern "C" void* TESForm_GetFormByNumericID(int x);
extern "C" void* __RTDynamicCast(void* p, long off, void* src, void* dst, int flags);
extern "C" char DAT_1436cb140;
extern "C" char DAT_1436d14b0;
uint8_t BGSLoadGameBuffer_LoadFormID_3(void* self, void** out)
{
    int x = 0;
    bool ok = BGSLoadGameBuffer_LoadFormID(self, &x);
    void* p = TESForm_GetFormByNumericID(x);
    void* r = __RTDynamicCast(p, 0, &DAT_1436cb140, &DAT_1436d14b0, 0);
    *out = r;
    return ok;
}
}   // namespace f4m_1400a6f90

// @f4 0x1400a6ff0
// BGSLoadGameBuffer::LoadFormID<AlchemyItem>   bgsloadgamebuffer.h:123
namespace f4m_1400a6ff0 {
extern "C" bool BGSLoadGameBuffer_LoadFormID(void* self, int* out);
extern "C" void* TESForm_GetFormByNumericID(int x);
extern "C" void* __RTDynamicCast(void* p, long off, void* src, void* dst, int flags);
extern "C" char DAT_1436cb140;
extern "C" char DAT_1436cec70;
uint8_t BGSLoadGameBuffer_LoadFormID_4(void* self, void** out)
{
    int x = 0;
    bool ok = BGSLoadGameBuffer_LoadFormID(self, &x);
    void* p = TESForm_GetFormByNumericID(x);
    void* r = __RTDynamicCast(p, 0, &DAT_1436cb140, &DAT_1436cec70, 0);
    *out = r;
    return ok;
}
}   // namespace f4m_1400a6ff0

// @f4 0x1400a7050
// BGSLoadGameBuffer::LoadFormID<BGSDialogueBranch>   bgsloadgamebuffer.h:123
namespace f4m_1400a7050 {
struct LoadBuffer;

// Dialogue branch form.  src: RTTI
class BGSDialogueBranch : public TESForm
{
public:
};

bool BGSLoadGameBuffer_LoadFormID(LoadBuffer* buffer, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form ID from the save and resolves it to a dialogue branch (null when it is not one); returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_5(LoadBuffer* buffer, BGSDialogueBranch** branch)
{
    uint32_t formID = 0;
    bool read = BGSLoadGameBuffer_LoadFormID(buffer, &formID);
    *branch = dynamic_cast<BGSDialogueBranch*>(TESForm_GetFormByNumericID(formID));
    return read;
}
}   // namespace f4m_1400a7050

// @f4 0x1400a70b0
// BGSLoadGameBuffer::LoadFormID<BGSEncounterZone>   bgsloadgamebuffer.h:123
namespace f4m_1400a70b0 {
class BGSEncounterZone : public TESForm
{
};

bool BGSLoadGameBuffer_LoadFormID(void* stream, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// src: RTTI (BGSEncounterZone): reads a form ID and resolves it to an encounter zone.
bool ReadEncounterZone(void* stream, BGSEncounterZone** zone)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(stream, &formID);
    *zone = dynamic_cast<BGSEncounterZone*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace f4m_1400a70b0

// @f4 0x1400a7110
// BGSLoadGameBuffer::LoadFormID<BGSLocation>   bgsloadgamebuffer.h:123
namespace f4m_1400a7110 {
extern "C" bool BGSLoadGameBuffer_LoadFormID(void* self, int* out);
extern "C" void* TESForm_GetFormByNumericID(int x);
extern "C" void* __RTDynamicCast(void* p, long off, void* src, void* dst, int flags);
extern "C" char DAT_1436cb140;
extern "C" char DAT_1436d13f0;
uint8_t BGSLoadGameBuffer_LoadFormID_6(void* self, void** out)
{
    int x = 0;
    bool ok = BGSLoadGameBuffer_LoadFormID(self, &x);
    void* p = TESForm_GetFormByNumericID(x);
    void* r = __RTDynamicCast(p, 0, &DAT_1436cb140, &DAT_1436d13f0, 0);
    *out = r;
    return ok;
}
}   // namespace f4m_1400a7110

// @f4 0x1400a7170
// BGSLoadGameBuffer::LoadFormID<BGSLocationRefType>   bgsloadgamebuffer.h:123
namespace f4m_1400a7170 {
extern "C" bool BGSLoadGameBuffer_LoadFormID(void* self, int* out);
extern "C" void* TESForm_GetFormByNumericID(int x);
extern "C" void* __RTDynamicCast(void* p, long off, void* src, void* dst, int flags);
extern "C" char DAT_1436cb140;
extern "C" char DAT_1436ce060;
uint8_t BGSLoadGameBuffer_LoadFormID_7(void* self, void** out)
{
    int x = 0;
    bool ok = BGSLoadGameBuffer_LoadFormID(self, &x);
    void* p = TESForm_GetFormByNumericID(x);
    void* r = __RTDynamicCast(p, 0, &DAT_1436cb140, &DAT_1436ce060, 0);
    *out = r;
    return ok;
}
}   // namespace f4m_1400a7170

// @f4 0x1400a71d0
// BGSLoadGameBuffer::LoadFormID<BGSMessage>   bgsloadgamebuffer.h:123
namespace f4m_1400a71d0 {
extern "C" bool BGSLoadGameBuffer_LoadFormID(void* self, int* out);
extern "C" void* TESForm_GetFormByNumericID(int x);
extern "C" void* __RTDynamicCast(void* p, long off, void* src, void* dst, int flags);
extern "C" char DAT_1436cb140;
extern "C" char DAT_1436ce038;
uint8_t BGSLoadGameBuffer_LoadFormID_8(void* self, void** out)
{
    int x = 0;
    bool ok = BGSLoadGameBuffer_LoadFormID(self, &x);
    void* p = TESForm_GetFormByNumericID(x);
    void* r = __RTDynamicCast(p, 0, &DAT_1436cb140, &DAT_1436ce038, 0);
    *out = r;
    return ok;
}
}   // namespace f4m_1400a71d0

// @f4 0x1400a7290
// BGSLoadGameBuffer::LoadFormID<EnchantmentItem>   bgsloadgamebuffer.h:123
namespace f4m_1400a7290 {
extern bool BGSLoadGameBuffer_LoadFormID(void*, uint32_t*);
extern void* TESForm_GetFormByNumericID(uint32_t);
extern char DAT_1436cb140;
extern char DAT_1436cfcd8;

bool BGSLoadGameBuffer_LoadFormID_10(void* self, void** out)
{
    uint32_t x = 0;
    bool ok = BGSLoadGameBuffer_LoadFormID(self, &x);
    void* p = TESForm_GetFormByNumericID(x);
    *out = __RTDynamicCast(p, 0, &DAT_1436cb140, &DAT_1436cfcd8, 0);
    return ok;
}
}   // namespace f4m_1400a7290

// @f4 0x1400a72f0
// BGSLoadGameBuffer::LoadFormID<TESActorBase>   bgsloadgamebuffer.h:123
namespace f4m_1400a72f0 {
class TESActorBase : public TESForm
{
};

struct FormReader;
bool BGSLoadGameBuffer_LoadFormID(FormReader* reader, uint32_t* formId);
TESForm* TESForm_GetFormByNumericID(uint32_t formId);

bool BGSLoadGameBuffer_LoadFormID_11(FormReader* reader, TESActorBase** actor)
{
    uint32_t formId = 0;
    bool read = BGSLoadGameBuffer_LoadFormID(reader, &formId);
    *actor = dynamic_cast<TESActorBase*>(TESForm_GetFormByNumericID(formId));
    return read;
}
}   // namespace f4m_1400a72f0

// @f4 0x1400a7350
// BGSLoadGameBuffer::LoadFormID<TESCombatStyle>   bgsloadgamebuffer.h:123
namespace f4m_1400a7350 {
extern bool BGSLoadGameBuffer_LoadFormID(void*, uint32_t*);
extern void* TESForm_GetFormByNumericID(uint32_t);
extern char DAT_1436cb140;
extern char DAT_1436d1528;

bool BGSLoadGameBuffer_LoadFormID_12(void* self, void** out)
{
    uint32_t x = 0;
    bool ok = BGSLoadGameBuffer_LoadFormID(self, &x);
    void* p = TESForm_GetFormByNumericID(x);
    *out = __RTDynamicCast(p, 0, &DAT_1436cb140, &DAT_1436d1528, 0);
    return ok;
}
}   // namespace f4m_1400a7350

// @f4 0x1400a7410
// BGSLoadGameBuffer::LoadFormID<TESForm>   bgsloadgamebuffer.h:123
namespace f4m_1400a7410 {
extern bool BGSLoadGameBuffer_LoadFormID(void*, uint32_t*);
extern void* TESForm_GetFormByNumericID(uint32_t);
extern char DAT_1436cb140;

bool BGSLoadGameBuffer_LoadFormID_14(void* self, void** out)
{
    uint32_t x = 0;
    bool ok = BGSLoadGameBuffer_LoadFormID(self, &x);
    *out = TESForm_GetFormByNumericID(x);
    return ok;
}
}   // namespace f4m_1400a7410

// @f4 0x1400a7450
// BGSLoadGameBuffer::LoadFormID<TESGlobal>   bgsloadgamebuffer.h:123
namespace f4m_1400a7450 {
// src: PDB 1.10.155
class TESGlobal : public TESForm {
public:
    virtual ~TESGlobal();
};

struct BGSLoadGameBuffer;

// Callees
extern bool BGSLoadGameBuffer_LoadFormID(BGSLoadGameBuffer* buffer, uint32_t* formID); // src: PDB 1.10.155 BGSLoadGameBuffer::LoadFormID
extern TESForm* TESForm_GetFormByNumericID(uint32_t formID); // src: PDB 1.10.155 TESForm::GetFormByNumericID

// BGSLoadGameBuffer_LoadFormID_15 // src: PDB 1.10.155 BGSLoadGameBuffer::LoadFormID<TESGlobal>
bool BGSLoadGameBuffer_LoadFormID_15(BGSLoadGameBuffer* buffer, TESGlobal** form) {
    uint32_t formID = 0;
    bool success = BGSLoadGameBuffer_LoadFormID(buffer, &formID);
    TESForm* formObj = TESForm_GetFormByNumericID(formID);
    *form = dynamic_cast<TESGlobal*>(formObj);
    return success;
}
}   // namespace f4m_1400a7450

// @f4 0x1400a74b0
// BGSLoadGameBuffer::LoadFormID<TESKey>   bgsloadgamebuffer.h:123
namespace f4m_1400a74b0 {
struct TESForm; // src: PDB 1.10.155
struct TESKey; // src: PDB 1.10.155

// Load a uint32 form ID from the save buffer // src: PDB 1.10.155
int8_t __fastcall BGSLoadGameBuffer_LoadFormID(void *thisPtr, uint32_t *outFormID);

// Look up a TESForm pointer by numeric form ID // src: PDB 1.10.155
TESForm * __fastcall TESForm_GetFormByNumericID(uint32_t formID);

// Runtime dynamic cast helper // src: reasoned
TESKey * __fastcall RTDynamicCast(void *obj, void *unused1, void *srcType, void *dstType, uint32_t unused2);

// RTTI type descriptors
extern void * DAT_1436cb140; // TESForm RTTI Type Descriptor
extern void * DAT_1436d12f8; // TESKey RTTI Type Descriptor

// Load a TESKey form ID from the save buffer and dynamic-cast the result // src: PDB 1.10.155
int8_t __fastcall BGSLoadGameBuffer_LoadFormID_16(void *thisPtr, TESKey **arpForm) // src: PDB 1.10.155
{
    uint32_t iformID;
    iformID = 0;
    int8_t result = BGSLoadGameBuffer_LoadFormID(thisPtr, &iformID);
    TESForm *formByNumericID = TESForm_GetFormByNumericID(iformID);
    *arpForm = RTDynamicCast(formByNumericID, 0, (void *)&DAT_1436cb140, (void *)&DAT_1436d12f8, 0);
    return result;
}
}   // namespace f4m_1400a74b0

// @f4 0x1400a7510
// BGSLoadGameBuffer::LoadFormID<TESPackage>   bgsloadgamebuffer.h:123
namespace f4m_1400a7510 {
// src: RTTI (the cast target's type descriptor)
class TESPackage : public TESForm {};

struct FormReader;

bool BGSLoadGameBuffer_LoadFormID(FormReader* reader, unsigned int* formId);
TESForm* TESForm_GetFormByNumericID(unsigned int formId);

// Reads a form id and resolves it as a package, reporting whether the read succeeded.
bool BGSLoadGameBuffer_LoadFormID_17(FormReader* reader, TESPackage** result)
{
    unsigned int formId = 0;
    bool success = BGSLoadGameBuffer_LoadFormID(reader, &formId);
    *result = dynamic_cast<TESPackage*>(TESForm_GetFormByNumericID(formId));
    return success;
}
}   // namespace f4m_1400a7510

// @f4 0x1400a75d0
// BGSLoadGameBuffer::LoadFormID<TESTopic>   bgsloadgamebuffer.h:123
namespace f4m_1400a75d0 {
class TESTopic : public TESForm
{
public:
    virtual ~TESTopic();
};

bool BGSLoadGameBuffer_LoadFormID(void* stream, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id from the stream and resolves it to a topic.
bool BGSLoadGameBuffer_LoadFormID_19(void* stream, TESTopic*& topic)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(stream, &formID);
    topic = dynamic_cast<TESTopic*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace f4m_1400a75d0

// @f4 0x1400a7630
// BGSLoadGameBuffer::LoadFormID<TESTopicInfo>   bgsloadgamebuffer.h:123
namespace f4m_1400a7630 {
struct FormReader;

class TESTopicInfo : public TESForm
{
};

bool BGSLoadGameBuffer_LoadFormID(FormReader* reader, uint32_t* formId);
TESForm* TESForm_GetFormByNumericID(uint32_t formId);

bool BGSLoadGameBuffer_LoadFormID_20(FormReader* reader, TESTopicInfo*& topicInfo)
{
    uint32_t formId = 0;
    const bool read = BGSLoadGameBuffer_LoadFormID(reader, &formId);
    topicInfo = dynamic_cast<TESTopicInfo*>(TESForm_GetFormByNumericID(formId));
    return read;
}
}   // namespace f4m_1400a7630

// @f4 0x1400a7690
// RemoveFirstEqualFast<TESForm *,ArrayEqualFunctor<TESForm *,TESForm *>,BSTArrayHeapAllocator,TESForm *>   bstarrayalg.h:454
namespace f4m_1400a7690 {
struct ListedObject;

// A pointer array laid out as the engine's arrays are.
struct ObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqualFast_f(ObjectArray* array, ListedObject** object)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<ListedObject**>(array->allocator.data)[i] == *object) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = array->base.size - index - 1;
        if (tail < count) {
            count = tail;
        }
        array->base.MoveItems(array->allocator.data, index, array->base.size - count, count, sizeof(ListedObject*));
        --array->base.size;
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_1400a7690

// @f4 0x1400a7730
// RemoveFirstEqualFast<TESForm *,BSTArrayHeapAllocator,TESForm *>   bstarrayalg.h:462
namespace f4m_1400a7730 {
struct ListedObject;

// A pointer array laid out as the engine's arrays are.
struct ObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqualFast_2(ObjectArray* array, ListedObject** object)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<ListedObject**>(array->allocator.data)[i] == *object) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = array->base.size - index - 1;
        if (tail < count) {
            count = tail;
        }
        array->base.MoveItems(array->allocator.data, index, array->base.size - count, count, sizeof(ListedObject*));
        --array->base.size;
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_1400a7730

// @f4 0x1400a77d0
// RemoveFirstEqualFast<BGSKeyword const *,ArrayEqualFunctor<BGSKeyword const *,BGSKeyword const *>,BSTArrayHeapAllocator,BGSKeyword const *>   bstarrayalg.h:454
namespace f4m_1400a77d0 {
struct ListedObject;

// A pointer array laid out as the engine's arrays are.
struct ObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqualFast_3(ObjectArray* array, ListedObject** object)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<ListedObject**>(array->allocator.data)[i] == *object) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = array->base.size - index - 1;
        if (tail < count) {
            count = tail;
        }
        array->base.MoveItems(array->allocator.data, index, array->base.size - count, count, sizeof(ListedObject*));
        --array->base.size;
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_1400a77d0

// @f4 0x1400a7870
// RemoveFirstEqualFast<BGSKeyword const *,BSTArrayHeapAllocator,BGSKeyword const *>   bstarrayalg.h:462
namespace f4m_1400a7870 {
struct ListedObject;

// A pointer array laid out as the engine's arrays are.
struct ObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqualFast_4(ObjectArray* array, ListedObject** object)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<ListedObject**>(array->allocator.data)[i] == *object) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = array->base.size - index - 1;
        if (tail < count) {
            count = tail;
        }
        array->base.MoveItems(array->allocator.data, index, array->base.size - count, count, sizeof(ListedObject*));
        --array->base.size;
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_1400a7870

// @f4 0x1400a7ca0
// BSTArray<unsigned int,BSTArrayHeapAllocator>::BSTArray<unsigned int,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_1400a7ca0 {
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* DAT_142c4a948;

struct BSTArray_1400a7ca0 {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
    void* allocator;
};

extern "C" BSTArray_1400a7ca0* BSTArray_ctor(BSTArray_1400a7ca0* self, uint32_t count)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->size);
    struct {
        void* vtable;
        void* allocator;
    } functor;
    functor.vtable = &DAT_142c4a948;
    functor.allocator = self;
    BSTArrayBase_InitialReserve(&self->size, &functor, count, 4);
    return self;
}
}   // namespace f4m_1400a7ca0

// @f4 0x1400a7d00
// BSTArray<float,BSTArrayHeapAllocator>::BSTArray<float,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1400a7d00 {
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
}   // namespace f4m_1400a7d00

// @f4 0x1400a7d40
// BSTArray<BGSLocationRefType *,BSTArrayHeapAllocator>::BSTArray<BGSLocationRefType *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1400a7d40 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_4(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1400a7d40

// @f4 0x1400a7da0
// BSTArray<TESForm *,BSTArrayHeapAllocator>::BSTArray<TESForm *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1400a7da0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_7(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1400a7da0

// @f4 0x1400a7dc0
// BSTArray<BGSKeyword const *,BSTArrayHeapAllocator>::BSTArray<BGSKeyword const *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1400a7dc0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_8(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1400a7dc0

// @f4 0x1400a7de0
// BSTArray<BSTTuple<BGSKeyword const *,bool>,BSTArrayHeapAllocator>::BSTArray<BSTTuple<BGSKeyword const *,bool>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1400a7de0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_9(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1400a7de0

// @f4 0x1400a7e00
// BSTArray<BSTTuple<BSFixedString,BSFixedString>,BSTArrayHeapAllocator>::BSTArray<BSTTuple<BSFixedString,BSFixedString>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1400a7e00 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_10(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1400a7e00

// @f4 0x1400a7e90
// BSTArray<SubGraphData,BSTSmallArrayHeapAllocator<112> >::BSTArray<SubGraphData,BSTSmallArrayHeapAllocator<112> >   bstarray.inl:43
namespace f4m_1400a7e90 {
extern "C" void BSTArrayBase_ctor(void* a);
char* BSTArray_ctor_14(char* self)
{
    *(uint32_t*)self = 0x80000000;
    BSTArrayBase_ctor(self + 0x78);
    return self;
}
}   // namespace f4m_1400a7e90

// @f4 0x1400a7ec0
// BSTArray<SubgraphHandle,BSTSmallArrayHeapAllocator<8> >::BSTArray<SubgraphHandle,BSTSmallArrayHeapAllocator<8> >   bstarray.inl:43
namespace f4m_1400a7ec0 {
extern "C" void BSTArrayBase_ctor(void* a);
char* BSTArray_ctor_15(char* self)
{
    *(uint32_t*)self = 0x80000000;
    BSTArrayBase_ctor(self + 0x10);
    return self;
}
}   // namespace f4m_1400a7ec0

// @f4 0x1400a7f10
// BSTArray<BGSObjectInstance,BSTArrayHeapAllocator>::BSTArray<BGSObjectInstance,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1400a7f10 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_17(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1400a7f10

// @f4 0x1400a7f30
// BSTArray<BSFixedString,BSTArrayHeapAllocator>::BSTArray<BSFixedString,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1400a7f30 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_18(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1400a7f30

// @f4 0x1400a7f70
// BSTArray<bool,BSTArrayHeapAllocator>::BSTArray<bool,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1400a7f70 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_20(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1400a7f70

// @f4 0x1400a81f0
// BSTDefaultScatterTable<unsigned int,unsigned int>::BSTDefaultScatterTable<unsigned int,unsigned int>   bstscattertable.h:1679
namespace f4m_1400a81f0 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTDefaultScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1400a81f0

// @f4 0x1400a8360
// BSTScatterTable<unsigned int,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator,8>::BSTScatterTable<unsigned int,unsigned int,BSTScatterTableDef   bstscattertable.h:1593
namespace f4m_1400a8360 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1400a8360

// @f4 0x1400a8380
// BSTScatterTable<unsigned int,unsigned int,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator,8>::BSTScatterTable<unsigned int,unsigned int,BSTSetKeyValuePolicy,BSTScatt   bstscattertable.h:1593
namespace f4m_1400a8380 {
void BSTScatterTableBase_ctor_2(void* apThis);

void* BSTScatterTable_ctor_2(void* apThis)
{
	BSTScatterTableBase_ctor_2(apThis);
	return apThis;
}
}   // namespace f4m_1400a8380

// @f4 0x1400a8400
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<uns   bstscattertable.h:1012
namespace f4m_1400a8400 {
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

extern char DAT_1436cdad4;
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
    table->chainEnd = reinterpret_cast<HashEntry*>(&DAT_1436cdad4);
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
}   // namespace f4m_1400a8400

// @f4 0x1400a84e0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned int,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,u   bstscattertable.h:1012
namespace f4m_1400a84e0 {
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

extern char DAT_1436d13e4;
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* heap, int* state);
extern void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// Initializes an empty scatter table with its capacity rounded up to a power of two and every entry marked free.
HashTable* BSTScatterTableBase_ctor_2(HashTable* table, uint32_t count)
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
    table->chainEnd = reinterpret_cast<HashEntry*>(&DAT_1436d13e4);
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
}   // namespace f4m_1400a84e0

// @f4 0x1400ab2d0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned int,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,u   bstscattertable.h:1024
namespace f4m_1400ab2d0 {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor_2(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace f4m_1400ab2d0

// @f4 0x1400ad250
// BSTArray<BGSLocationRefType *,BSTArrayHeapAllocator>::operator[]   bstarray.inl:471
namespace f4m_1400ad250 {
// BSTArray_op_at_3: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_1400ad250 {
    uint64_t* data;  // 00

    uint64_t* BSTArray_op_at_3(uint32_t a_index);
};

uint64_t* Object_1400ad250::BSTArray_op_at_3(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_1400ad250

// @f4 0x1400ad290
// BSTArray<TESForm *,BSTArrayHeapAllocator>::operator[]   bstarray.inl:471
namespace f4m_1400ad290 {
// BSTArray_op_at_7: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_1400ad290 {
    uint64_t* data;  // 00

    uint64_t* BSTArray_op_at_7(uint32_t a_index);
};

uint64_t* Object_1400ad290::BSTArray_op_at_7(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_1400ad290

// @f4 0x1400ad2a0
// BSTArray<BGSKeyword const *,BSTArrayHeapAllocator>::operator[]   bstarray.inl:471
namespace f4m_1400ad2a0 {
// BSTArray_op_at_8: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_1400ad2a0 {
    uint64_t* data;  // 00

    uint64_t* BSTArray_op_at_8(uint32_t a_index);
};

uint64_t* Object_1400ad2a0::BSTArray_op_at_8(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_1400ad2a0

// @f4 0x1400ad6b0
// ArrayEqualFunctor<BGSLocationRefType *,BGSLocationRefType *>::operator()   bstarrayalg.h:184
namespace f4m_1400ad6b0 {
bool ArrayEqualFunctor_op_call(void* apThis, void** appLeft, void** appRight)
{
	return *appLeft == *appRight;
}
}   // namespace f4m_1400ad6b0

// @f4 0x1400ad6c0
// ArrayEqualFunctor<BGSLocationRefType *,BGSLocationRefType const *>::operator()   bstarrayalg.h:184
namespace f4m_1400ad6c0 {
bool ArrayEqualFunctor_op_call_2(void* apThis, void** appLeft, void** appRight)
{
	return *appLeft == *appRight;
}
}   // namespace f4m_1400ad6c0

// @f4 0x1400ad6d0
// ArrayEqualFunctor<TESForm *,TESForm *>::operator()   bstarrayalg.h:184
namespace f4m_1400ad6d0 {
bool ArrayEqualFunctor_op_call_3(void* apThis, void** appLeft, void** appRight)
{
	return *appLeft == *appRight;
}
}   // namespace f4m_1400ad6d0

// @f4 0x1400ad700
// TESForm::DefaultFormIDResolver<BGSGodRays>::operator()   tesform.h:1147
namespace f4m_1400ad700 {
class BGSGodRays : public TESForm {};
extern TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// src: RTTI for TESForm and BGSGodRays; looks up a form and checks the requested type.
BGSGodRays* LookupGodRays(void* context, const uint32_t* formID)
{
    (void)context;
    return dynamic_cast<BGSGodRays*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_1400ad700

// @f4 0x1400ad760
// TESForm::DefaultFormIDResolver<TESWorldSpace>::operator()   tesform.h:1147
namespace f4m_1400ad760 {
class TESWorldSpace : public TESForm {};
extern TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// src: RTTI for TESForm and TESWorldSpace; looks up a form and checks the requested type.
TESWorldSpace* LookupWorldSpace(void* context, const uint32_t* formID)
{
    (void)context;
    return dynamic_cast<TESWorldSpace*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_1400ad760

// @f4 0x1400adb50
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> >::`scalar deleting destructor'
namespace f4m_1400adb50 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c496c8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTArrayAllocatorFunctor_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c496c8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1400adb50

// @f4 0x1400adc00
// BSTScatterTableEntry<unsigned int,unsigned int,BSTSetKeyValuePolicy>::`scalar deleting destructor'
namespace f4m_1400adc00 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, (a set: no value)>: one slot of the hash table.
struct UintSetEntry {
    uint32_t key;
    UintSetEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintSetEntry* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintSetEntry* UintSetEntry::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_1400adc00

// @f4 0x1400b0900
// BSTArray<BGSLocationRefType *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1400b0900 {
struct BGSLocationRefType;  // BGSLocationRefType

// BSTArray<BGSLocationRefType*, BSTArrayHeapAllocator>
struct BGSLocationRefTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_8(BGSLocationRefType* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BGSLocationRefTypePtrArray::BSTArray_Add_8(BGSLocationRefType* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BGSLocationRefType*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BGSLocationRefType**>(data)[index]) BGSLocationRefType*(item);
    }
    return index;
}
}   // namespace f4m_1400b0900

// @f4 0x1400b09c0
// BSTArray<TESForm *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1400b09c0 {
struct TESForm;  // TESForm

// BSTArray<TESForm*, BSTArrayHeapAllocator>
struct TESFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_10(TESForm* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t TESFormPtrArray::BSTArray_Add_10(TESForm* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(TESForm*));
    if (index != (uint32_t)-1) {
        new (&static_cast<TESForm**>(data)[index]) TESForm*(item);
    }
    return index;
}
}   // namespace f4m_1400b09c0

// @f4 0x1400b0a20
// BSTArray<BGSKeyword const *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1400b0a20 {
struct BGSKeyword;  // BGSKeyword

// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_11(BGSKeyword* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BGSKeywordPtrArray::BSTArray_Add_11(BGSKeyword* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BGSKeyword*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BGSKeyword**>(data)[index]) BGSKeyword*(item);
    }
    return index;
}
}   // namespace f4m_1400b0a20

// @f4 0x1400b0c60
// BSTObjectArena<SubGraphData,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:176
namespace f4m_1400b0c60 {
extern void* BSTObjectArena_Reserve();
extern void SubGraphData_ctor(void*, void*);

struct S { char pad[0x38]; uint32_t field; };

uint32_t BSTObjectArena_Add(S* self, void* arg)
{
    void* p = BSTObjectArena_Reserve();
    if (p)
        SubGraphData_ctor(p, arg);
    return self->field - 1;
}
}   // namespace f4m_1400b0c60

// @f4 0x1400b13f0
// BSTArray<BGSLocationRefType *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1400b13f0 {
struct BGSLocationRefType;  // BGSLocationRefType

// BSTArray<BGSLocationRefType*, BSTArrayHeapAllocator>
struct BGSLocationRefTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSLocationRefTypePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSLocationRefType*));
}
}   // namespace f4m_1400b13f0

// @f4 0x1400b1470
// BSTArray<TESForm *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1400b1470 {
struct TESForm;  // TESForm

// BSTArray<TESForm*, BSTArrayHeapAllocator>
struct TESFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESFormPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESForm*));
}
}   // namespace f4m_1400b1470

// @f4 0x1400b14b0
// BSTArray<BGSKeyword const *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1400b14b0 {
struct BGSKeyword;  // BGSKeyword

// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSKeywordPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSKeyword*));
}
}   // namespace f4m_1400b14b0

// @f4 0x1400b16c0
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> >::Allocate   bstarray.h:838
namespace f4m_1400b16c0 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_Allocate(Obj* self, int b, int c) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, b, c, 16); }
}   // namespace f4m_1400b16c0

// @f4 0x1400b16d0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,unsigned int,BSTSetKeyValuePolicy> >::Allocate   bstscattertable.h:1665
namespace f4m_1400b16d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, static_cast<uint64_t>(count) * 16, 0, false);
}
}   // namespace f4m_1400b16d0

// @f4 0x1400b1ec0
// BSTObjectArena<SubGraphData,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_1400b1ec0 {
struct FixedName {
  const char *entry;
};
void BSFixedString_dtor(FixedName *);
void BSTArrayBase_dtor(BSTArrayBase *);
struct SmallAllocator {
  unsigned flags;
  union {
    void *heap;
    void *embedded;
  };
  void BSTSmallArrayHeapAllocatorCore_Deallocate();
  void *data() { return flags >> 31 ? &embedded : heap; }
};
template <class T> struct SmallArray : SmallAllocator, BSTArrayBase {
  void dispose() {
    if (data()) {
      unsigned active = size;
      T *item = static_cast<T *>(data());
      if (active) {
        size_t remaining = active;
        do {
          item->~T();
          ++item;
        } while (--remaining);
      }
      BSTSmallArrayHeapAllocatorCore_Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
};
struct Name : FixedName {
  ~Name() { BSFixedString_dtor(this); }
};
struct Record {
  void *type;
  SmallArray<unsigned> indices;
  SmallArray<void *> objects;
  SmallArray<Name> names;
  void *owner;
  FixedName label;
  void *context[2];
  void dispose() {
    BSFixedString_dtor(&label);
    names.dispose();
    objects.dispose();
    indices.dispose();
  }
};
struct Page {
  Record entries[32];
  Page *next;
};
struct RecordQueue {
  void *allocator;
  Page *head, **tailLink, *tail, *spare;
  Record *write, *read;
  unsigned count;
  void BSTObjectArenaScrapAlloc_Deallocate(Page *);
  void removePage(bool freePage) {
    Page *next = head->next;
    if (head == tail) {
      write = 0;
      read = 0;
      tailLink = &head;
      tail = 0;
    } else {
      read = reinterpret_cast<Record *>(next);
    }
    if (freePage)
      BSTObjectArenaScrapAlloc_Deallocate(head);
    else {
      head->next = spare;
      spare = head;
    }
    head = next;
  }
  void BSTObjectArena_Clear(bool freePages);
};
void RecordQueue::BSTObjectArena_Clear(bool freePages) {
  while (count) {
    read->dispose();
    if (++read >= head->entries + 32)
      removePage(freePages);
    --count;
  }
  while (head)
    removePage(freePages);
  tail = 0;
  write = 0;
  read = 0;
  tailLink = &head;
  if (freePages)
    while (spare) {
      Page *next = spare->next;
      BSTObjectArenaScrapAlloc_Deallocate(spare);
      spare = next;
    }
}
}   // namespace f4m_1400b1ec0

// @f4 0x1400b23d0
// BSTObjectArena<SubGraphData,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_1400b23d0 {
struct Object
{
    uint8_t unknown000[0x8];
    uint8_t* base;
    uint8_t unknown010[0x20];
    uint8_t* cursor;
    int32_t remaining;
};

void SubGraphData_dtor(uint8_t* buffer);
void BSTObjectArena_RemoveHeadPage(Object* object, uint8_t flag);

void BSTObjectArena_ClearFront(Object* object, uint8_t flag)
{
    SubGraphData_dtor(object->cursor);
    uint8_t* limit = object->base + 0xe00;
    object->cursor += 0x70;
    if (object->cursor >= limit)
        BSTObjectArena_RemoveHeadPage(object, flag);
    --object->remaining;
}
}   // namespace f4m_1400b23d0

// @f4 0x1400b26c0
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> >::Deallocate   bstarray.h:847
namespace f4m_1400b26c0 {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_Deallocate()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(allocator);
}
}   // namespace f4m_1400b26c0

// @f4 0x1400b26d0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,unsigned int,BSTSetKeyValuePolicy> >::Deallocate   bstscattertable.h:1666
namespace f4m_1400b26d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1400b26d0

// @f4 0x1400b2940
// BSTArray<TESForm *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1400b2940 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_10()
{
}
}   // namespace f4m_1400b2940

// @f4 0x1400b2950
// BSTArray<BGSKeyword const *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1400b2950 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_11()
{
}
}   // namespace f4m_1400b2950

// @f4 0x1400b3270
// BSTArray<unsigned int,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1400b3270 {
extern "C" void BSTArrayBase_InitialReserve(void* base, void* functor, uint32_t cap, uint32_t itemSize);
extern "C" void* DAT_142c4a948;
struct Functor { void* vtbl; void* alloc; };
void BSTArray_InitialReserve(void* self, uint32_t cap)
{
    Functor f;
    f.vtbl = &DAT_142c4a948;
    f.alloc = self;
    BSTArrayBase_InitialReserve((char*)self + 0x10, &f, cap, 4);
}
}   // namespace f4m_1400b3270

// @f4 0x1400b3550
// BSTArray<TESForm *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1400b3550 {
struct TESForm;  // TESForm

// BSTArray<TESForm*, BSTArrayHeapAllocator>
struct TESFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESFormPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(TESForm*));
}
}   // namespace f4m_1400b3550

// @f4 0x1400b3580
// BSTArray<BGSKeyword const *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1400b3580 {
struct BGSKeyword;  // BGSKeyword

// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSKeywordPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BGSKeyword*));
}
}   // namespace f4m_1400b3580

// @f4 0x1400b3790
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,unsigned int,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int   bstscattertable.h:148
namespace f4m_1400b3790 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1400b3790

// @f4 0x1400b37f0
// BSTObjectArena<SubGraphData,BSTObjectArenaScrapAlloc,32>::PageEnd   bstobjectarena.h:66
namespace f4m_1400b37f0 {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEnd_2(Obj* self) { return (Obj*)((char*)self + 0xe00); }
}   // namespace f4m_1400b37f0

// @f4 0x1400b38b0
// BSTSmallArrayHeapAllocator<16>::QBuffer   bstsmallarray.inl:68
namespace f4m_1400b38b0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1400b38b0 {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* BSTSmallArrayHeapAllocator_QBuffer();
};

void* Cls1400b38b0::BSTSmallArrayHeapAllocator_QBuffer()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}
}   // namespace f4m_1400b38b0

// @f4 0x1400b3910
// BSTSmallArrayHeapAllocator<112>::QBuffer   bstsmallarray.inl:77
namespace f4m_1400b3910 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1400b3910 {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* BSTSmallArrayHeapAllocator_QBuffer_4();
};

void* Cls1400b3910::BSTSmallArrayHeapAllocator_QBuffer_4()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}
}   // namespace f4m_1400b3910

// @f4 0x1400b3990
// BSTObjectArena<SubGraphData,BSTObjectArenaScrapAlloc,32>::QEmpty   bstobjectarena.h:157
namespace f4m_1400b3990 {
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
}   // namespace f4m_1400b3990

// @f4 0x1400b3e20
// BSTSmallArrayHeapAllocator<16>::Reallocate   bstsmallarray.inl:50
namespace f4m_1400b3e20 {
// The part of a small-buffer array block that does not depend on the buffer size.  src: modding community (Buffout 4 PDB)
class BSTSmallArrayHeapAllocatorCore {
public:
    // BSTSmallArrayHeapAllocatorCore::Reallocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
};

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
};

// Moves the items into a block with room for minCount (local or on the heap).  src: modding community (Buffout 4 PDB)
template <>
bool BSTSmallArrayHeapAllocator<16>::Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize)
{
    return BSTSmallArrayHeapAllocatorCore_Reallocate(minCount, frontCount, shiftCount, backCount, itemSize, 16);
}
}   // namespace f4m_1400b3e20

// @f4 0x1400b4f40
// BSTArray<TESForm *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1400b4f40 {
struct TESForm;  // TESForm

// BSTArray<TESForm*, BSTArrayHeapAllocator>
struct TESFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void TESFormPtrArray::BSTArray_RemoveFast(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(TESForm*));
    size -= count;
}
}   // namespace f4m_1400b4f40

// @f4 0x1400b4fa0
// BSTArray<BGSKeyword const *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1400b4fa0 {
struct BGSKeyword;  // BGSKeyword

// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_2(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BGSKeywordPtrArray::BSTArray_RemoveFast_2(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BGSKeyword*));
    size -= count;
}
}   // namespace f4m_1400b4fa0

// @f4 0x1400b55a0
// BSTObjectArena<SubGraphData,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1400b55a0 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* queue, void* page);

struct Page_1400b55a0 {
    uint8_t items[0xe00];
    Page_1400b55a0* next;
};

struct ChunkQueue_1400b55a0 {
    uint64_t unk00;
    Page_1400b55a0* head;
    Page_1400b55a0** tailNext;
    Page_1400b55a0* tail;
    Page_1400b55a0* freeList;
    uint8_t* headPtr;
    uint8_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage_1400b55a0(ChunkQueue_1400b55a0* queue, bool freePages) {
    Page_1400b55a0* cur = queue->head;
    Page_1400b55a0* next = cur->next;
    if (cur == queue->tail) {
        queue->tailNext = &queue->head;
        queue->headPtr = 0;
        queue->curItem = 0;
        queue->tail = 0;
    } else {
        queue->curItem = next->items;
    }
    if (freePages) {
        BSTObjectArenaScrapAlloc_Deallocate(queue, cur);
    } else {
        cur->next = queue->freeList;
        queue->freeList = queue->head;
    }
    queue->head = next;
}
}   // namespace f4m_1400b55a0

// @f4 0x1400b5690
// BSTObjectArena<SubGraphData,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_1400b5690 {
struct Pool_1400b5690;

extern "C" void* BSTObjectArenaScrapAlloc_Allocate(Pool_1400b5690* pool, unsigned int size);

struct Block_1400b5690
{
    unsigned char data[0xe00];
    Block_1400b5690* next;
};

struct Pool_1400b5690
{
    unsigned char pad_0[0x10];
    Block_1400b5690** tail;
    Block_1400b5690* current;
    Block_1400b5690* recycled;
    unsigned char* cursor;
    Block_1400b5690* first;
    unsigned int allocCount;
};

// src: reasoned name
void* PoolAlloc_1400b5690(Pool_1400b5690* pool)
{
    Block_1400b5690* block = pool->current;
    if (block == 0 || pool->cursor == block->data + 0xe00)
    {
        Block_1400b5690* fresh = pool->recycled;
        if (fresh != 0)
        {
            pool->recycled = fresh->next;
        }
        else
        {
            fresh = (Block_1400b5690*)BSTObjectArenaScrapAlloc_Allocate(pool, 0xe08);
        }
        if (fresh != 0)
        {
            Block_1400b5690** link = &fresh->next;
            *link = 0;
            Block_1400b5690** oldTail = pool->tail;
            *oldTail = fresh;
            pool->tail = link;
        }
        pool->current = fresh;
        pool->cursor = fresh->data;
        if (pool->first == 0)
        {
            pool->first = fresh;
        }
    }
    unsigned char* result = pool->cursor;
    ++pool->allocCount;
    pool->cursor = result + 0x70;
    return result;
}
}   // namespace f4m_1400b5690

// @f4 0x1429a5fb0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429a5fc0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429a5fc0

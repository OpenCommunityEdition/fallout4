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

// @f4 0x1400a21e0
// <lambda_cff319dea46f373d07d8f0aced7ef9df>::operator()   bgsbasealias.h:166
namespace f4m_1400a21e0 {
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
int lambda_cff319de_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1400a21e0

// @f4 0x1400a2210
// <lambda_cff319dea46f373d07d8f0aced7ef9df>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_1400a2210 {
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
int lambda_cff319de(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1400a2210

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

// @f4 0x1400a48e0
// BSTArray<NiAVObject *,BSTArrayHeapAllocator>::ConstructItems<NiAVObject * const &>   bstarray.inl:1352
namespace f4m_1400a48e0 {
struct PointerEntry {
    PointerEntry(const PointerEntry& source) : value(source.value) {}
    void* value;
};

void BSTArray_ConstructItems_2(BSTArrayHeapAllocator* allocator, uint32_t start, uint32_t count, const PointerEntry* value)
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
}   // namespace f4m_1400a48e0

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

// @f4 0x1400a6e70
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiPoint3,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFix   bstscattertable.h:962
namespace f4m_1400a6e70 {
struct HashSlot
{
    const char* key;
    uint64_t value[2];
    HashSlot* next;
};

struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    HashSlot* endOfChain;
    void* allocator;
    HashSlot* slots;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeSlots(HashSlot* slots)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, slots, false);
}

void BSFixedString_dtor(const char** key);

typedef void (*ClearSlot)(const char** key, uint64_t* value);

void BSTScatterTableBase_KillTable_5(HashTable* table, ClearSlot clear, bool releaseStorage)
{
    HashSlot* slot = table->slots;
    if (slot)
    {
        uint32_t remaining = table->capacity;
        while (remaining != 0)
        {
            --remaining;
            if (slot->next)
            {
                clear(&slot->key, slot->value);
                slot->next = 0;
                BSFixedString_dtor(&slot->key);
            }
            ++slot;
        }

        if (releaseStorage)
        {
            FreeSlots(table->slots);
            table->capacity = 0;
            table->slots = 0;
        }
    }
    else
    {
        table->capacity = 0;
    }

    table->freeCount = table->capacity;
    table->nextFree = table->capacity;
}
}   // namespace f4m_1400a6e70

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

// @f4 0x1400a7230
// BGSLoadGameBuffer::LoadFormID<BGSScene>   bgsloadgamebuffer.h:123
namespace f4m_1400a7230 {
extern "C" bool BGSLoadGameBuffer_LoadFormID(void* self, int* out);
extern "C" void* TESForm_GetFormByNumericID(int x);
extern "C" void* __RTDynamicCast(void* p, long off, void* src, void* dst, int flags);
extern "C" char DAT_1436cb140;
extern "C" char DAT_1436d1578;
uint8_t BGSLoadGameBuffer_LoadFormID_9(void* self, void** out)
{
    int x = 0;
    bool ok = BGSLoadGameBuffer_LoadFormID(self, &x);
    void* p = TESForm_GetFormByNumericID(x);
    void* r = __RTDynamicCast(p, 0, &DAT_1436cb140, &DAT_1436d1578, 0);
    *out = r;
    return ok;
}
}   // namespace f4m_1400a7230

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

// @f4 0x1400a73b0
// BGSLoadGameBuffer::LoadFormID<TESFaction>   bgsloadgamebuffer.h:123
namespace f4m_1400a73b0 {
extern bool BGSLoadGameBuffer_LoadFormID(void*, uint32_t*);
extern void* TESForm_GetFormByNumericID(uint32_t);
extern char DAT_1436cb140;
extern char DAT_1436d1500;

bool BGSLoadGameBuffer_LoadFormID_13(void* self, void** out)
{
    uint32_t x = 0;
    bool ok = BGSLoadGameBuffer_LoadFormID(self, &x);
    void* p = TESForm_GetFormByNumericID(x);
    *out = __RTDynamicCast(p, 0, &DAT_1436cb140, &DAT_1436d1500, 0);
    return ok;
}
}   // namespace f4m_1400a73b0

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

// @f4 0x1400a7570
// BGSLoadGameBuffer::LoadFormID<TESQuest>   bgsloadgamebuffer.h:123
namespace f4m_1400a7570 {
extern bool BGSLoadGameBuffer_LoadFormID(void*, uint32_t*);
extern void* TESForm_GetFormByNumericID(uint32_t);
extern char DAT_1436cb140;
extern char DAT_1436d1598;

bool BGSLoadGameBuffer_LoadFormID_18(void* self, void** out)
{
    uint32_t x = 0;
    bool ok = BGSLoadGameBuffer_LoadFormID(self, &x);
    void* p = TESForm_GetFormByNumericID(x);
    *out = __RTDynamicCast(p, 0, &DAT_1436cb140, &DAT_1436d1598, 0);
    return ok;
}
}   // namespace f4m_1400a7570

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

// @f4 0x1400a79b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,unsigned int,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int   bstscattertable.h:438
namespace f4m_1400a79b0 {
struct ScatterEntry_1400a79b0 {
    uint32_t key;
    ScatterEntry_1400a79b0* next;
    ScatterEntry_1400a79b0(const uint32_t& newKey, ScatterEntry_1400a79b0* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_1400a79b0;
extern ScatterEntry_1400a79b0* BSTScatterTableKernel_GetNewEntry(ScatterTable_1400a79b0* table, ScatterEntry_1400a79b0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1400a79b0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1400a79b0* sentinel;
    bool SetAt(ScatterEntry_1400a79b0* entries, uint32_t hash, const uint32_t* key);
};

// src: PC_PDB_2019 0x1400a79b0
bool ScatterTable_1400a79b0::SetAt(ScatterEntry_1400a79b0* entries, uint32_t hash, const uint32_t* key) {
    bool result = false;
    if (entries) {
        ScatterEntry_1400a79b0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1400a79b0(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1400a79b0* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1400a79b0* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_1400a79b0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1400a79b0(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1400a79b0), entry, sizeof(ScatterEntry_1400a79b0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1400a79b0(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1400a79b0

// @f4 0x1400a7b00
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned int,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,u   bstscattertable.h:1058
namespace f4m_1400a7b00 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_1400a7b00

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

// @f4 0x1400a7d60
// BSTArray<NiAVObject *,BSTArrayHeapAllocator>::BSTArray<NiAVObject *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1400a7d60 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_5(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1400a7d60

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

// @f4 0x1400a8250
// BSTHashMap<unsigned int,unsigned int,BSTDefaultScatterTable>::BSTHashMap<unsigned int,unsigned int,BSTDefaultScatterTable>   bsthashmap.h:455
namespace f4m_1400a8250 {
struct Object
{
    uint8_t unknown000[0x8];
    uint8_t unknown008;
};

void BSTScatterTableBase_ctor(uint8_t* data);

Object* BSTHashMap_ctor(Object* object)
{
    BSTScatterTableBase_ctor(&object->unknown008);
    return object;
}
}   // namespace f4m_1400a8250

// @f4 0x1400a82b0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,unsigned int,BSTDefaultScatterTable<unsigned int,unsigned int> > >::BSTHashMapBase<BSTHashMapTraits<unsigned int,unsigned int,BSTDefaultScatterTable<unsign   bsthashmap.h:153
namespace f4m_1400a82b0 {
extern "C" void BSTScatterTableBase_ctor(void* p);
void* BSTHashMapBase_ctor(void* self) { BSTScatterTableBase_ctor((char*)self + 8); return self; }
}   // namespace f4m_1400a82b0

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

// @f4 0x1400a87e0
// BSTSet<unsigned int,BSTScatterTableDefaultHashPolicy>::BSTSet<unsigned int,BSTScatterTableDefaultHashPolicy>   bstset.h:192
namespace f4m_1400a87e0 {
extern "C" void BSTScatterTableBase_ctor_2(void* p);
void* BSTSet_ctor(void* self) { BSTScatterTableBase_ctor_2((char*)self + 8); return self; }
}   // namespace f4m_1400a87e0

// @f4 0x1400a8820
// BSTSetBase<BSTSetTraits<unsigned int,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::BSTSetBase<BSTSetTraits<unsigned int,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocato   bstset.h:60
namespace f4m_1400a8820 {
extern "C" void BSTScatterTableBase_ctor_2(void* p);
void* BSTSetBase_ctor(void* self) { BSTScatterTableBase_ctor_2((char*)self + 8); return self; }
}   // namespace f4m_1400a8820

// @f4 0x1400a88a0
// BSTSmallArray<SubGraphData,1>::BSTSmallArray<SubGraphData,1>   bstsmallarray.inl:129
namespace f4m_1400a88a0 {
extern "C" void BSTArrayBase_ctor(void* p);
struct S { uint32_t f0; char pad[4]; char field[0x78]; };
S* BSTSmallArray_ctor_2(S* self) { self->f0 = 0x80000000u; BSTArrayBase_ctor((char*)self + 0x78); return self; }
}   // namespace f4m_1400a88a0

// @f4 0x1400a88d0
// BSTSmallArray<SubgraphHandle,1>::BSTSmallArray<SubgraphHandle,1>   bstsmallarray.inl:129
namespace f4m_1400a88d0 {
extern "C" void BSTArrayBase_ctor(void* p);
struct S { uint32_t f0; char pad[4]; char field[0x10]; };
S* BSTSmallArray_ctor_3(S* self) { self->f0 = 0x80000000u; BSTArrayBase_ctor((char*)self + 0x10); return self; }
}   // namespace f4m_1400a88d0

// @f4 0x1400aa450
// BSTObjectArena<NiAVObject *,BSTObjectArenaScrapAlloc,32>::Iterator::Iterator   bstobjectarena.h:526
namespace f4m_1400aa450 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTObjectArena_Iterator_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1400aa450

// @f4 0x1400aa460
// BSTObjectArena<NiAVObject *,BSTObjectArenaScrapAlloc,32>::Iterator::Iterator   bstobjectarena.h:474
namespace f4m_1400aa460 {
struct Pair16 {
    uint64_t a;
    uint64_t b;
};

Pair16* BSTObjectArena_Iterator_ctor_2(Pair16* self, const Pair16* src)
{
    self->a = src->a;
    self->b = src->b;
    return self;
}
}   // namespace f4m_1400aa460

// @f4 0x1400aa840
// BSSimpleList<Crime *>::~BSSimpleList<Crime *>   bssimplelist.inl:40
namespace f4m_1400aa840 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct PointerList
{
    void* value;
    PointerList* next;

    void BSSimpleList_dtor_2();
};

inline void ReleaseListNode(void* node)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, node, false);
}

void PointerList::BSSimpleList_dtor_2()
{
    while (next)
    {
        PointerList* remaining = next->next;
        next->next = 0;
        PointerList* detached = next;
        if (detached)
        {
            detached->BSSimpleList_dtor_2();
            ReleaseListNode(detached);
        }
        next = remaining;
    }
    value = 0;
}
}   // namespace f4m_1400aa840

// @f4 0x1400aaa20
// BSTArray<float,BSTArrayHeapAllocator>::~BSTArray<float,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1400aaa20 {
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<float, BSTArrayHeapAllocator>
struct FloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void FloatArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1400aaa20

// @f4 0x1400aaaa0
// BSTArray<BGSLocationRefType *,BSTArrayHeapAllocator>::~BSTArray<BGSLocationRefType *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1400aaaa0 {
struct BGSLocationRefType;  // BGSLocationRefType
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSLocationRefType*, BSTArrayHeapAllocator>
struct BGSLocationRefTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSLocationRefTypePtrArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1400aaaa0

// @f4 0x1400aaae0
// BSTArray<DECAL_CREATION_DATA *,BSTArrayHeapAllocator>::~BSTArray<DECAL_CREATION_DATA *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1400aaae0 {
struct DECAL_CREATION_DATA;  // DECAL_CREATION_DATA
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<DECAL_CREATION_DATA*, BSTArrayHeapAllocator>
struct DECAL_CREATION_DATAPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_4();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void DECAL_CREATION_DATAPtrArray::BSTArray_dtor_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1400aaae0

// @f4 0x1400aab20
// BSTArray<NiAVObject *,BSTArrayHeapAllocator>::~BSTArray<NiAVObject *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1400aab20 {
struct NiAVObject;  // NiAVObject
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NiAVObject*, BSTArrayHeapAllocator>
struct NiAVObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_5();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NiAVObjectPtrArray::BSTArray_dtor_5()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1400aab20

// @f4 0x1400aaba0
// BSTArray<TESForm *,BSTArrayHeapAllocator>::~BSTArray<TESForm *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1400aaba0 {
struct TESForm;  // TESForm
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESForm*, BSTArrayHeapAllocator>
struct TESFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_7();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESFormPtrArray::BSTArray_dtor_7()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1400aaba0

// @f4 0x1400aabe0
// BSTArray<BGSKeyword const *,BSTArrayHeapAllocator>::~BSTArray<BGSKeyword const *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1400aabe0 {
struct BGSKeyword;  // BGSKeyword
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_8();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSKeywordPtrArray::BSTArray_dtor_8()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1400aabe0

// @f4 0x1400aac20
// BSTArray<BSTTuple<BGSKeyword const *,bool>,BSTArrayHeapAllocator>::~BSTArray<BSTTuple<BGSKeyword const *,bool>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1400aac20 {
struct BSTTupleBGSKeywordBool;  // BSTTuple<BGSKeyword*,bool>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<BGSKeyword*,bool>, BSTArrayHeapAllocator>
struct BSTTupleBGSKeywordBoolArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_9();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleBGSKeywordBoolArray::BSTArray_dtor_9()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1400aac20

// @f4 0x1400aac60
// BSTArray<BSTTuple<BSFixedString,BSFixedString>,BSTArrayHeapAllocator>::~BSTArray<BSTTuple<BSFixedString,BSFixedString>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1400aac60 {
void BSFixedString_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_dtor_10(int64_t *argument1)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        BSFixedString_dtor((uint64_t)(value1 + 8));
        BSFixedString_dtor((uint64_t)(value1));
        value1 = value1 + 0x10;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1));
  return;
}
}   // namespace f4m_1400aac60

// @f4 0x1400aad90
// BSTArray<SubGraphData,BSTSmallArrayHeapAllocator<112> >::~BSTArray<SubGraphData,BSTSmallArrayHeapAllocator<112> >   bstarray.inl:155
namespace f4m_1400aad90 {
struct ReferencePtr;

struct InlineArrayStorage
{
    uint32_t capacityAndFlags;
    union
    {
        void* heap;
        uint64_t inlineValue;
    };
    uint32_t count;
};

struct ReferenceGroup
{
    uint64_t groupKey;
    InlineArrayStorage keys;
    InlineArrayStorage values;
    InlineArrayStorage references;
    uint64_t groupFlags;
    ReferencePtr* owner;
    uint64_t groupState60;
    uint64_t groupState68;
};

struct ReferenceGroupStorage
{
    uint32_t capacityAndFlags;
    union
    {
        ReferenceGroup* heap;
        ReferenceGroup inlineGroup;
    };

    ReferenceGroup* Data()
    {
        return (capacityAndFlags & 0x80000000u) ? &inlineGroup : heap;
    }
};

struct ReferenceGroups
{
    ReferenceGroupStorage storage;
    uint32_t count;

    void BSTArray_dtor_14();
};

void BSTArray_DestructItems(ReferenceGroups* groups, uint32_t first, uint32_t count);
void BSTSmallArrayHeapAllocatorCore_Deallocate(ReferenceGroupStorage* storage);
void BSTArrayBase_dtor(uint32_t* count);

void ReferenceGroups::BSTArray_dtor_14()
{
    if (storage.Data())
    {
        BSTArray_DestructItems(this, 0, count);
        BSTSmallArrayHeapAllocatorCore_Deallocate(&storage);
        count = 0;
    }
    return BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1400aad90

// @f4 0x1400aade0
// BSTArray<SubgraphHandle,BSTSmallArrayHeapAllocator<8> >::~BSTArray<SubgraphHandle,BSTSmallArrayHeapAllocator<8> >   bstarray.inl:155
namespace f4m_1400aade0 {
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void*);
extern "C" void BSTArrayBase_dtor(void*);
struct S { uint32_t flags; char pad04[4]; void* field08; uint32_t field10; };
void BSTArray_dtor_15(S* self)
{
    void* p = (self->flags & 0x80000000) ? (void*)&self->field08 : self->field08;
    if (p) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(self);
        self->field10 = 0;
    }
    return BSTArrayBase_dtor(&self->field10);
}
}   // namespace f4m_1400aade0

// @f4 0x1400aaea0
// BSTArray<BSFixedString,BSTArrayHeapAllocator>::~BSTArray<BSFixedString,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1400aaea0 {
extern void BSFixedString_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_dtor_17(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSFixedString_dtor(data);
                data += 8;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_1400aaea0

// @f4 0x1400aaf80
// BSTArray<bool,BSTArrayHeapAllocator>::~BSTArray<bool,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1400aaf80 {
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<bool, BSTArrayHeapAllocator>
struct BoolArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_19();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BoolArray::BSTArray_dtor_19()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1400aaf80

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

// @f4 0x1400ab530
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiPoint3,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFix   bstscattertable.h:1024
namespace f4m_1400ab530 {
// src: symbol map (destructor symbol)
struct BSFixedString
{
    ~BSFixedString();
    const char* data;   // 0x00
};

// One chained hash-map slot.  src: reasoned name
struct MapEntry_1400ab530
{
    BSFixedString key;              // 0x00
    uint64_t value;                 // 0x08
    uint64_t unk10;                 // 0x10
    MapEntry_1400ab530* next;       // 0x18
};

// src: reasoned name
struct HashMap_1400ab530
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry_1400ab530* buckets;    // 0x20
};

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void BSTScatterTableKernel_NoOpFunctor_4(MapEntry_1400ab530* entry, uint64_t* value);
void MemoryManager_UpdateInitState(void* global, int* flag);
void MemoryManager_Deallocate(void* global, void* block, bool mode);

void BSTScatterTableBase_dtor(HashMap_1400ab530* map)
{
    MapEntry_1400ab530* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    BSTScatterTableKernel_NoOpFunctor_4(entry, &entry->value);
                    entry->next = 0;
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        entry = map->buckets;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, entry, false);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace f4m_1400ab530

// @f4 0x1400ab960
// BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_1400ab960 {
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980[];
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void MemoryManager_Deallocate(void*, void*, void*);
extern "C" uint32_t BSInputEnableLayer_DecRef(void*);
struct S { void* field0; };
void BSTSmartPointer_dtor(S* self)
{
    void* p = self->field0;
    if (p && BSInputEnableLayer_DecRef(p) == 0) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Deallocate(&DAT_1438cc980, p, nullptr);
    }
}
}   // namespace f4m_1400ab960

// @f4 0x1400ab9c0
// BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_1400ab9c0 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};

void BipedAnim_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void BSTSmartPointer_dtor_2(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    BipedAnim_dtor(object);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, object, false);
}
}   // namespace f4m_1400ab9c0

// @f4 0x1400abaa0
// BSTTuple<BSFixedString,BSFixedString>::~BSTTuple<BSFixedString,BSFixedString>
namespace f4m_1400abaa0 {
extern "C" void BSFixedString_dtor(void*);
struct S { char pad[8]; char field8; };
void BSTTuple_dtor(S* self)
{
    BSFixedString_dtor(&self->field8);
    return BSFixedString_dtor(self);
}
}   // namespace f4m_1400abaa0

// @f4 0x1400acad0
// BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_1400acad0 {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void BipedAnim_dtor(Counted* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* BSTSmartPointer_op_assign_4(Handle* handle, Handle* other)
{
    Counted* incoming = other->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BipedAnim_dtor(previous);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace f4m_1400acad0

// @f4 0x1400acb50
// BSTSmartPointer<RefrInteraction,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_1400acb50 {
struct Counted { void* vtbl; volatile long refs; };
struct Holder { Counted* ptr; };
Holder* BSTSmartPointer_op_assign_5(Holder* self, Holder* src) {
    Counted* n = src->ptr;
    Counted* o = self->ptr;
    if (n == o) return self;
    if (n) _InterlockedIncrement(&n->refs);
    self->ptr = n;
    if (o && _InterlockedDecrement(&o->refs) == 0) {
        void** vt = (void**)o->vtbl;
        ((void(*)(Counted*, int))vt[0])(o, 1);
    }
    return self;
}
}   // namespace f4m_1400acb50

// @f4 0x1400acb90
// BSTSmartPointer<TBO_InstanceData,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_1400acb90 {
struct Counted { void* vtbl; volatile long refs; };
struct Holder { Counted* ptr; };
Holder* BSTSmartPointer_op_assign_6(Holder* self, Counted* n) {
    Counted* o = self->ptr;
    if (n == o) return self;
    if (n) _InterlockedIncrement(&n->refs);
    self->ptr = n;
    if (o && _InterlockedDecrement(&o->refs) == 0) {
        void** vt = (void**)o->vtbl;
        ((void(*)(Counted*, int))vt[0])(o, 1);
    }
    return self;
}
}   // namespace f4m_1400acb90

// @f4 0x1400acbe0
// NiPointer<ActorCause>::operator=   nismartpointer.h:155
namespace f4m_1400acbe0 {
struct IntrusiveResource;
struct ResourceHandle {
    IntrusiveResource* resource;
};
extern void ActorCause_DecRefCount(IntrusiveResource* resource);

// src: reasoned name; acquires the replacement before releasing the previous resource.
ResourceHandle* AssignResourceHandle(ResourceHandle* handle, IntrusiveResource* replacement)
{
    IntrusiveResource* previous = handle->resource;
    if (previous != replacement) {
        if (replacement)
            _InterlockedIncrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(replacement) + 0x14));
        handle->resource = replacement;
        if (previous)
            ActorCause_DecRefCount(previous);
    }
    return handle;
}
}   // namespace f4m_1400acbe0

// @f4 0x1400acc10
// NiPointer<AddCellGrassTask>::operator=   nismartpointer.h:143
namespace f4m_1400acc10 {
struct Counted { void* vtbl; char pad[0x28]; volatile long refs; };
struct Holder { Counted* ptr; };
Holder* NiPointer_op_assign_2(Holder* self, Holder* src) {
    Counted* n = src->ptr;
    Counted* o = self->ptr;
    if (o == n) return self;
    if (n) _InterlockedIncrement(&n->refs);
    self->ptr = n;
    if (o && _InterlockedDecrement(&o->refs) == 0) {
        void** vt = (void**)o->vtbl;
        ((void(*)(Counted*, int))vt[0])(o, 1);
    }
    return self;
}
}   // namespace f4m_1400acc10

// @f4 0x1400acc50
// NiPointer<AddCellGrassTask>::operator=   nismartpointer.h:155
namespace f4m_1400acc50 {
struct Counted { void* vtbl; char pad[0x28]; volatile long refs; };
struct Holder { Counted* ptr; };
Holder* NiPointer_op_assign_3(Holder* self, Counted* n) {
    Counted* o = self->ptr;
    if (o == n) return self;
    if (n) _InterlockedIncrement(&n->refs);
    self->ptr = n;
    if (o && _InterlockedDecrement(&o->refs) == 0) {
        void** vt = (void**)o->vtbl;
        ((void(*)(Counted*, int))vt[0])(o, 1);
    }
    return self;
}
}   // namespace f4m_1400acc50

// @f4 0x1400acc90
// NiPointer<BSLight>::operator=   nismartpointer.h:143
namespace f4m_1400acc90 {
struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct RefPtr
{
    RefCounted* object;
};

RefPtr& NiPointer_op_assign_4(RefPtr* self, RefPtr* source)
{
    RefCounted* next = source->object;
    RefCounted* previous = self->object;
    if (previous != next)
    {
        if (next != NULL)
            _InterlockedIncrement(&next->refCount);
        self->object = next;
        if (previous != NULL)
        {
            if (_InterlockedDecrement(&previous->refCount) == 0)
                previous->unknown008();
        }
    }
    return *self;
}
}   // namespace f4m_1400acc90

// @f4 0x1400accd0
// NiPointer<BSMultiBound>::operator=   nismartpointer.h:155
namespace f4m_1400accd0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign_5(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1400accd0

// @f4 0x1400acd10
// NiPointer<BSMultiBoundRoom>::operator=   nismartpointer.h:155
namespace f4m_1400acd10 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign_6(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1400acd10

// @f4 0x1400acd50
// NiPointer<BSOcclusionShape>::operator=   nismartpointer.h:155
namespace f4m_1400acd50 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign_7(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1400acd50

// @f4 0x1400acd90
// NiPointer<BSPortal>::operator=   nismartpointer.h:155
namespace f4m_1400acd90 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign_8(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1400acd90

// @f4 0x1400acdd0
// NiPointer<NiLight>::operator=   nismartpointer.h:143
namespace f4m_1400acdd0 {
struct Ref {
    virtual void f0();
    virtual void f1();
    long ref;
};
struct S { Ref* ptr; };

S* NiPointer_op_assign_9(S* self, Ref** pp)
{
    Ref* p = *pp;
    Ref* old = self->ptr;
    if (old == p)
        return self;
    if (p)
        _InterlockedIncrement(&p->ref);
    self->ptr = p;
    if (old) {
        if (_InterlockedDecrement(&old->ref) == 0)
            old->f1();
    }
    return self;
}
}   // namespace f4m_1400acdd0

// @f4 0x1400ace10
// NiPointer<NiNode>::operator=   nismartpointer.h:155
namespace f4m_1400ace10 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign_10(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1400ace10

// @f4 0x1400acf90
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,unsigned int,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int   bstscattertable.h:122
namespace f4m_1400acf90 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpPreviousValueFunctor_op_assign()
{
}
}   // namespace f4m_1400acf90

// @f4 0x1400ad110
// BSTArrayConstIterator<BGSLocationRefType *>::operator!=   bstarray.inl:1595
namespace f4m_1400ad110 {
bool BSTArrayConstIterator_op_differs(const void *const *left, const void *const *right) {
  return *left != *right;
}
}   // namespace f4m_1400ad110

// @f4 0x1400ad120
// BSTArrayConstIterator<NiAVObject *>::operator!=   bstarray.inl:1595
namespace f4m_1400ad120 {
class NiObject {
public:
    bool BSTArrayConstIterator_op_differs_2(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTArrayConstIterator_op_differs_2(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1400ad120

// @f4 0x1400ad130
// BSTArrayConstIterator<BSTTuple<BSFixedString,BSFixedString> >::operator!=   bstarray.inl:1595
namespace f4m_1400ad130 {
class NiObject {
public:
    bool BSTArrayConstIterator_op_differs_3(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTArrayConstIterator_op_differs_3(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1400ad130

// @f4 0x1400ad150
// BSTArrayConstIterator<FACTION_RANK>::operator!=   bstarray.inl:1595
namespace f4m_1400ad150 {
class NiObject {
public:
    bool BSTArrayConstIterator_op_differs_5(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTArrayConstIterator_op_differs_5(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1400ad150

// @f4 0x1400ad190
// BSTArrayConstIterator<SubgraphHandle>::operator!=   bstarray.inl:1595
namespace f4m_1400ad190 {
class NiObject {
public:
    bool BSTArrayConstIterator_op_differs_9(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTArrayConstIterator_op_differs_9(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1400ad190

// @f4 0x1400ad1a0
// BSTArrayConstIterator<BSTSmartPointer<RefrInteraction,BSTSmartPointerIntrusiveRefCount> >::operator!=   bstarray.inl:1595
namespace f4m_1400ad1a0 {
class NiObject {
public:
    bool BSTArrayConstIterator_op_differs_10(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTArrayConstIterator_op_differs_10(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1400ad1a0

// @f4 0x1400ad1c0
// BSUntypedPointerHandle<21,5>::operator!=   bspointerhandle.h:148
namespace f4m_1400ad1c0 {
// BSUntypedPointerHandle_op_differs: reports whether the two referenced values differ.
bool BSUntypedPointerHandle_op_differs(int *a, int *b) {
  return *a != *b;
}
}   // namespace f4m_1400ad1c0

// @f4 0x1400ad1d0
// BSUntypedPointerHandle<21,5>::operator!=   bspointerhandle.h:140
namespace f4m_1400ad1d0 {
unsigned int BSUntypedPointerHandle_op_differs_2(const unsigned int* value)
{
    return *value != 0;
}
}   // namespace f4m_1400ad1d0

// @f4 0x1400ad1f0
// BSTObjectArena<NiAVObject *,BSTObjectArenaScrapAlloc,32>::Iterator::operator!=   bstobjectarena.h:488
namespace f4m_1400ad1f0 {
class NiObject {
public:
    bool BSTObjectArena_Iterator_op_differs(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTObjectArena_Iterator_op_differs(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1400ad1f0

// @f4 0x1400ad230
// BSTArray<float,BSTArrayHeapAllocator>::operator[]   bstarray.inl:462
namespace f4m_1400ad230 {
struct Object_1400ad230
{
    uint32_t* BSTArray_op_at(uint32_t index) const;

    uint32_t* items; // 0x00
};

// The address of the item at the index.
uint32_t* Object_1400ad230::BSTArray_op_at(uint32_t index) const
{
    return &items[index];
}
}   // namespace f4m_1400ad230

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

// @f4 0x1400add50
// BSTScatterTableEntry<BSFixedString,NiPoint3,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1400add50 {
// The game's heap and the state of its one-time construction.
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// An object that clears its handle before its base part is destroyed.
struct HandleOwner {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;

    HandleOwner* BSTScatterTableEntry_scalar_deleting_destructor_5(uint32_t flags);
};

void BSFixedString_dtor(HandleOwner* object);

// Destroys the object and, when bit 0 of the flags is set, returns its memory to the heap.
HandleOwner* HandleOwner::BSTScatterTableEntry_scalar_deleting_destructor_5(uint32_t flags)
{
    unk18 = 0;
    BSFixedString_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400add50

// @f4 0x1400ade20
// BSTTuple<BSFixedString,BSFixedString>::`scalar deleting destructor'
namespace f4m_1400ade20 {
struct MemoryManager;
struct FixedString {
    const char* text;
};
struct StringPair {
    FixedString first;
    FixedString second;
};

extern "C" {
    extern int32_t DAT_1438cce00;
    extern MemoryManager DAT_1438cc980;
    void BSFixedString_dtor(FixedString*);
    void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
    void MemoryManager_Deallocate(MemoryManager*, void*, bool);
}

StringPair* BSTTuple_scalar_deleting_destructor(StringPair* pair, unsigned flags)
{
    BSFixedString_dtor(&pair->second);
    BSFixedString_dtor(&pair->first);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, pair, false);
    }
    return pair;
}
}   // namespace f4m_1400ade20

// @f4 0x1400adfc0
// BipedAnim::`scalar deleting destructor'
namespace f4m_1400adfc0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BipedAnim_dtor(void* object);

void* BipedAnim_scalar_deleting_destructor(void* object, unsigned int flags)
{
    BipedAnim_dtor(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400adfc0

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

// @f4 0x1400b17b0
// BSTArray<float,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1400b17b0 {
// BSTArray<float, BSTArrayHeapAllocator>
struct FloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void FloatArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1400b17b0

// @f4 0x1400b1840
// BSTArray<BGSLocationRefType *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1400b1840 {
struct BGSLocationRefType;  // BGSLocationRefType

// BSTArray<BGSLocationRefType*, BSTArrayHeapAllocator>
struct BGSLocationRefTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSLocationRefTypePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1400b1840

// @f4 0x1400b1870
// BSTArray<DECAL_CREATION_DATA *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1400b1870 {
struct DECAL_CREATION_DATA;  // DECAL_CREATION_DATA

// BSTArray<DECAL_CREATION_DATA*, BSTArrayHeapAllocator>
struct DECAL_CREATION_DATAPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void DECAL_CREATION_DATAPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1400b1870

// @f4 0x1400b18d0
// BSTArray<NiAVObject *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1400b18d0 {
struct NiAVObject;  // NiAVObject

// BSTArray<NiAVObject*, BSTArrayHeapAllocator>
struct NiAVObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NiAVObjectPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1400b18d0

// @f4 0x1400b1930
// BSTArray<TESForm *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1400b1930 {
struct TESForm;  // TESForm

// BSTArray<TESForm*, BSTArrayHeapAllocator>
struct TESFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESFormPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1400b1930

// @f4 0x1400b1960
// BSTArray<BGSKeyword const *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1400b1960 {
struct BGSKeyword;  // BGSKeyword

// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSKeywordPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1400b1960

// @f4 0x1400b1990
// BSTArray<BSTTuple<BGSKeyword const *,bool>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1400b1990 {
struct BSTTupleBGSKeywordBool;  // BSTTuple<BGSKeyword*,bool>

// BSTArray<BSTTuple<BGSKeyword*,bool>, BSTArrayHeapAllocator>
struct BSTTupleBGSKeywordBoolArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleBGSKeywordBoolArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1400b1990

// @f4 0x1400b19c0
// BSTArray<BSTTuple<BSFixedString,BSFixedString>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1400b19c0 {
extern "C" void BSFixedString_dtor(void* element);

// src: reasoned name; destroys each pair and optionally releases the array storage.
void ClearArrayOfPairs(BSTArrayHeapAllocator* allocator, bool releaseStorage)
{
    uint64_t* item = static_cast<uint64_t*>(allocator->data);
    if (item)
    {
        BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(allocator + 1);
        uint32_t count = base->size;
        if (count)
        {
            size_t remaining = count;
            do
            {
                BSFixedString_dtor(item + 1);
                BSFixedString_dtor(item);
                item += 2;
            } while (--remaining);
        }

        if (releaseStorage)
            allocator->Deallocate();

        base->size = 0;
    }
}
}   // namespace f4m_1400b19c0

// @f4 0x1400b1b80
// BSTArray<SubGraphData,BSTSmallArrayHeapAllocator<112> >::Clear   bstarray.inl:1188
namespace f4m_1400b1b80 {
struct SmallArray_1400b1b80;
void BSTArray_DestructItems(SmallArray_1400b1b80* array, uint32_t first, uint32_t count); // destroys a range of items

// src: reasoned (a small array: inline storage when bit 31 of the header is set, size at 0x78)
struct SmallArray_1400b1b80
{
    void BSTArray_Clear_3(bool freeMemory);
    void BSTSmallArrayHeapAllocatorCore_Deallocate(); // frees the heap storage

    uint32_t header;    // 0x00
    uint32_t unk04;
    void*    storage;   // 0x08, or the start of the inline items
    uint8_t  unk10[0x68];
    uint32_t size;      // 0x78
};

// Destroys every item, optionally frees the storage, and empties the array.
void SmallArray_1400b1b80::BSTArray_Clear_3(bool freeMemory)
{
    void* items = (header & 0x80000000) ? &storage : storage;
    if (items)
    {
        BSTArray_DestructItems(this, 0, size);
        if (freeMemory)
            BSTSmallArrayHeapAllocatorCore_Deallocate();
        size = 0;
    }
}
}   // namespace f4m_1400b1b80

// @f4 0x1400b1bd0
// BSTArray<SubgraphHandle,BSTSmallArrayHeapAllocator<8> >::Clear   bstarray.inl:1188
namespace f4m_1400b1bd0 {
// BSTArray_Clear_4: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1400b1bd0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
};

struct SmallArray_1400b1bd0 {
    void BSTArray_Clear_4(bool a_freeMemory);

    SmallArrayAllocator_1400b1bd0 allocator;  // 00
    BSTArrayBase              base;       // 10
};

void SmallArray_1400b1bd0::BSTArray_Clear_4(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace f4m_1400b1bd0

// @f4 0x1400b1d80
// BSTArray<BSFixedString,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1400b1d80 {
// BSFixedString (8 bytes)
struct BSFixedString {
    // BSFixedString::~BSFixedString  // src: modding community (Buffout 4 PDB)
    void BSFixedString_dtor();

    uint8_t bytes[8];
};

// BSTArray<BSFixedString, BSTArrayHeapAllocator>
struct BSFixedStringArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array: destroys every item; frees the block too when freeMemory is set.
void BSFixedStringArray::Clear(bool freeMemory)
{
    if (data) {
        BSFixedString* items = static_cast<BSFixedString*>(data);
        uint32_t count = size;
        for (uint32_t i = 0; i < count; i++) {
            items[i].BSFixedString_dtor();
        }
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1400b1d80

// @f4 0x1400b1e70
// BSTArray<bool,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1400b1e70 {
// BSTArray<bool, BSTArrayHeapAllocator>
struct BoolArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BoolArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1400b1e70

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

// @f4 0x1400b2680
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,unsigned int,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int   bstscattertable.h:209
namespace f4m_1400b2680 {
struct Holder680 {
    int code;       // 0x0
    uint64_t value; // 0x8
};

void BSTScatterTableKernel_ConstructEntry(Holder680* self, uint64_t value, int* src)
{
    if (self) {
        int code = *src;
        self->value = value;
        self->code = code;
    }
}
}   // namespace f4m_1400b2680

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

// @f4 0x1400b27d0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,NiPoint3,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1400b27d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


void BSTScatterTableHeapAllocator_Deallocate_5(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1400b27d0

// @f4 0x1400b28c0
// BSTArray<float,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1400b28c0 {
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_1400b28c0

// @f4 0x1400b28f0
// BSTArray<BGSLocationRefType *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1400b28f0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_5()
{
}
}   // namespace f4m_1400b28f0

// @f4 0x1400b2900
// BSTArray<DECAL_CREATION_DATA *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1400b2900 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_6()
{
}
}   // namespace f4m_1400b2900

// @f4 0x1400b2920
// BSTArray<NiAVObject *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1400b2920 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_8()
{
}
}   // namespace f4m_1400b2920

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

// @f4 0x1400b2960
// BSTArray<BSTTuple<BGSKeyword const *,bool>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1400b2960 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_12()
{
}
}   // namespace f4m_1400b2960

// @f4 0x1400b2c20
// BSTArray<BSFixedString,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1400b2c20 {
// BSFixedString (8 bytes)
struct BSFixedString {
    // BSFixedString::~BSFixedString  // src: modding community (Buffout 4 PDB)
    void BSFixedString_dtor();

    uint8_t bytes[8];
};

// BSTArray<BSFixedString, BSTArrayHeapAllocator>
struct BSFixedStringArray : BSTArrayHeapAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSFixedStringArray::DestructItems(uint32_t start, uint32_t count)
{
    BSFixedString* item = &static_cast<BSFixedString*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->BSFixedString_dtor();
        ++item;
    }
}
}   // namespace f4m_1400b2c20

// @f4 0x1400b2cb0
// BSTArray<bool,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1400b2cb0 {
void BSTArray_DestructItems_16()
{
}
}   // namespace f4m_1400b2cb0

// @f4 0x1400b30b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,unsigned int,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int   bstscattertable.h:236
namespace f4m_1400b30b0 {
struct Slot { uint64_t value; uint64_t key; };
struct Table { uint32_t unk00; uint32_t mask; int32_t count; uint32_t index; };
Slot* BSTScatterTableKernel_GetNewEntry(Table* self, Slot* table) {
  int n = self->count;
  Slot* result = nullptr;
  if (n) {
    uint32_t mask = self->mask - 1;
    do {
      self->index = (self->index - 1) & mask;
      Slot* s = &table[self->index];
      if (s->key == 0) result = s;
    } while (!result);
    self->count = n - 1;
  }
  return result;
}
}   // namespace f4m_1400b30b0

// @f4 0x1400b3220
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,unsigned int,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int   bstscattertable.h:217
namespace f4m_1400b3220 {
struct Table3220 {
    uint32_t   unk00; // 0x0
    uint32_t   capacity; // 0x4
};


uint8_t* BSTScatterTableKernel_HashToEntry(Table3220* self, uint8_t* table, unsigned int index)
{
    size_t mask = self->capacity - 1;
    return table + ((mask & (size_t)index) * 16);
}
}   // namespace f4m_1400b3220

// @f4 0x1400b3240
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,unsigned int,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int   bstscattertable.h:213
namespace f4m_1400b3240 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1400b3240

// @f4 0x1400b3260
// ActorCause::IncRefCount   actorcause.h:65
namespace f4m_1400b3260 {
// The compiler lowers a call to this function to a locked 32-bit increment;
// the new value is unused here.
extern "C" long _InterlockedIncrement(volatile long* Addend);

// The object type here is not identified; the stand-in models only the
// counter word at offset 0x14.
struct StandIn1400b3260 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    volatile long counter14;
};

static_assert(offsetof(StandIn1400b3260, counter14) == 0x14, "");

// Atomically increases the object's counter.
void ActorCause_IncRefCount(StandIn1400b3260* object) {
    _InterlockedIncrement(&object->counter14);
}
}   // namespace f4m_1400b3260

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

// @f4 0x1400b37d0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiPoint3,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSF   bstscattertable.h:148
namespace f4m_1400b37d0 {
void BSTScatterTableKernel_NoOpFunctor_4()
{
}
}   // namespace f4m_1400b37d0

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

// @f4 0x1400b38f0
// BSTSmallArrayHeapAllocator<112>::QBuffer   bstsmallarray.inl:68
namespace f4m_1400b38f0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1400b38f0 {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* BSTSmallArrayHeapAllocator_QBuffer_3();
};

void* Cls1400b38f0::BSTSmallArrayHeapAllocator_QBuffer_3()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}
}   // namespace f4m_1400b38f0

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

// @f4 0x1400b3e50
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned int,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,u   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1400b3e50 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 8> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_2(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1400b3e50
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1400b3fa0
// BSTSmartPointerIntrusiveRefCount<BSInputEnableLayer>::Release   bstsmartpointer.h:428
namespace f4m_1400b3fa0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
uint32_t BSInputEnableLayer_DecRef(void*);

void BSTSmartPointerIntrusiveRefCount_Release(void* object)
{
    if (object != 0) {
        if (BSInputEnableLayer_DecRef(object) == 0) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, object, 0);
        }
    }
}
}   // namespace f4m_1400b3fa0

// @f4 0x1400b3ff0
// BSTSmartPointerIntrusiveRefCount<BipedAnim>::Release   bstsmartpointer.h:428
namespace f4m_1400b3ff0 {
class MemoryManager;

struct ReferencedResourceStorage1400b3ff0 {
    volatile long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void BipedAnim_dtor(ReferencedResourceStorage1400b3ff0* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage_1400b3ff0(ReferencedResourceStorage1400b3ff0* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        BipedAnim_dtor(resource);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, resource, false);
    }
}
}   // namespace f4m_1400b3ff0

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

// @f4 0x1400b5a30
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,unsigned int,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int   bstscattertable.h:370
namespace f4m_1400b5a30 {
struct SetEntry
{
    uint32_t key;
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

extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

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
}   // namespace f4m_1400b5a30

// @f4 0x1400b6820
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,unsigned int,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int   bstscattertable.h:221
namespace f4m_1400b6820 {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void BSTScatterTableKernel_SetTableCounters(ThreeInts* ptr, int value)
{
    ptr->second = value;
    ptr->third = value;
    ptr->fourth = value;
}
}   // namespace f4m_1400b6820

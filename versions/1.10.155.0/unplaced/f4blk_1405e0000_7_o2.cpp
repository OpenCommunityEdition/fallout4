#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <stdint.h>


// 1.10.163: 0x1405e7b40
namespace f4m_1405e7b40 {
// addr: 0x1405e77c0
// src: public symbol PC_PDB_2019 0x1405e77c0
// BSTArray<TESTopic*>::ForEach with the lambda that reloads every info of a topic

struct BGSSaveLoadGame;

struct TESTopicInfo_1405e77c0
{
    void* vtbl;                 // 0x00
    void* pSourceFiles;         // 0x08
    uint32_t iFormFlags;        // 0x10
};

// BGSSaveLoadGame::LoadForm
bool FUN_140cdc660(BGSSaveLoadGame* apSaveLoad, TESTopicInfo_1405e77c0* apForm);

extern BGSSaveLoadGame* DAT_145a73360;

struct TESTopic_1405e77c0
{
    char pad00[0x50];
    TESTopicInfo_1405e77c0** ppTopicInfos;     // 0x50
    char pad58[0x8];
    uint32_t uiInfoCount;       // 0x60
};

enum ForEachResult_1405e77c0
{
    kStop_1405e77c0 = 0,
    kContinue_1405e77c0 = 1
};

// captures of the lambda: the result of the enclosing iteration
struct ReloadInfosLambda_1405e77c0
{
    ForEachResult_1405e77c0* pResult;

    // reloads one info and clears its changed flag; always asks to continue
    static ForEachResult_1405e77c0 Reload(TESTopicInfo_1405e77c0* pInfo)
    {
        FUN_140cdc660(DAT_145a73360, pInfo);
        pInfo->iFormFlags &= 0xffdfffff;
        return kContinue_1405e77c0;
    }
    ForEachResult_1405e77c0 operator()(TESTopic_1405e77c0* apTopic) const
    {
        ForEachResult_1405e77c0 e = kContinue_1405e77c0;
        for (uint32_t i = 0; e == kContinue_1405e77c0 && i < apTopic->uiInfoCount; ++i)
        {
            TESTopicInfo_1405e77c0* pInfo = apTopic->ppTopicInfos[i];
            e = Reload(pInfo);
        }
        *pResult = kContinue_1405e77c0;
        return *pResult;
    }
};

struct TopicArray_1405e77c0 : BSTArrayHeapAllocator, BSTArrayBase
{
    struct iterator_1405e77c0
    {
        TESTopic_1405e77c0** p;
        TESTopic_1405e77c0*& operator*() const { return *p; }
        iterator_1405e77c0& operator++() { ++p; return *this; }
        bool operator!=(TESTopic_1405e77c0** o) const { return p != o; }
    };
    iterator_1405e77c0 begin() { iterator_1405e77c0 r; r.p = size == 0 ? 0 : static_cast<TESTopic_1405e77c0**>(data); return r; }
    TESTopic_1405e77c0** end() { return size == 0 ? 0 : static_cast<TESTopic_1405e77c0**>(data) + size; }

    ForEachResult_1405e77c0 FUN_1405e7b40(ReloadInfosLambda_1405e77c0& arFunctor);
};

ForEachResult_1405e77c0 TopicArray_1405e77c0::FUN_1405e7b40(ReloadInfosLambda_1405e77c0& arFunctor)
{
    ForEachResult_1405e77c0 eResult = kContinue_1405e77c0;
    iterator_1405e77c0 it = begin();
    TESTopic_1405e77c0** itEnd = end();
    for (; it != itEnd; ++it)
    {
        eResult = arFunctor(*it);
        if (eResult != kContinue_1405e77c0)
            break;
    }
    return eResult;
}
}   // namespace f4m_1405e7b40

// 1.10.163: 0x1405e7c00
namespace f4m_1405e7c00 {
// FUN_1405e7c00: hands each 32-bit value of a small array to FUN_1405e3cd0 with the visitor, in order, and stops at
// the first answer other than 1 (go on), returning it; returns 1 when all are visited. The array keeps up to two
// values in place (the local flag in the top bit of its capacity) and more on the heap. The array uses include/
// BSTArray.h for its size; the allocator follows CommonLibF4's BSTSmallArrayHeapAllocator (BSTArray.h) and is a private
// stand-in until include/ has it; the visitor is in own words.

class IdVisitor;

uint32_t FUN_1405e3cd0(IdVisitor& visitor, const uint32_t& id);

// src: CommonLibF4 BSTArray.h (BSTSmallArrayHeapAllocator)
class BSTSmallArrayHeapAllocator
{
public:
    void* data() { return _local ? _stack : _heap; }

    uint32_t _capacity : 31;
    uint32_t _local : 1;
    union
    {
        void* _heap;
        uint8_t _stack[8];
    };
};

struct SmallIdArray
{
    uint32_t FUN_1405e7c00(IdVisitor& visitor);

    bool empty() const { return base.size == 0; }
    uint32_t* begin() { return empty() ? 0 : static_cast<uint32_t*>(allocator.data()); }
    uint32_t* end() { return empty() ? 0 : static_cast<uint32_t*>(allocator.data()) + base.size; }

    BSTSmallArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t SmallIdArray::FUN_1405e7c00(IdVisitor& visitor)
{
    uint32_t result = 1;
    for (uint32_t id : *this)
    {
        result = FUN_1405e3cd0(visitor, id);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1405e7c00

// 1.10.163: 0x1405e7ca0
namespace f4m_1405e7ca0 {
// The virtual slots the walk uses.  src: reasoned name
struct ItemVtable
{
    char pad0[0x38];
    void* (*m_pGetTarget)(void* aSelf);  // +0x38
};

// One item in the list.  src: reasoned name
struct Item
{
    ItemVtable* m_pVtable;      // +0x00
    char pad8[0x1C - 0x08];
    unsigned int m_uiFlags1C;   // +0x1C
};

// The list of items.  src: reasoned name
struct ItemList
{
    Item** m_pItems;           // +0x00
    char pad8[0x10 - 0x08];
    unsigned int m_uiCount;    // +0x10
};

// Applies the item's target to it.  src: reasoned name
extern "C" void FUN_1405f49d0(Item* aItem, void* aTarget);

// A half-open range of item slots.  src: reasoned name
struct ItemRange
{
    Item** m_pFirst;  // +0x00
    Item** m_pLast;   // +0x08
};

// Builds the range, empty when the count is zero.  src: reasoned name
static __forceinline ItemRange GetRange(Item** aData, unsigned int aCount)
{
    ItemRange range;
    range.m_pFirst = NULL;
    range.m_pLast = NULL;
    if (aCount != 0)
    {
        range.m_pFirst = aData;
        range.m_pLast = aData + aCount;
    }
    return range;
}

// Updates every active item.
// src: reasoned name
int FUN_1405e7ca0(ItemList* self)
{
    Item** end = NULL;
    Item** it = NULL;
    if (self->m_uiCount)
        it = self->m_pItems;
    if (self->m_uiCount)
        end = self->m_pItems + self->m_uiCount;

    for (; it != end; ++it)
    {
        Item* item = *it;
        if (item == NULL)
            continue;
        unsigned char active = (unsigned char)(item->m_uiFlags1C >> 20);
        if ((active & 1) == 0)
            continue;
        void* target = item->m_pVtable->m_pGetTarget(item);
        if (target != NULL)
            FUN_1405f49d0(item, target);
    }
    return 1;
}
}   // namespace f4m_1405e7ca0

// 1.10.163: 0x1405e7d90
namespace f4m_1405e7d90 {
struct Entry {
    void* key;
    void* value;
};

struct Converter;
void* FUN_1400ba4a0(Converter* converter, const Entry* entry, bool flag);

class Visitor {
public:
    virtual void v00();
    virtual uint32_t Visit(void* key, void* converted);
};

struct VisitContext {
    Visitor* visitor;
    Converter* converter;
    const bool* flag;
};

struct EntryArray {
    __forceinline Entry* Data() {
        return (capacityFlags & 0x80000000) ? reinterpret_cast<Entry*>(&storage) : storage.heap;
    }
    __forceinline Entry* begin() {
        return size == 0 ? 0 : Data();
    }
    __forceinline Entry* end() {
        return size == 0 ? 0 : Data() + size;
    }

    uint32_t FUN_1405e7d90(VisitContext& context);

    uint32_t capacityFlags;
    uint32_t pad04;
    union {
        Entry* heap;
        uint8_t local[0x10];
    } storage;
    uint32_t size;
};

// Visits every entry until the visitor stops.
uint32_t EntryArray::FUN_1405e7d90(VisitContext& context) {
    Entry* it = begin();
    Entry* last = end();
    uint32_t result = 1;
    for (; it != last; ++it) {
        result = context.visitor->Visit(it->key, FUN_1400ba4a0(context.converter, it, *context.flag));
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1405e7d90

// 1.10.163: 0x1405e7eb0
namespace f4m_1405e7eb0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BGSBaseAlias
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual BGSBaseAlias* GetLinkedAlias();

    bool LinksToAlias() const { return ((flags >> 20) & 1) != 0; }
    void LinkToAlias(BGSBaseAlias* alias);
    void UpdateLinkedAliases() const;

    void* owner;
    uint32_t aliasID;
    uint32_t pad14;
    uint32_t pad18;
    uint32_t flags;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* ptr) : current(ptr) {}
        T& operator*() const { return *current; }
        iterator& operator++()
        {
            ++current;
            return *this;
        }
        bool operator!=(const iterator& other) const { return current != other.current; }

        T* current;
    };

    iterator begin() { return iterator(size == 0 ? 0 : (T*)data); }
    iterator end() { return iterator(size == 0 ? 0 : (T*)data + size); }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor);
};

// The per-alias step of TESQuest's alias linking: link each alias that wants it, then refresh its linked aliases.
struct LinkQuestAliasesFunctor
{
    BSContainer::ForEachResult operator()(BGSBaseAlias* alias) const
    {
        if (alias)
        {
            if (alias->LinksToAlias())
            {
                BGSBaseAlias* linked = alias->GetLinkedAlias();
                if (linked)
                    alias->LinkToAlias(linked);
            }
            alias->UpdateLinkedAliases();
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x1405e7eb0
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>::ForEach<LinkQuestAliasesFunctor>(const LinkQuestAliasesFunctor& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_1405e7eb0

// 1.10.163: 0x1405e7f40
namespace f4m_1405e7f40 {
class Element
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
};

class ElementArray
{
public:
    uint32_t FUN_1405e7f40();

    Element** elements;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::FUN_1405e7f40()
{
    Element** begin = count == 0 ? 0 : elements;
    Element** end = count == 0 ? 0 : elements + count;
    for (Element** element = begin; element != end; ++element)
    {
        Element* item = *element;
        if (item)
            item->unknown030();
    }
    return 1;
}
}   // namespace f4m_1405e7f40

// 1.10.163: 0x1405e7fa0
namespace f4m_1405e7fa0 {
struct SpecialRefData
{
    uint64_t key;               // 0x00
    uint32_t value;             // 0x08
    uint32_t pad0c;
};

class SpecialRefDataArray
{
public:
    uint32_t Add(const SpecialRefData& data);
};

struct Filter_1405e7fa0
{
    SpecialRefDataArray* array; // 0x00
    uint64_t key;               // 0x08
    char pad10[8];
    uint8_t b0;                 // 0x18
    uint8_t b1;                 // 0x19
    uint8_t b2;                 // 0x1a
    uint8_t b3;                 // 0x1b
};

struct Visitor_1405e7fa0
{
    SpecialRefData* current;    // 0x00
    int* result;                // 0x08
    Filter_1405e7fa0* filter;   // 0x10
};

bool FUN_1405dbcf0(SpecialRefData* data, uint8_t a, uint8_t b, uint8_t c, uint8_t d);

struct ElemArray_1405e7fa0
{
    SpecialRefData* data;       // 0x00
    uint32_t pad08[2];
    uint32_t size;              // 0x10

    SpecialRefData* begin() { return size == 0 ? 0 : data; }
    SpecialRefData* end() { return size == 0 ? 0 : data + size; }
};

int FUN_1405e7fa0(ElemArray_1405e7fa0* list, Visitor_1405e7fa0* v)
{
    SpecialRefData* it = list->begin();
    SpecialRefData* last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        v->current->key = it->key;
        v->current->value = it->value;
        Filter_1405e7fa0* f = v->filter;
        SpecialRefData* cur = v->current;
        if (cur->key == f->key && FUN_1405dbcf0(cur, f->b0, f->b1, f->b2, f->b3))
            f->array->Add(*cur);
        *v->result = 1;
        result = *v->result;
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1405e7fa0

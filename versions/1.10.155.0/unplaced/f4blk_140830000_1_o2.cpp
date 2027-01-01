#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include "BSScrapArray.h"


// 1.10.163: 0x140831060
namespace f4m_140831060 {
// What a visitor tells the iteration.  src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;
class BGSKeyword;

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140831060Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSScrapArray<const BGSKeyword*>.
class Unknown140831060ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(const BGSKeyword* const& item)
    {
        Unknown140831060Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(const BGSKeyword*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            const BGSKeyword** slot = static_cast<const BGSKeyword**>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }
};

// A pair of a key and a keyword.  src: PC_PDB_2019 (BSTTuple<unsigned int,BGSKeyword const *>)
struct Unknown140831060Tuple {
    uint32_t first;
    const BGSKeyword* second;
};

// The lambda visited on every pair: copies its keyword into a scrap array.
struct Unknown140831060Lambda {
    Unknown140831060ScrapArray* pArray;

    BSContainer::ForEachResult operator()(const Unknown140831060Tuple& item) const
    {
        pArray->Add(item.second);
        return BSContainer::kContinue;
    }
};

// A position in the array.
class Unknown140831060Iterator {
public:
    explicit Unknown140831060Iterator(Unknown140831060Tuple* item) : item(item) {}
    Unknown140831060Tuple*& Get() { return item; }
    Unknown140831060Tuple& operator*() const { return *item; }
    Unknown140831060Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140831060Iterator& other) const { return item != other.item; }

    Unknown140831060Tuple* item;
};

// A BSScrapArray<BSTTuple<unsigned int, const BGSKeyword*> >.
class Unknown140831060Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    Unknown140831060Iterator begin()
    {
        Unknown140831060Tuple* first = nullptr;
        if (size) {
            first = static_cast<Unknown140831060Tuple*>(data);
        }
        return Unknown140831060Iterator(first);
    }
    Unknown140831060Iterator end()
    {
        Unknown140831060Tuple* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown140831060Tuple*>(data) + size;
        }
        return Unknown140831060Iterator(last);
    }

    // Visits every pair with the lambda.  src: PC_PDB_2019 0x140831060
    BSContainer::ForEachResult FUN_140831060(const Unknown140831060Lambda& functor);
};

BSContainer::ForEachResult Unknown140831060Array::FUN_140831060(const Unknown140831060Lambda& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (Unknown140831060Tuple& item : *this) {
        if (functor(item) == BSContainer::kStop) {
            result = BSContainer::kStop;
            break;
        }
    }
    return result;
}
}   // namespace f4m_140831060

// 1.10.163: 0x140831120
namespace f4m_140831120 {
class Item;

class ItemVisitor
{
public:
    uint32_t FUN_140830340(Item* item);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t FUN_140831120(ItemVisitor* visitor);

    uint8_t unknown000[0x8];
    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::FUN_140831120(ItemVisitor* visitor)
{
    uint32_t result = 1;
    for (Item* item : *this)
    {
        result = visitor->FUN_140830340(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140831120

// 1.10.163: 0x140831190
namespace f4m_140831190 {
class BGSKeyword;
struct KeywordNode;

struct KeywordNodeArray
{
    KeywordNode** data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;

    uint32_t Find(const BGSKeyword* keyword) const;
};

struct KeywordNode
{
    KeywordNodeArray children;
    const BGSKeyword* keyword;
};

inline uint32_t KeywordNodeArray::Find(const BGSKeyword* keyword) const
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
    {
        if (data[i]->keyword == keyword)
            index = i;
    }
    return index;
}

uint32_t FUN_140831af0(KeywordNode* node, const BGSKeyword* keyword);

enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

struct DescendKeywordTree
{
    KeywordNode** ppNode;

    ForEachResult operator()(const BGSKeyword* keyword) const
    {
        KeywordNode* node = *ppNode;
        uint32_t index = node->children.Find(keyword);
        if (index == 0xFFFFFFFF)
            index = FUN_140831af0(node, keyword);
        *ppNode = (*ppNode)->children.data[index];
        return kContinue;
    }
};

struct BSScrapArrayAllocator
{
    void* allocator;
    const BGSKeyword** data;
    uint32_t capacity;
};

struct KeywordArray : BSScrapArrayAllocator
{
    uint32_t size;

    const BGSKeyword** begin() const { return size == 0 ? 0 : data; }
    const BGSKeyword** end() const { return size == 0 ? 0 : data + size; }

    ForEachResult FUN_140831190(const DescendKeywordTree& functor) const;
};

ForEachResult KeywordArray::FUN_140831190(const DescendKeywordTree& functor) const
{
    const BGSKeyword** it = begin();
    const BGSKeyword** last = end();
    for (; it != last; ++it)
    {
        if (functor(*it) == kStop)
            return kStop;
    }
    return kContinue;
}
}   // namespace f4m_140831190

// 1.10.163: 0x140831320
namespace f4m_140831320 {
class Item;

class ItemVisitor
{
public:
    uint32_t FUN_140830680(Item* item);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t FUN_140831320(ItemVisitor* visitor);

    uint8_t unknown000[0x8];
    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::FUN_140831320(ItemVisitor* visitor)
{
    uint32_t result = 1;
    for (Item* item : *this)
    {
        result = visitor->FUN_140830680(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140831320

// 1.10.163: 0x140831410
namespace f4m_140831410 {
// Hands every form in bucket `bucket` (arrays of form pointers at +0x68, 0x18 bytes apiece) that doesn't have flag
// bit 5 (+0x10) to the manager in DAT_145a58a20 (FUN_140831ef0). Real names unknown.

struct Form140831410
{
    bool IsBit5Set() const { return (flags >> 5) & 1; }

    char unk00[0x10];
    uint32_t flags;   // 10
};

struct Manager140831410;
extern Manager140831410 DAT_145a58a20;
void FUN_140831ef0(Manager140831410* manager, Form140831410* form);

struct Bucket140831410 : BSTArrayHeapAllocator, BSTArrayBase
{
    Form140831410** begin() { Form140831410** p = 0; if (size) p = (Form140831410**)data; return p; }
    Form140831410** end() { Form140831410** p = 0; if (size) p = (Form140831410**)data + size; return p; }
};

struct Buckets140831410
{
    void Flush(int bucket);

    char unk00[0x68];
    Bucket140831410 buckets[1];   // 68
};

void Buckets140831410::Flush(int bucket)
{
    Bucket140831410& forms = buckets[bucket];
    for (Form140831410** it = forms.begin(), **last = forms.end(); it != last; ++it) {
        Form140831410* form = *it;
        if (form && !form->IsBit5Set())
            FUN_140831ef0(&DAT_145a58a20, form);
    }
}
}   // namespace f4m_140831410

#include "f4_common.h"
#include <algorithm>
#include <utility>
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <new>

// @f4 0x1426defb0
// ??$_Insertion_sort@PEAVElementNode@bnet@@UlessThanKey@@@std@@YAXPEAVElementNode@bnet@@0UlessThanKey@@@Z
namespace f4m_1426defc0 {
struct Reference { void *value; };
void std_Insertion_sort1(void *a, void *b, void *c, bool flag);

void std_Insertion_sort(void *a, Reference unused, void *c)
{
    std_Insertion_sort1(a, unused.value, c, false);
}
}   // namespace f4m_1426defc0

// @f4 0x1426defd0
// ??$_Make_heap@PEAVElementNode@bnet@@_JV12@UlessThanKey@@@std@@YAXPEAVElementNode@bnet@@0UlessThanKey@@PEA_J0@Z
namespace f4m_1426defe0 {
struct NodeAllocator
{
    virtual void Slot0();
    virtual void Free(void* apBlock);
};

struct EmptyPredicate
{
};

struct ElementNodeSlot;

void bnet_ElementNode_dtor(ElementNodeSlot* apNode);

struct NodeChildrenSlot
{
    unsigned __int64 m_uiCount;
    ElementNodeSlot* m_pElements;

    NodeChildrenSlot& operator=(NodeChildrenSlot&& arOther)
    {
        m_uiCount = arOther.m_uiCount;
        m_pElements = arOther.m_pElements;
        arOther.m_uiCount = 0;
        arOther.m_pElements = 0;
        return *this;
    }
};

struct ElementNodeSlot
{
    unsigned int m_uiType;
    const char* m_pKey;
    unsigned __int64 m_uiKeyLength;
    unsigned __int64 m_uiValue0;
    unsigned __int64 m_uiValue1;
    NodeAllocator* m_pAllocator;
    NodeChildrenSlot m_kChildren;
    unsigned __int64 m_uiFlags;

    ElementNodeSlot(ElementNodeSlot&& arOther)
    {
        NodeChildrenSlot& rChildren = arOther.m_kChildren;
        m_uiType = arOther.m_uiType;
        m_pKey = arOther.m_pKey;
        m_uiKeyLength = arOther.m_uiKeyLength;
        m_uiValue0 = arOther.m_uiValue0;
        m_uiValue1 = arOther.m_uiValue1;
        m_pAllocator = arOther.m_pAllocator;
        m_kChildren = static_cast<NodeChildrenSlot&&>(rChildren);
        m_uiFlags = arOther.m_uiFlags;
    }

    ~ElementNodeSlot()
    {
        ElementNodeSlot* pBlock = m_kChildren.m_pElements;
        if (pBlock) {
            unsigned __int64 uiLeft = m_kChildren.m_uiCount;
            if (uiLeft != 0) {
                ElementNodeSlot* pChild = pBlock;
                do {
                    if (pChild)
                        bnet_ElementNode_dtor(pChild);
                    ++pChild;
                    --uiLeft;
                } while (uiLeft != 0);
            }
            m_pAllocator->Free(pBlock);
        }
    }
};

void std_Adjust_heap(ElementNodeSlot* apFirst, __int64 aiHole, __int64 aiBottom, ElementNodeSlot&& arValue, EmptyPredicate akPred);

void std_Make_heap(ElementNodeSlot* apFirst, ElementNodeSlot* apLast, EmptyPredicate akPred, __int64* apDiff, ElementNodeSlot* apValue)
{
    __int64 iBottom = apLast - apFirst;
    for (__int64 iHole = iBottom / 2; 0 < iHole;) {
        --iHole;
        ElementNodeSlot kValue(std::move(*(apFirst + iHole)));
        std_Adjust_heap(apFirst, iHole, iBottom, std::move(kValue), akPred);
    }
}
}   // namespace f4m_1426defe0

// @f4 0x1426df140
// ??$_Med3@PEAVElementNode@bnet@@UlessThanKey@@@std@@YAXPEAVElementNode@bnet@@00UlessThanKey@@@Z
namespace f4m_1426df150 {
uint64_t bnet_BasicSubString_Compare(uint64_t, uint64_t);
void std_swap(uint64_t, uint64_t);

void std_Med3(int64_t argument1,int64_t argument2,int64_t argument3)

{
  int value1;
  
  value1 = (int)(bnet_BasicSubString_Compare((uint64_t)(argument2 + 8),(uint64_t)(argument1 + 8)));
  if (value1 < 0) {
    std_swap((uint64_t)(argument2),(uint64_t)(argument1));
  }
  value1 = (int)(bnet_BasicSubString_Compare((uint64_t)(argument3 + 8),(uint64_t)(argument2 + 8)));
  if (value1 < 0) {
    std_swap((uint64_t)(argument3),(uint64_t)(argument2));
    value1 = (int)(bnet_BasicSubString_Compare((uint64_t)(argument2 + 8),(uint64_t)(argument1 + 8)));
    if (value1 < 0) {
      std_swap((uint64_t)(argument2),(uint64_t)(argument1));
    }
  }
  return;
}
}   // namespace f4m_1426df150

// @f4 0x1426df3a0
// ??$_Pop_heap@PEAVElementNode@bnet@@UlessThanKey@@@std@@YAXPEAVElementNode@bnet@@0UlessThanKey@@@Z
namespace f4m_1426df3b0 {
struct Reference { void *value; };
void std_Pop_heap_0(void *a, void *b, void *c, bool flag);

void std_Pop_heap(void *a, Reference unused, void *c)
{
    std_Pop_heap_0(a, unused.value, c, false);
}
}   // namespace f4m_1426df3b0

// @f4 0x1426df3c0
// ??$_Pop_heap@PEAVElementNode@bnet@@_JV12@UlessThanKey@@@std@@YAXPEAVElementNode@bnet@@00$$QEAV12@UlessThanKey@@PEA_J@Z
namespace f4m_1426df3d0 {
struct Tag {};
struct Entry {
    uint32_t id;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
};
void* std_Adjust_heap(Entry* first, void* zero, ptrdiff_t count, void* extra, Tag flag);

void* std_Pop_heap_2(Entry* src, Entry* last, Entry* dest, void* extra, Tag flag)
{
    dest->id = src->id;
    dest->f08 = src->f08;
    dest->f10 = src->f10;
    dest->f18 = src->f18;
    dest->f20 = src->f20;
    dest->f28 = src->f28;
    dest->f30 = src->f30;
    dest->f38 = src->f38;
    src->f30 = 0;
    src->f38 = 0;
    dest->f40 = src->f40;
    return std_Adjust_heap(src, 0, last - src, extra, flag);
}
}   // namespace f4m_1426df3d0

// @f4 0x1426df450
// ??$_Pop_heap_0@PEAVElementNode@bnet@@V12@UlessThanKey@@@std@@YAXPEAVElementNode@bnet@@0UlessThanKey@@0@Z
namespace f4m_1426df460 {
// src: reasoned from the array-element move and cleanup calls in the target.
extern "C" void std_Adjust_heap(void*, long long, long long, void*, bool) throw(...);
extern "C" void impl_Array_dtor(void*);

struct Inner {
    unsigned long long m_first;
    unsigned long long m_count;
    unsigned long long m_data;
    unsigned long long m_end;
    ~Inner();
};

struct Outer {
    unsigned int m_kind;
    unsigned int m_pad;
    unsigned long long m_08;
    unsigned long long m_10;
    unsigned long long m_18;
    unsigned long long m_20;
    Inner m_inner;
};

void std_Pop_heap_0(Outer* base, Outer* onePast, bool flags)
{
    __declspec(align(16)) Outer temp;
    temp.m_kind = onePast[-1].m_kind;
    temp.m_08 = onePast[-1].m_08;
    temp.m_10 = onePast[-1].m_10;
    temp.m_18 = onePast[-1].m_18;
    temp.m_20 = onePast[-1].m_20;
    temp.m_inner.m_first = onePast[-1].m_inner.m_first;
    temp.m_inner.m_count = onePast[-1].m_inner.m_count;
    temp.m_inner.m_data = onePast[-1].m_inner.m_data;
    onePast[-1].m_inner.m_count = 0;
    onePast[-1].m_inner.m_data = 0;
    temp.m_inner.m_end = onePast[-1].m_inner.m_end;
    onePast[-1].m_kind = base->m_kind;
    onePast[-1].m_08 = base->m_08;
    onePast[-1].m_10 = base->m_10;
    onePast[-1].m_18 = base->m_18;
    onePast[-1].m_20 = base->m_20;
    onePast[-1].m_inner.m_first = base->m_inner.m_first;
    onePast[-1].m_inner.m_count = base->m_inner.m_count;
    onePast[-1].m_inner.m_data = base->m_inner.m_data;
    base->m_inner.m_count = 0;
    base->m_inner.m_data = 0;
    onePast[-1].m_inner.m_end = base->m_inner.m_end;
    long long index = ((char*)onePast - (char*)base - 0x48) / 0x48;
    std_Adjust_heap(base, 0, index, &temp, flags);
}

Inner::~Inner()
{
    impl_Array_dtor(this);
}
}   // namespace f4m_1426df460

// @f4 0x1426df6f0
// ??$_Sort@PEAVElementNode@bnet@@_JUlessThanKey@@@std@@YAXPEAVElementNode@bnet@@0_JUlessThanKey@@@Z
namespace f4m_1426df700 {
int impl_StringUtil_Compare(const void* a, const void* b, unsigned __int64 n);

namespace bnet {

class NodeChildren
{
public:
    NodeChildren& operator=(NodeChildren&& rhs)
    {
        m_pBegin = rhs.m_pBegin;
        m_pEnd = rhs.m_pEnd;
        rhs.m_pBegin = 0;
        rhs.m_pEnd = 0;
        return *this;
    }

    void* m_pBegin;
    void* m_pEnd;
};

class ElementNode
{
public:
    ElementNode& operator=(ElementNode&& rhs)
    {
        m_uiType = rhs.m_uiType;
        m_pKey = rhs.m_pKey;
        m_uiKeyLength = rhs.m_uiKeyLength;
        m_uiValue0 = rhs.m_uiValue0;
        m_uiValue1 = rhs.m_uiValue1;
        m_uiValue2 = rhs.m_uiValue2;
        m_kChildren = static_cast<NodeChildren&&>(rhs.m_kChildren);
        m_uiFlags = rhs.m_uiFlags;
        return *this;
    }

    unsigned __int64 KeyLength() const { return m_uiKeyLength; }

    unsigned int m_uiType;
    const char* m_pKey;
    unsigned __int64 m_uiKeyLength;
    unsigned __int64 m_uiValue0;
    unsigned __int64 m_uiValue1;
    unsigned __int64 m_uiValue2;
    NodeChildren m_kChildren;
    unsigned __int64 m_uiFlags;
};

}

struct lessThanKey
{
    static int Compare(const bnet::ElementNode& kLeft, const bnet::ElementNode& kRight)
    {
        int iResult = impl_StringUtil_Compare(kLeft.m_pKey, kRight.m_pKey, std::min(kLeft.KeyLength(), kRight.KeyLength()));
        if (iResult == 0)
        {
            if (kLeft.m_uiKeyLength != kRight.m_uiKeyLength)
                return kLeft.m_uiKeyLength > kRight.m_uiKeyLength ? 1 : -1;
        }
        return iResult;
    }

    bool operator()(const bnet::ElementNode& kLeft, const bnet::ElementNode& kRight) const
    {
        return Compare(kLeft, kRight) < 0;
    }
};

typedef bnet::ElementNode ElementNodeT;

std::pair<ElementNodeT*, ElementNodeT*> std_Unguarded_partition(ElementNodeT* pFirst, ElementNodeT* pLast, lessThanKey kPred);
void std_Make_heap(ElementNodeT* pFirst, ElementNodeT* pLast, lessThanKey kPred, __int64* pDiff, ElementNodeT* pVal);
void std_Sort_heap(ElementNodeT* pFirst, ElementNodeT* pLast, lessThanKey kPred);
void std_Insertion_sort1(ElementNodeT* pFirst, ElementNodeT* pLast, lessThanKey kPred, ElementNodeT* pVal);

void std_Sort(ElementNodeT* pFirst, ElementNodeT* pLast, __int64 lIdeal, lessThanKey kPred)
{
    __int64 lCount;
    for (; 32 < (lCount = pLast - pFirst) && 0 < lIdeal;)
    {
        std::pair<ElementNodeT*, ElementNodeT*> kMid = std_Unguarded_partition(pFirst, pLast, kPred);
        lIdeal /= 2;
        lIdeal += lIdeal / 2;
        if (kMid.first - pFirst < pLast - kMid.second)
        {
            std_Sort(pFirst, kMid.first, lIdeal, kPred);
            pFirst = kMid.second;
        }
        else
        {
            std_Sort(kMid.second, pLast, lIdeal, kPred);
            pLast = kMid.first;
        }
    }
    if (32 < lCount)
    {
        if (1 < pLast - pFirst)
            std_Make_heap(pFirst, pLast, kPred, 0, 0);
        std_Sort_heap(pFirst, pLast, kPred);
    }
    else if (1 < lCount)
    {
        std_Insertion_sort1(pFirst, pLast, kPred, 0);
    }
}
}   // namespace f4m_1426df700

// @f4 0x1426df960
// ??$_Unguarded_partition@PEAVElementNode@bnet@@UlessThanKey@@@std@@YA?AU?$pair@PEAVElementNode@bnet@@PEAV12@@0@PEAVElementNode@bnet@@0UlessThanKey@@@Z
namespace f4m_1426df970 {
extern int impl_StringUtil_Compare(const char* lhs, const char* rhs, unsigned __int64 count); // ?Compare@StringUtil@_impl@bnet@@SAHPEBD0_K@Z (src: PDB 1.10.155)

namespace bnet
{
// src: PDB 1.10.155 (the class name and its template argument, from the callees' public names; there is no type record, so the
// members are offset names: a non-owning view of a character range, the data pointer at 0 and the length at 8)
template <class T>
class BasicSubString
{
public:
    const T*         unknown000;
    unsigned __int64 unknown008;

    unsigned __int64 Length() const { return unknown008; }

    int Compare(const BasicSubString& rhs) const
    {
        int result = impl_StringUtil_Compare(unknown000, rhs.unknown000, std::min(Length(), rhs.Length()));
        if (result == 0 && Length() != rhs.Length())
            return Length() > rhs.Length() ? 1 : -1;
        return result;
    }
};

// src: PDB 1.10.155 (the class name, from the instance's public name; no type record: the key substring at 8 is measured from the
// code, the rest of the element is gaps named by their offset)
class ElementNode
{
public:
    uint8_t unknown000[8];
    BasicSubString<char> unknown008;
    uint8_t unknown018[0x30];
};
}

// src: PDB 1.10.155 (the predicate's name, from the instance's public name; its call operator compares the elements' key substrings)
struct lessThanKey
{
    bool operator()(const bnet::ElementNode& lhs, const bnet::ElementNode& rhs) const
    {
        return lhs.unknown008.Compare(rhs.unknown008) < 0;
    }
};

extern void std_Median(bnet::ElementNode* first, bnet::ElementNode* mid, bnet::ElementNode* last, lessThanKey pred); // ??$_Median@PEAVElementNode@bnet@@UlessThanKey@@@std@@YAXPEAVElementNode@bnet@@00UlessThanKey@@@Z (src: PDB 1.10.155)
extern void std_swap(bnet::ElementNode& lhs, bnet::ElementNode& rhs); // ??$swap@VElementNode@bnet@@@std@@YAXAEAVElementNode@bnet@@0@Z (src: PDB 1.10.155)

// Unguarded partition of [first, last) around the median element, by the key predicate.
std::pair<bnet::ElementNode*, bnet::ElementNode*> std_Unguarded_partition(bnet::ElementNode* first, bnet::ElementNode* last, lessThanKey pred)
{
    bnet::ElementNode* mid = first + (last - first) / 2;
    std_Median(first, mid, last - 1, pred);
    bnet::ElementNode* pfirst = mid;
    bnet::ElementNode* plast = pfirst + 1;

    while (first < pfirst && !pred(*(pfirst - 1), *pfirst) && !pred(*pfirst, *(pfirst - 1)))
        --pfirst;
    while (plast < last && !pred(*plast, *pfirst) && !pred(*pfirst, *plast))
        ++plast;

    bnet::ElementNode* gfirst = plast;
    bnet::ElementNode* glast = pfirst;

    for (;;)
    {
        for (; gfirst < last; ++gfirst)
            if (pred(*pfirst, *gfirst))
                ;
            else if (pred(*gfirst, *pfirst))
                break;
            else
                std_swap(*plast++, *gfirst);
        for (; first < glast; --glast)
            if (pred(*(glast - 1), *pfirst))
                ;
            else if (pred(*pfirst, *(glast - 1)))
                break;
            else
                std_swap(*--pfirst, *(glast - 1));
        if (glast == first && gfirst == last)
            return std::pair<bnet::ElementNode*, bnet::ElementNode*>(pfirst, plast);

        if (glast == first)
        {
            if (plast != gfirst)
                std_swap(*pfirst, *plast);
            ++plast;
            std_swap(*pfirst++, *gfirst++);
        }
        else if (gfirst == last)
        {
            if (--glast != --pfirst)
                std_swap(*glast, *pfirst);
            std_swap(*pfirst, *--plast);
        }
        else
            std_swap(*gfirst++, *--glast);
    }
}
}   // namespace f4m_1426df970

// @f4 0x1426dfe10
// ??$make_heap@PEAVElementNode@bnet@@UlessThanKey@@@std@@YAXPEAVElementNode@bnet@@0UlessThanKey@@@Z
namespace f4m_1426dfe20 {
struct Entry_1426dfe20 {
    char data[0x48];
};
void std_Make_heap(Entry_1426dfe20* first, Entry_1426dfe20* last, void* a, void* b, void* c);

// Runs std_Make_heap over the range when it holds more than one entry.
void std_make_heap(Entry_1426dfe20* first, Entry_1426dfe20* last, void* a)
{
    if (last - first > 1) {
        std_Make_heap(first, last, a, 0, 0);
    }
}
}   // namespace f4m_1426dfe20

// @f4 0x1426dfe90
// ??$sort@PEAVElementNode@bnet@@UlessThanKey@@@std@@YAXPEAVElementNode@bnet@@0UlessThanKey@@@Z
namespace f4m_1426dfea0 {
// A 72-byte element.
struct Element_1426dfea0
{
    uint8_t unk00[0x48];
};

// An empty comparison functor passed by value.
struct Less_1426dfea0
{
};

void std_Sort(Element_1426dfea0* first, Element_1426dfea0* last, int64_t count, Less_1426dfea0 pred);

// Sorts the range (std::sort front end).
void std_sort(Element_1426dfea0* first, Element_1426dfea0* last, Less_1426dfea0 pred)
{
    std_Sort(first, last, last - first, pred);
}
}   // namespace f4m_1426dfea0

// @f4 0x1426dfed0
// ??$sort_heap@PEAVElementNode@bnet@@UlessThanKey@@@std@@YAXPEAVElementNode@bnet@@0UlessThanKey@@@Z
namespace f4m_1426dfee0 {
// std_sort_heap: a sort entry point: passes the range and the (empty) comparison object on to std_Sort_heap. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1426dfee0 {
};

void std_Sort_heap(void* a_first, void* a_last, Less_1426dfee0 a_pred);

void std_sort_heap(void* a_first, void* a_last, Less_1426dfee0 a_pred)
{
    std_Sort_heap(a_first, a_last, a_pred);
}
}   // namespace f4m_1426dfee0

// @f4 0x1426dfee0
// ??$swap@VElementNode@bnet@@@std@@YAXAEAVElementNode@bnet@@0@Z
namespace f4m_1426dfef0 {
extern "C" {
void __fastcall impl_Array_dtor(void* array);
}

// 0x20-byte subobject at offset +0x08..+0x27 of Node_1426dfef0.
struct NodeHeaderData_1426dfef0 {
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;

    NodeHeaderData_1426dfef0(NodeHeaderData_1426dfef0&& other)
        : field08(other.field08)
        , field10(other.field10)
        , field18(other.field18)
        , field20(other.field20) {}

    NodeHeaderData_1426dfef0& operator=(NodeHeaderData_1426dfef0&& other) {
        field08 = other.field08;
        field10 = other.field10;
        field18 = other.field18;
        field20 = other.field20;
        return *this;
    }
};

// Allocator-backed recursive child array at offset +0x28..+0x3F.
// Destroyed via impl_Array_dtor, which frees data via allocator->vtable[1]
// after recursively destroying each 0x48-byte child element.
struct ChildArray_1426dfef0 {
    void*    allocator;
    uint64_t count;
    void*    data;

    ChildArray_1426dfef0(ChildArray_1426dfef0&& other)
        : allocator(other.allocator)
        , count(other.count)
        , data(other.data) {
        other.count = 0;
        other.data = 0;
    }

    ChildArray_1426dfef0& operator=(ChildArray_1426dfef0&& other) {
        allocator = other.allocator;
        count = other.count;
        data = other.data;
        other.count = 0;
        other.data = 0;
        return *this;
    }

    ~ChildArray_1426dfef0() {
        impl_Array_dtor(this);
    }
};

// 8-byte aggregate tail at offset +0x40..+0x47.
struct NodeTail_1426dfef0 {
    uint32_t low;
    uint32_t high;
};

// 0x48-byte tree/container node swapped by std_swap.
struct Node_1426dfef0 {
    uint32_t                 tag;
    NodeHeaderData_1426dfef0 header;
    ChildArray_1426dfef0     children;
    NodeTail_1426dfef0       tail;

    Node_1426dfef0(Node_1426dfef0&& other)
        : tag(other.tag)
        , header(static_cast<NodeHeaderData_1426dfef0&&>(other.header))
        , children(static_cast<ChildArray_1426dfef0&&>(other.children))
        , tail(other.tail) {}

    Node_1426dfef0& operator=(Node_1426dfef0&& other) {
        tag = other.tag;
        header = static_cast<NodeHeaderData_1426dfef0&&>(other.header);
        children = static_cast<ChildArray_1426dfef0&&>(other.children);
        tail = other.tail;
        return *this;
    }
};

void __fastcall std_swap(Node_1426dfef0& a, Node_1426dfef0& b) {
    Node_1426dfef0 temp(static_cast<Node_1426dfef0&&>(a));
    a = static_cast<Node_1426dfef0&&>(b);
    b = static_cast<Node_1426dfef0&&>(temp);
}
}   // namespace f4m_1426dfef0

// @f4 0x1426e0120
// ??RlessThanKey@@QEBA_NAEBVElementNode@bnet@@0@Z
namespace f4m_1426e0130 {
int32_t bnet_BasicSubString_Compare(const void* a, const void* b); // compares two names

// src: reasoned (an entry named at 0x08)
struct Entry_1426e0130
{
    uint64_t unk00;
    uint8_t  name[8]; // 0x08
};

// src: reasoned (a sort predicate)
struct NameLess_1426e0130
{
    bool lessThanKey_operator(const Entry_1426e0130* a, const Entry_1426e0130* b) const;
};

// Whether a's name sorts before b's.
bool NameLess_1426e0130::lessThanKey_operator(const Entry_1426e0130* a, const Entry_1426e0130* b) const
{
    return bnet_BasicSubString_Compare(a->name, b->name) < 0;
}
}   // namespace f4m_1426e0130

// @f4 0x1426e0180
// ?jRead@@YAPEADPEAD0PEAUjReadElement@@PEAVElementNode@bnet@@@Z
namespace f4m_1426e0190 {
struct jReadElement;

namespace bnet {
// src: PDB 1.10.155
struct ElementNode {
    char pad_0x0[0x30];
    __int64 count;         // 0x30
    ElementNode* elements; // 0x38
    char pad_0x40[8];
};
}

// src: PDB 1.10.155
struct __declspec(align(8)) lessThanKey {};

extern "C" {
__int64 jReadParam_f(char* a1, char* a2, jReadElement* a3, int* a4, bnet::ElementNode* a5);
void std_Sort(bnet::ElementNode* first, bnet::ElementNode* last, __int64 count, lessThanKey pred);
}

// jRead  // src: PDB 1.10.155
__int64 jRead(char* a1, char* a2, jReadElement* a3, bnet::ElementNode* a4)
{
    __int64 result = jReadParam_f(a1, a2, a3, nullptr, a4);
    if (a4 != nullptr) {
        bnet::ElementNode* first = a4->elements;
        bnet::ElementNode* last = first + a4->count;
        std_Sort(first, last, last - first, lessThanKey());
    }
    return result;
}
}   // namespace f4m_1426e0190

// @f4 0x1426e01f0
// ?jReadArrayStep@@YAPEADPEADPEAUjReadElement@@PEAVElementNode@bnet@@@Z
namespace f4m_1426e0200 {
extern uint8_t DAT_142c4bb83;
uint8_t std_Sort(int64_t, int64_t, int64_t, uint64_t);
int64_t jReadFindTok_f(uint64_t, int *);
int64_t jReadParam_f(int64_t, uint8_t *, uint32_t *, uint64_t, int64_t);

int64_t jReadArrayStep_f(uint64_t a1,uint32_t *a2,int64_t a3)
{
    int64_t v1;
    int64_t v2;
    int64_t v3;
    uint32_t v4;
    int home_20;

    v3 = jReadFindTok_f(a1,&home_20);
    if ((home_20 - 2U & 0xfffffff7) != 0) {
        v4 = 0xd;
        if (home_20 != 0xc) {
            v4 = 9;
        }
        *a2 = 0;
        a2[6] = v4;
        return v3;
    }
    v3 = jReadParam_f(v3 + 1,&DAT_142c4bb83,a2,0,a3);
    if (a3 != 0) {
        v2 = *(int64_t *)(a3 + 0x38);
        v1 = v2 + *(int64_t *)(a3 + 0x30) * 0x48;
        std_Sort(v2,v1,(v1 - v2) / 0x48,0);
    }
    return v3;
}
}   // namespace f4m_1426e0200

// @f4 0x1426e02b0
// ?jReadCountArray@@YAPEADPEADPEAUjReadElement@@PEAVElementNode@bnet@@@Z
namespace f4m_1426e02c0 {
// One parsed JSON value: its kind, the number of array members, the span it
// covers in the text and an error code.
struct jReadElement {
    int dataType;
    int elements;
    int bytelen;
    const char* pValue;
    int error;
};

namespace bnet {
// A counted array of T with its allocator.
template <class T>
struct NodeArray {
    size_t count;
    T* data;
    void* allocator;

    T& operator[](size_t i) { return data[i]; }
    T* begin() { return data; }
    T* end() { return data + count; }
};

// One node of a parsed JSON tree; its children sit in an array.
class ElementNode {
public:
    char name[0x30];
    NodeArray<ElementNode> children;   // 0x30
};
}


extern char DAT_142c4bb83[];
char* jReadParam_f(char* text, char* query, jReadElement* result, int* queryParams, bnet::ElementNode* node);
char* jReadFindTok_f(char* text, int* token);
void std_Sort(bnet::ElementNode* first, bnet::ElementNode* last, ptrdiff_t count, int less);

// src: PDB 1.10.155
char* jReadCountArray(char* pJson, jReadElement* pResult, bnet::ElementNode* node)
{
    jReadElement jElement;
    int jTok;
    size_t index = 0;

    pResult->dataType = 2;
    pResult->elements = 0;
    pResult->pValue = pJson;
    pResult->error = 0;
    if (pJson[1] == ']')
        return pJson + 2;

    while (1) {
        if (node) {
            bnet::ElementNode* child = &node->children[index];
            pJson = jReadParam_f(pJson + 1, DAT_142c4bb83, &jElement, NULL, child);
            if (child) {
                bnet::ElementNode* first = child->children.begin();
                bnet::ElementNode* last = child->children.end();
                std_Sort(first, last, last - first, 0);
            }
        } else {
            pJson = jReadParam_f(pJson + 1, DAT_142c4bb83, &jElement, NULL, NULL);
        }
        if (pResult->error != 0)
            break;
        pJson = jReadFindTok_f(pJson, &jTok);
        pResult->elements++;
        if (jTok == 12) {
            pJson++;
            break;
        }
        if (jTok != 10) {
            pResult->error = 9;
            break;
        }
        index++;
    }
    pResult->bytelen = (int)(pJson - pResult->pValue);
    return pJson;
}
}   // namespace f4m_1426e02c0

// @f4 0x1426e0400
// ?jReadCountObject@@YAPEADPEADPEAUjReadElement@@HPEAVElementNode@bnet@@@Z
namespace f4m_1426e0410 {
enum JsonType {
  Invalid,
  Object,
  Array,
  String,
  Number,
  Boolean,
  Null,
  MemberName,
  Colon,
  EndOfInput,
  Comma,
  CloseObject,
  CloseArray
};
enum JsonError {
  NoError,
  ExpectedName = 3,
  ExpectedColon,
  ExpectedSeparator = 6,
  MemberNotFound = 11
};

struct JsonToken {
  JsonType type;
  int members;
  int length;
  const char *start;
  JsonError error;
};
struct TextView {
  const char *data;
  size_t length;
  void set(const char *p, size_t n) {
    data = p;
    length = n;
  }
};
struct JsonNode {
  JsonType type;
  TextView name, text;
  size_t capacity, count;
  JsonNode *children;
  void *allocator;

  void sortChildren();
};
extern void std_Sort(JsonNode *first, JsonNode *last, ptrdiff_t distance,
                          char predicate);
inline void JsonNode::sortChildren() {
  JsonNode *last = children + count;
  std_Sort(children, last, last - children, 0);
}
extern const char *jReadFindTok_f(const char *, JsonType &);
extern const char *jReadParam_f(const char *, const char *path, JsonToken &,
                                 unsigned pathLength, JsonNode *);
extern const char DAT_142c4bb83[];

static inline const char *skipSpace(const char *cursor) {
  while (*cursor && *cursor <= ' ')
    ++cursor;
  return cursor;
}
inline const char *jReadGetString(const char *cursor, JsonToken &token,
                                 char quote) {
  token.type = Invalid;
  token.members = 1;
  token.length = 0;
  cursor = skipSpace(cursor);
  if (*cursor == quote) {
    token.start = ++cursor;
    token.length = 0;
    unsigned short escaped = 0;
    while (*cursor) {
      if (escaped)
        escaped = 0;
      else if (*cursor == '\\')
        escaped = 1;
      else if (*cursor == quote) {
        token.type = String;
        ++cursor;
        break;
      }
      ++token.length;
      ++cursor;
    }
  }
  return cursor;
}

const char *jReadCountObject_f(const char *cursor, JsonToken &token,
                          int requestedMember, JsonNode *node) {
  token.start = cursor;
  token.type = Object;
  token.members = 0;
  token.error = NoError;
  if (cursor[1] == '}') {
    cursor += 2;
  } else {
    JsonToken value;
    size_t index = 0;
    for (;;) {
      cursor = jReadGetString(cursor + 1, value, '"');
      if (node && node->count > index) {
        node->children[index].name.set(value.start, value.length);
      }
      if (value.type != String) {
        token.error = ExpectedName;
        break;
      }
      if (token.members == requestedMember) {
        token = value;
        token.type = MemberName;
        return cursor;
      }
      JsonType next;
      cursor = jReadFindTok_f(cursor, next);
      if (next != Colon) {
        token.error = ExpectedColon;
        break;
      }
      if (node) {
        JsonNode *member = &node->children[index];
        cursor = jReadParam_f(cursor + 1, DAT_142c4bb83, value, 0, member);
        if (member)
          member->sortChildren();
        if (value.type != Object && value.type != Array) {
          node->children[index].type = value.type;
          node->children[index].text.set(value.start, value.length);
        }
      } else {
        cursor = jReadParam_f(cursor + 1, DAT_142c4bb83, value, 0, 0);
      }
      if (token.error != NoError)
        break;
      cursor = jReadFindTok_f(cursor, next);
      ++token.members;
      if (next == CloseObject) {
        ++cursor;
        break;
      }
      if (next != Comma) {
        token.error = ExpectedSeparator;
        break;
      }
      ++index;
    }
    if (requestedMember >= 0) {
      token.type = Invalid;
      token.error = MemberNotFound;
    } else {
      token.length = static_cast<int>(cursor - token.start);
    }
  }
  if (node) {
    node->text.set(token.start, token.length);
  }
  return cursor;
}
}   // namespace f4m_1426e0410

// @f4 0x1426e0870
// ?jReadParam@@YAPEADPEAD0PEAUjReadElement@@PEAHPEAVElementNode@bnet@@@Z
namespace f4m_1426e0880 {
// The Bethesda.net client uses jRead, which builds a tree of ElementNodes while reading a reply.

// Token types (jRead's JREAD_ values).
enum {
    JREAD_ERROR = 0,        // general error, eof etc.
    JREAD_OBJECT = 1,       // "{"
    JREAD_ARRAY = 2,        // "["
    JREAD_STRING = 3,       // "string"
    JREAD_NUMBER = 4,       // number (may be -ve) int or float
    JREAD_BOOL = 5,         // true or false
    JREAD_NULL = 6,         // null
    JREAD_KEY = 7,          // object "key"
    JREAD_COLON = 8,        // ":"
    JREAD_EOL = 9,          // end of input string (ptr at '\0')
    JREAD_COMMA = 10,       // ","
    JREAD_EOBJECT = 11,     // "}"
    JREAD_EARRAY = 12,      // "]"
    JREAD_QPARAM = 13       // "*" query string parameter
};

// The result of a read.
struct jReadElement {
    int dataType;           // one of JREAD_...
    int elements;           // number of elements (e.g. elements in array or object)
    int bytelen;            // byte length of element (e.g. length of string, array text "[ ... ]" etc.)
    void* pValue;           // pointer to value string in JSON text
    int error;              // error value if dataType == JREAD_ERROR
};

namespace bnet {

    // A view into the reply text.
    struct StringRef {
        StringRef() {}
        StringRef(const char* apData, unsigned __int64 auiSize) : pData(apData), uiSize(auiSize) {}

        const char* pData;
        unsigned __int64 uiSize;
    };

    // Contiguous array of child ElementNodes embedded in ElementNode (0x18 bytes).
    template <class T>
    struct ElementArray {
        unsigned __int64 uiReserved;        // 0x00
        unsigned __int64 uiSize;            // 0x08
        T* pData;                           // 0x10

        T* begin() { return pData; }
        T* end() { return &pData[uiSize]; }
    };

    // A node of the parsed reply (0x48 bytes).
    class ElementNode {
    public:
        int iType;                          // 0x00
        StringRef kName;                    // 0x08
        StringRef kValue;                   // 0x18
        ElementArray<ElementNode> kChildren; // 0x28
        ElementNode* pParent;               // 0x40
    };

}  // namespace bnet

// Orders child nodes by key (a global functor in the library).
struct lessThanKey {
};

extern char DAT_142c4bb83[];   // ""

char* jReadCountObject_f(char* pJson, jReadElement* pResult, int keyIndex, bnet::ElementNode* apNode);                // jReadCountObject
inline char* jReadCountArray(char* pJson, jReadElement* pResult, bnet::ElementNode* apNode);
int jReadTextLen_f(char* pJson);                                                                                  // jReadTextLen
void bnet_ElementNode_AllocateChildren(bnet::ElementNode* apNode, __int64 aiCount);                                                  // ElementNode::AllocateChildren
void std_Sort(bnet::ElementNode* apFirst, bnet::ElementNode* apLast, __int64 aiCount, lessThanKey);   // std::_Sort

char* jReadParam(char* pJson, char* pQuery, jReadElement* pResult, int* queryParams, bnet::ElementNode* apNode);
inline char* jRead(char* pJson, char* pQuery, jReadElement* pResult, bnet::ElementNode* apNode);

static inline char* FUN_1426e0e90(char* sp);   // jReadSkipWhitespace

// jReadFindTok: skips whitespace and returns the type of the next token.
inline char* jReadFindTok_f(char* sp, int* tokType)
{
    char c;
    sp = FUN_1426e0e90(sp);
    c = *sp;
    if (c == '\0') *tokType = JREAD_EOL;
    else if ((c == '"') || (c == '\'')) *tokType = JREAD_STRING;
    else if ((c >= '0') && (c <= '9')) *tokType = JREAD_NUMBER;
    else if (c == '-') *tokType = JREAD_NUMBER;
    else if (c == '{') *tokType = JREAD_OBJECT;
    else if (c == '[') *tokType = JREAD_ARRAY;
    else if (c == '}') *tokType = JREAD_EOBJECT;
    else if (c == ']') *tokType = JREAD_EARRAY;
    else if ((c == 't') || (c == 'f')) *tokType = JREAD_BOOL;
    else if (c == 'n') *tokType = JREAD_NULL;
    else if (c == ':') *tokType = JREAD_COLON;
    else if (c == ',') *tokType = JREAD_COMMA;
    else if (c == '*') *tokType = JREAD_QPARAM;
    else *tokType = JREAD_ERROR;
    return sp;
}

// jReadString: reads a quoted string into pElem.
inline char* jReadGetString(char* pJson, jReadElement* pElem, char quote)
{
    short skipch;
    pElem->dataType = JREAD_ERROR;
    pElem->elements = 1;
    pElem->bytelen = 0;
    pJson = FUN_1426e0e90(pJson);
    if (*pJson == quote) {
        pJson++;
        pElem->pValue = pJson;   // -> start of actual string
        pElem->bytelen = 0;
        skipch = 0;
        while (*pJson != '\0') {
            if (skipch)
                skipch = 0;
            else if (*pJson == '\\')   // "\" escape character
                skipch = 1;
            else if (*pJson == quote) {
                pElem->dataType = JREAD_STRING;
                ++pJson;
                break;
            }
            ++pElem->bytelen;
            ++pJson;
        }
    }
    return pJson;
}

static inline int FUN_1426e0eb0(jReadElement* j1, jReadElement* j2);   // jReadStrcmp

static inline char* FUN_1426e0fe0(char* p, unsigned int* result);   // jRead_atoi

// std::sort over the child nodes (the library's sort, with its _Sort instance).
template <class RanIt, class Pr>
inline void SortNodes(RanIt first, RanIt last, Pr pred)
{
    std_Sort(first, last, last - first, pred);
}

// Follow a query through the JSON text and fill the selected tree node.
// src: PDB 1.10.155
char* jReadParam(char* pJson, char* pQuery, jReadElement* pResult, int* queryParams, bnet::ElementNode* apNode)
{
    int qTok, jTok, bytelen;
    unsigned int index, count;
    jReadElement jElement;

    pJson = jReadFindTok_f(pJson, &jTok);
    pQuery = jReadFindTok_f(pQuery, &qTok);

    pResult->dataType = jTok;
    pResult->bytelen = pResult->elements = pResult->error = 0;
    pResult->pValue = pJson;

    if ((qTok != JREAD_EOL) && (qTok != jTok)) {
        pResult->error = 1;   // JSON does not match Query
        return pJson;
    }

    switch (jTok) {
    case JREAD_ERROR:   // general error, eof etc.
        pResult->error = 2;   // Error reading JSON value
        break;

    case JREAD_OBJECT:   // "{"
        if (qTok == JREAD_EOL) {
            if (apNode) {
                jReadCountObject_f(pJson, pResult, -1, NULL);
                bnet_ElementNode_AllocateChildren(apNode, pResult->elements);
            }
            return jReadCountObject_f(pJson, pResult, -1, apNode);   // return length of object
        }

        pQuery = jReadFindTok_f(++pQuery, &qTok);   // "('key'...", "{NUMBER", "{*" or EOL
        if (qTok != JREAD_STRING) {
            index = 0;
            switch (qTok) {
            case JREAD_NUMBER:
                pQuery = FUN_1426e0fe0(pQuery, &index);   // get value of index
                break;
            case JREAD_QPARAM:
                pQuery++;
                index = (queryParams != NULL) ? *queryParams++ : 0;   // substitute parameter
                break;
            default:
                pResult->error = 12;   // Bad Object Key
                return pJson;
            }
            if (apNode) {
                jReadCountObject_f(pJson, pResult, -1, NULL);
                bnet_ElementNode_AllocateChildren(apNode, pResult->elements);
            }
            return jReadCountObject_f(pJson, pResult, index, apNode);
        }

        jReadElement jElement2;
        pQuery = jReadGetString(pQuery, &jElement2, '\'');   // Extract query key
        while (1) {
            pJson = jReadGetString(++pJson, &jElement, '\"');
            if (jElement.dataType != JREAD_STRING) {
                pResult->error = 3;   // Expected "key"
                break;
            }
            pJson = jReadFindTok_f(pJson, &jTok);
            if (jTok != JREAD_COLON) {
                pResult->error = 4;   // Expected ":"
                break;
            }
            // compare object keyname with query string
            if (FUN_1426e0eb0(&jElement2, &jElement) == 0) {
                // found object key
                return jReadParam(++pJson, pQuery, pResult, queryParams, apNode);
            }
            // no key match... skip this value
            pJson = jRead(++pJson, DAT_142c4bb83, pResult, apNode);
            pJson = jReadFindTok_f(pJson, &jTok);
            if (jTok == JREAD_EOBJECT) {
                pResult->error = 5;   // Object key not found
                break;
            }
            if (jTok != JREAD_COMMA) {
                pResult->error = 6;   // Expected comma
                break;
            }
        }
        break;

    case JREAD_ARRAY:   // "[NUMBER" or "[*"
        if (apNode)
            apNode->iType = JREAD_ARRAY;
        if (qTok == JREAD_EOL) {
            if (apNode) {
                jReadCountArray(pJson, pResult, NULL);
                bnet_ElementNode_AllocateChildren(apNode, pResult->elements);
            }
            return jReadCountArray(pJson, pResult, apNode);   // return length of array
        }

        index = 0;
        pQuery = jReadFindTok_f(++pQuery, &qTok);   // "[NUMBER" or "[*"
        if (qTok == JREAD_NUMBER) {
            pQuery = FUN_1426e0fe0(pQuery, &index);   // get array index
        } else if (qTok == JREAD_QPARAM) {
            pQuery++;
            index = (queryParams != NULL) ? *queryParams++ : 0;   // substitute parameter
        }

        count = 0;
        while (1) {
            if (count == index)
                return jReadParam(++pJson, pQuery, pResult, queryParams, apNode);   // return value at index
            // not this index... skip this value
            pJson = jRead(++pJson, DAT_142c4bb83, &jElement, apNode);
            if (pResult->error)
                break;
            count++;
            pJson = jReadFindTok_f(pJson, &jTok);   // , or ]
            if (jTok == JREAD_EARRAY) {
                pResult->error = 10;   // Array element not found (bad index)
                break;
            }
            if (jTok != JREAD_COMMA) {
                pResult->error = 9;   // Expected comma
                break;
            }
        }
        break;

    case JREAD_STRING:   // "string"
        pJson = jReadGetString(pJson, pResult, '\"');
        if (apNode) {
            apNode->iType = pResult->dataType;
            apNode->kValue = bnet::StringRef((const char*)pResult->pValue, pResult->bytelen);
        }
        break;

    case JREAD_NUMBER:   // number (may be -ve) int or float
    case JREAD_BOOL:     // true or false
    case JREAD_NULL:     // null
        bytelen = jReadTextLen_f(pJson);
        pResult->dataType = jTok;
        pResult->bytelen = bytelen;
        pResult->pValue = pJson;
        pResult->elements = 1;
        pJson += bytelen;
        if (apNode) {
            apNode->iType = jTok;
            apNode->kValue = bnet::StringRef((const char*)pResult->pValue, pResult->bytelen);
        }
        break;

    default:
        pResult->error = 8;   // unexpected character (in pResult->dataType)
    }
    // A terminal value must also be the end of the query.
    pQuery = jReadFindTok_f(pQuery, &qTok);
    if (!pResult->error && (qTok != JREAD_EOL))
        pResult->error = 7;   // terminal value found before end of query
    if (pResult->error) {
        pResult->dataType = JREAD_ERROR;
        pResult->elements = pResult->bytelen = 0;
        pResult->pValue = pJson;   // return pointer into JSON at error point
    }
    return pJson;
}

// jReadSkipWhitespace: skips whitespace characters.
static inline char* FUN_1426e0e90(char* sp)
{
    while ((*sp != '\0') && (*sp <= ' '))
        sp++;
    return sp;
}

// jReadStrcmp: compares two string elements, 0 if they are the same.
static inline int FUN_1426e0eb0(jReadElement* j1, jReadElement* j2)
{
    int i;
    if ((j1->dataType != JREAD_STRING) ||
        (j2->dataType != JREAD_STRING) ||
        (j1->bytelen != j2->bytelen))
        return 1;

    char* p2 = (char*)j2->pValue;
    char* p1 = (char*)j1->pValue;
    for (i = 0; i < j1->bytelen; i++)
        if (p1[i] != p2[i])
            return 1;
    return 0;
}

// jRead_atoi: reads an unsigned number.
static inline char* FUN_1426e0fe0(char* p, unsigned int* result)
{
    unsigned int x = 0;
    while (*p >= '0' && *p <= '9') {
        x = (x * 10) + (*p - '0');
        ++p;
    }
    *result = x;
    return p;
}

// jRead: reads the value at the query, then sorts the children of the node it filled by key.
inline char* jRead(char* pJson, char* pQuery, jReadElement* pResult, bnet::ElementNode* apNode)
{
    char* pResultJson = jReadParam(pJson, pQuery, pResult, NULL, apNode);
    if (apNode)
        SortNodes(apNode->kChildren.begin(), apNode->kChildren.end(), lessThanKey());
    return pResultJson;
}

// jReadCountArray: counts the elements of an array, reading each one into the matching child node.
inline char* jReadCountArray(char* pJson, jReadElement* pResult, bnet::ElementNode* apNode)
{
    jReadElement jElement;
    int jTok;
    unsigned __int64 i = 0;

    pResult->dataType = JREAD_ARRAY;
    pResult->elements = 0;
    pResult->error = 0;
    pResult->pValue = pJson;
    if (pJson[1] == ']')   // empty array
        return pJson + 2;

    while (1) {
        if (apNode)
            pJson = jRead(++pJson, DAT_142c4bb83, &jElement, &apNode->kChildren.pData[i]);   // array value
        else
            pJson = jRead(++pJson, DAT_142c4bb83, &jElement, NULL);
        if (pResult->error)
            break;
        pJson = jReadFindTok_f(pJson, &jTok);   // , or ]
        pResult->elements++;
        if (jTok == JREAD_EARRAY) {
            ++pJson;
            break;
        }
        if (jTok != JREAD_COMMA) {
            pResult->error = 9;   // Expected comma
            break;
        }
        ++i;
    }
    pResult->bytelen = (int)(pJson - (char*)pResult->pValue);
    return pJson;
}
}   // namespace f4m_1426e0880

// @f4 0x1426e1060
// ?jRead_double@@YANPEAD0PEAHPEAVElementNode@bnet@@@Z
namespace f4m_1426e1070 {
// The lookup result: a status and the found value at 0x10.
struct Result_1426e1070
{
    int32_t found;  // 0x00
    uint8_t unk04[0xc];
    void*   value;  // 0x10
    uint8_t unk18[0x10];
};

void jReadParam_f(void* a, void* b, Result_1426e1070* result, void* c, void* d);
void jRead_atof(void* value, double* out);

// Looks the key up and returns its value as a double, or 0.
double jRead_double_f(void* a, void* b, void* c, void* d)
{
    Result_1426e1070 result;
    jReadParam_f(a, b, &result, c, d);
    if (!result.found)
    {
        return 0.0;
    }
    double value;
    jRead_atof(result.value, &value);
    return value;
}
}   // namespace f4m_1426e1070

// @f4 0x1426e10b0
// ?jRead_long@@YAJPEAD0PEAHPEAVElementNode@bnet@@@Z
namespace f4m_1426e10c0 {
// One value read by the staged reader underneath: what kind of token it landed on, how
// many elements it collected (+0x04) and how long its text is (+0x08), the text itself at
// +0x10 and, at +0x18, the reason the read stopped - zero while the value is intact. The
// layout comes from the stores the reader makes through the pointer passed to it; only the
// kind and the text are read back here (Q5).
struct StagedValue
{
    uint32_t kind;   // +0x00
    uint32_t count;  // +0x04
    uint32_t length; // +0x08
    uint32_t gap0c;  // +0x0c
    char* text;      // +0x10
    uint32_t status; // +0x18
    uint32_t gap1c;  // +0x1c
};

// Reads the next value of the stream into `value`, continuing the scan that starts at the
// position held by `reader`.
extern void jReadParam_f(void* reader, void* stream, StagedValue* value, void* arg4,
                          void* arg5);

// Value of the next token as a number: a plain integer is read from its text, a
// true/false literal gives one or zero, and a value that carries no number gives zero.
int jRead_long_f(void* reader, void* stream, void* arg4, void* arg5)
{
    StagedValue value;

    jReadParam_f(reader, stream, &value, arg4, arg5);

    if (value.kind == 0 || value.kind == 6) {
        return 0;
    }
    if (value.kind == 5) {
        return value.text[0] == 't';
    }

    int result = 0;
    int negative = 0;
    const char* scan = value.text;

    if (*scan == '-') {
        negative = 1;
        ++scan;
    }

    char digit = *scan;
    while (digit >= '0' && digit <= '9') {
        result = result * 10 + (digit - '0');
        digit = *++scan;
    }

    if (negative) {
        result = -result;
    }
    return result;
}
}   // namespace f4m_1426e10c0

// @f4 0x1426e1180
// ?jRead_string@@YAHPEAD00HPEAHPEAVElementNode@bnet@@@Z
namespace f4m_1426e1190 {
// Result block filled by the lookup helper: success flag, length, data.
struct FUN_1426e1190_Result
{
    int iFound;
    int iUnknown04;
    int iLength;
    int iUnknown0C;
    const char* pData;
};

void jReadParam_f(void* a_context, void* a_key, FUN_1426e1190_Result* a_result, void* a_arg4, void* a_arg5);

// Copies the looked-up string into a caller buffer of a_size bytes, always terminated; returns the source length.
int jRead_string_f(void* a_context, void* a_key, char* a_buffer, int a_size, void* a_arg4, void* a_arg5)
{
    *a_buffer = 0;
    FUN_1426e1190_Result result;
    jReadParam_f(a_context, a_key, &result, a_arg4, a_arg5);
    if (!result.iFound)
        return 0;
    for (int i = 0; i < result.iLength; ++i) {
        if (i >= a_size - 1)
            break;
        *a_buffer++ = result.pData[i];
    }
    *a_buffer = 0;
    return result.iLength;
}
}   // namespace f4m_1426e1190

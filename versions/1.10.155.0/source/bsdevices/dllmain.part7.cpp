#include "f4_common.h"
#include <stdint.h>
#include <math.h>
#include <new>
#include <stdexcept>
#include <string>
#include <functional>
#include <utility>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include <stddef.h>
#include <windows.h>

// @f4 0x141b35fe0
// ??$?M_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@YA_NAEBV?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@0@0@Z
namespace f4m_141b35ff0 {
struct Value_141b35ff0;
int std_basic_string_compare(const Value_141b35ff0*, const Value_141b35ff0*);
bool std_operator_shift_leftwchar_t_struct_std_char_traits_class_myallocator(const Value_141b35ff0* left, const Value_141b35ff0* right)
{
    return std_basic_string_compare(left, right) < 0;
}
}   // namespace f4m_141b35ff0

// @f4 0x141b36070
// ??$_Buynode_if_nil@V?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@@?$_Tree@V?$_Tset_traits@V?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@U?$less@V?$basic_string@
namespace f4m_141b36080 {
// Nothing in the executable names this function, the helper it reaches, or the values that pass through
// them, so all three keep the placeholder names built from their addresses.  The helper is declared and not
// defined: this file is the routine that calls it, not the routine that does the work.
//
// Only the size of this type is evidenced.  It arrives in one register and leaves in the same kind of
// register, untouched, which is what makes it eight bytes; what those eight bytes hold is not visible here,
// and the code that runs after this one is no help either, since the helper only keeps the value and hands
// it on again.
struct Reference
{
    void *value;
};

void std_Tree_buy_Buynode(void *subject, Reference reference);

// Hands one reference to the helper and keeps nothing for itself: whatever the helper produces is not looked
// at on the way out, so there is no answer to give and the call is the whole of the work.
//
// Three things come in and two go on.  The first goes to the helper exactly as it arrived; the third goes
// to it in the next slot along, which is the only thing this function does to any of them.  The second is
// not used here at all - nothing in the function reads it, so nothing here says what it is - and the pair
// that continues is the pair the helper wants, so no argument is invented to make the call look tidier.
//
// Passing the reference on as the small structure it is, rather than as a number of the same width, is what
// makes this an ordinary call with a frame of its own: the value stays in its register either way, but a
// structure handed over by value is why the call is a call rather than a jump into the helper.
void std_Tree_Buynode_if_nil(void *subject, void *unused, Reference reference)
{
    std_Tree_buy_Buynode(subject, reference);
}
}   // namespace f4m_141b36080

// @f4 0x141b360c0
// ??$_Fn@V?$myallocator@U?$_Tree_node@V?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@PEAX@std@@@@V?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@@_Alloc_destroy@std@
namespace f4m_141b360d0 {
extern "C" void* DAT_145b67280;
extern "C" void* imp_free;

struct String_141b360d0 {
    union {
        char inlineBuf[16];
        char* heapPtr;
    };
    uint64_t length;
    uint64_t capacity;
};

extern "C" void std_Alloc_destroy_Fn(String_141b360d0* self, void* unused, String_141b360d0* r8)
{
    uint64_t* obj = reinterpret_cast<uint64_t*>(r8);
    if (obj[3] >= 8) {
        void* ptr = reinterpret_cast<void*>(obj[0]);
        void (*dealloc)(void*) = reinterpret_cast<void (*)(void*)>(DAT_145b67280);
        if (dealloc != nullptr) {
            dealloc(ptr);
        } else {
            reinterpret_cast<void (*)(void*)>(imp_free)(ptr);
        }
    }
    obj[3] = 7;
    obj[2] = 0;
    *reinterpret_cast<uint16_t*>(obj) = 0;
}
}   // namespace f4m_141b360d0

// @f4 0x141b36100
// ??$_Fn@V?$myallocator@U?$_Tree_node@V?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@PEAX@std@@@@V?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@V23@@_Alloc_construc
namespace f4m_141b36110 {
struct WStr;
void std_basic_string_Assign_rv(WStr* self, const WStr* src);
struct WStr
{
    unsigned short buf[8];
    unsigned long long uiSize;
    unsigned long long uiRes;
    WStr(const WStr& r)
    {
        uiRes = 7;
        uiSize = 0;
        buf[0] = 0;
        std_basic_string_Assign_rv(this, &r);
    }
};
void std_Alloc_construct_Fn(void* unused0, void* unused1, WStr* pDest, const WStr* pSrc)
{
    new (pDest) WStr(*pSrc);
}
}   // namespace f4m_141b36110

// @f4 0x141b36170
// ??$_Insert_at@V?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@U_Nil@2@@?$_Tree@V?$_Tset_traits@V?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@U?$less@V?$basic_stri
namespace f4m_141b36180 {
// src: FNV red-black insertion reference. FO4 node flags18/19, 64-byte node maximum, external allocation and one-pointer iterator recovered from target.
struct Value{void* field0;void* field8;void* field10;void* field18;};struct Node{Node* left;Node* parent;Node* right;unsigned char color,isnil;unsigned short field1a;unsigned field1c;Value value;};struct TreeIterator{Node* node;TreeIterator(Node* n,const void*):node(n){}TreeIterator(const TreeIterator& other):node(other.node){}};
struct Tree{Node* head;size_t count;size_t max_size()const{return (size_t)-1/sizeof(Node);}Node*& _Root(){return head->parent;}Node*& _Lmost(){return head->left;}Node*& _Rmost(){return head->right;}static Node*& _Left(Node* n){return n->left;}static Node*& _Right(Node* n){return n->right;}static Node*& _Parent(Node* n){return n->parent;}static unsigned char& _Color(Node* n){return n->color;}Node* std_Tree_buy_Buynode(const Value&);
void RotateLeft(Node* n){Node* p=n->right;n->right=p->left;if(!p->left->isnil)p->left->parent=n;p->parent=n->parent;if(n==head->parent)head->parent=p;else if(n==n->parent->left)n->parent->left=p;else n->parent->right=p;p->left=n;n->parent=p;}
void RotateRight(Node* n){Node* p=n->left;n->left=p->right;if(!p->right->isnil)p->right->parent=n;p->parent=n->parent;if(n==head->parent)head->parent=p;else if(n==n->parent->right)n->parent->right=p;else n->parent->left=p;p->right=n;n->parent=p;}
TreeIterator std_Tree_Insert_at(bool,Node*,const Value&);};
TreeIterator Tree::std_Tree_Insert_at(bool addLeft, Node* parent, const Value& value)
{
    if (max_size() - 1 <= count)
        std::_Xlength_error("map/set<T> too long");
    Node* added = std_Tree_buy_Buynode(value);
    ++count;added->parent=parent;
    if (parent == head)
    {
        _Root() = added;
        _Lmost() = added;
        _Rmost() = added;
    }
    else if (addLeft)
    {
        _Left(parent) = added;
        if (parent == _Lmost())
            _Lmost() = added;
    }
    else
    {
        _Right(parent) = added;
        if (parent == _Rmost())
            _Rmost() = added;
    }
    for (Node* node = added; _Color(_Parent(node)) == 0;)
    {
        if (_Parent(node) == _Left(_Parent(_Parent(node))))
        {
            parent = _Right(_Parent(_Parent(node)));
            if (_Color(parent) == 0)
            {
                _Color(_Parent(node)) = 1;
                _Color(parent) = 1;
                _Color(_Parent(_Parent(node))) = 0;
                node = _Parent(_Parent(node));
            }
            else
            {
                if (node == _Right(_Parent(node)))
                {
                    node = _Parent(node);
                    RotateLeft(node);
                }
                _Color(_Parent(node)) = 1;
                _Color(_Parent(_Parent(node))) = 0;
                RotateRight(_Parent(_Parent(node)));
            }
        }
        else
        {
            parent = _Left(_Parent(_Parent(node)));
            if (_Color(parent) == 0)
            {
                _Color(_Parent(node)) = 1;
                _Color(parent) = 1;
                _Color(_Parent(_Parent(node))) = 0;
                node = _Parent(_Parent(node));
            }
            else
            {
                if (node == _Left(_Parent(node)))
                {
                    node = _Parent(node);
                    RotateRight(node);
                }
                _Color(_Parent(node)) = 1;
                _Color(_Parent(_Parent(node))) = 0;
                RotateLeft(_Parent(_Parent(node)));
            }
        }
    }
    _Color(_Root()) = 1;
    return TreeIterator(added, this);
}
}   // namespace f4m_141b36180

// @f4 0x141b36440
// ??$_Insert_nohint@V?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@U_Nil@2@@?$_Tree@V?$_Tset_traits@V?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@U?$less@V?$basic_
namespace f4m_141b36450 {
// src: the shared symbol map (std::basic_string<wchar_t, std::char_traits<wchar_t>, myallocator<wchar_t> >)
template <class T>
class myallocator : public std::allocator<T>
{
public:
    template <class U>
    struct rebind
    {
        typedef myallocator<U> other;
    };

    myallocator() {}
    myallocator(const myallocator&) {}
    template <class U>
    myallocator(const myallocator<U>&) {}
};

typedef std::basic_string<wchar_t, std::char_traits<wchar_t>, myallocator<wchar_t> > MyWString;

// src: the shared symbol map (std::_Tree_buy<WString, std::allocator<WString> >)
struct WString : public MyWString
{
};

// A set of wide strings laid out as the standard library's red-black tree: a head node (left = leftmost,
// parent = root, right = rightmost; isnil set) and the element count.
// src: PC_PDB_2019 0x141b36450 (std::_Tree<std::_Tset_traits<WString, std::less<WString>, std::allocator<WString>, 0> >)
class WStringSet
{
public:
    struct Node
    {
        Node* pLeft;      // 0x00
        Node* pParent;    // 0x08
        Node* pRight;     // 0x10
        char cColor;      // 0x18
        char cIsNil;      // 0x19
        WString kValue;   // 0x20
    };

    // Marks an insert that has no prepared node (the value is copied into a new one).
    struct NoNode
    {
    };

    class iterator
    {
    public:
        iterator(Node* apNode) : pNode(apNode) {}

        bool operator==(const iterator& arRhs) const { return pNode == arRhs.pNode; }

        iterator& operator--()
        {
            if (pNode->cIsNil)
                pNode = pNode->pRight;
            else if (!pNode->pLeft->cIsNil)
            {
                Node* pMax = pNode->pLeft;
                while (!pMax->pRight->cIsNil)
                    pMax = pMax->pRight;
                pNode = pMax;
            }
            else
            {
                Node* pParent;
                while (!(pParent = pNode->pParent)->cIsNil && pNode == pParent->pLeft)
                    pNode = pParent;
                if (!pNode->cIsNil)
                    pNode = pParent;
            }
            return *this;
        }

        Node* pNode;
    };

    typedef std::pair<iterator, bool> InsertResult;

    iterator begin() const { return iterator(pHead->pLeft); }

    InsertResult InsertNoHint(bool abLeftish, const WString& arValue, NoNode aNewNode);

    // Links a new node holding the value next to the found place.
    iterator std_Tree_Insert_at(bool abAddLeft, Node* apWhere, const WString& arValue, NoNode aNewNode);

    Node* pHead;          // 0x00
    std::size_t uiSize;   // 0x08
};

// Inserts a name unless the set already holds it (std::set<WString>::insert without a hint).
WStringSet::InsertResult WStringSet::InsertNoHint(bool abLeftish, const WString& arValue, NoNode aNewNode)
{
    try
    {
        std::less<WString> kLess;
        Node* pTry = pHead->pParent;
        Node* pWhere = pHead;
        bool bAddLeft = true;

        // Walk down to the leaf the value belongs under (leftish: before equal elements).
        while (!pTry->cIsNil)
        {
            pWhere = pTry;
            if (abLeftish)
                bAddLeft = !kLess(pTry->kValue, arValue);
            else
                bAddLeft = kLess(arValue, pTry->kValue);
            pTry = bAddLeft ? pTry->pLeft : pTry->pRight;
        }

        // A duplicate would sit just before the place found: check against the previous element.
        iterator kWhere(pWhere);
        if (bAddLeft)
        {
            if (kWhere == begin())
                return InsertResult(std_Tree_Insert_at(true, pWhere, arValue, aNewNode), true);
            --kWhere;
        }

        if (kLess(kWhere.pNode->kValue, arValue))
            return InsertResult(std_Tree_Insert_at(bAddLeft, pWhere, arValue, aNewNode), true);
        return InsertResult(kWhere, false);
    }
    catch (...)
    {
        // A prepared node would be freed here; without one there is nothing to undo.
        throw;
    }
}
}   // namespace f4m_141b36450

// @f4 0x141b36760
// ??$construct@V?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@V12@@?$_Wrap_alloc@V?$myallocator@U?$_Tree_node@V?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@PEAX@st
namespace f4m_141b36770 {
struct WStr
{
    wchar_t buf[8];
    unsigned long long size;
    unsigned long long cap;
    WStr(WStr&& o);
};
void std_basic_string_Assign_rv(WStr*, WStr*);
WStr::WStr(WStr&& o)
{
    cap = 7;
    size = 0;
    buf[0] = 0;
    std_basic_string_Assign_rv(this, &o);
}
struct Alloc { void std_Wrap_alloc_construct(WStr* p, WStr&& v); };
void Alloc::std_Wrap_alloc_construct(WStr* p, WStr&& v)
{
    ::new ((void*)p) WStr((WStr&&)v);
}
}   // namespace f4m_141b36770

// @f4 0x141b367e0
// ??$construct@V?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@V12@@?$allocator_traits@V?$myallocator@U?$_Tree_node@V?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@PE
namespace f4m_141b367f0 {
struct WorkItem_141b367f0
{
    uint16_t unk00;              
    uint16_t unk02;              
    uint32_t unk04;              
    uint64_t unk08;              
    void* unk10;                 
    uint64_t unk18;

    WorkItem_141b367f0(void* context);
};

void std_basic_string_Assign_rv(WorkItem_141b367f0* item, void* context);

inline WorkItem_141b367f0::WorkItem_141b367f0(void* context)
{
    unk18 = 7;
    unk10 = 0;
    unk00 = 0;
    std_basic_string_Assign_rv(this, context);
}

void std_allocator_traits_construct(void* owner, WorkItem_141b367f0* item, void* context)
{
    ::new (item) WorkItem_141b367f0(context);
}
}   // namespace f4m_141b367f0

// @f4 0x141b36890
// ??$destroy@V?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@@?$_Wrap_alloc@V?$myallocator@U?$_Tree_node@V?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@PEAX@std@@@@@
namespace f4m_141b368a0 {
// Optional replacement for free used by the wide-string allocator.
extern void (*DAT_145b67280)(void* memory);

// Wide string storage (small-buffer layout: eight characters inline, else a heap pointer).
struct WideStringData
{
    union
    {
        wchar_t buffer[8];
        wchar_t* pointer;
    };
    size_t size;      // 0x10
    size_t capacity;  // 0x18
};

// Allocator side of the wide string.
struct WideStringAllocator
{
    void std_Wrap_alloc_destroy(WideStringData* string);
};

// Frees the string's heap buffer (if any) and resets it to an empty inline string.
void WideStringAllocator::std_Wrap_alloc_destroy(WideStringData* string)
{
    if (string->capacity >= 8)
    {
        if (DAT_145b67280)
            DAT_145b67280(string->pointer);
        else
            free(string->pointer);
    }
    string->capacity = 7;
    string->size = 0;
    string->buffer[0] = 0;
}
}   // namespace f4m_141b368a0

// @f4 0x141b368d0
// ??$destroy@V?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@@?$allocator@U?$_Tree_node@V?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@PEAX@std@@@std@@QEAAXPEAV?$bas
namespace f4m_141b368e0 {
extern "C" void* DAT_145b67280;
extern "C" void* imp_free;

struct Cls_141b368e0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void std_allocator_destroy(void* a, Cls_141b368e0* self)
{
    if (self->unk18 >= 8) {
        void* p = reinterpret_cast<void*>(self->unk00);
        void (*fn)(void*) = reinterpret_cast<void (*)(void*)>(DAT_145b67280);
        if (fn != nullptr) {
            fn(p);
        } else {
            reinterpret_cast<void (*)(void*)>(imp_free)(p);
        }
    }
    self->unk18 = 7;
    self->unk10 = 0;
    *reinterpret_cast<uint16_t*>(self) = 0;
}
}   // namespace f4m_141b368e0

// @f4 0x141b36910
// ??$destroy@V?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@@?$allocator_traits@V?$myallocator@U?$_Tree_node@V?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@PEAX@std
namespace f4m_141b36920 {
extern void (*DAT_145b67280)(void*);

struct WString_141b36920
{
    union
    {
        wchar_t buf[8];
        wchar_t* ptr;
    };
    uint64_t size;        // 0x10
    uint64_t capacity;    // 0x18
};

void std_allocator_traits_destroy(void* unused, WString_141b36920* s)
{
    if (s->capacity >= 8)
    {
        void* p = s->ptr;
        if (DAT_145b67280)
            DAT_145b67280(p);
        else
            free(p);
    }
    s->capacity = 7;
    s->size = 0;
    s->buf[0] = 0;
}
}   // namespace f4m_141b36920

// @f4 0x141b369c0
// ??0?$_Tree@V?$_Tset_traits@V?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@U?$less@V?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@@2@V?$myallocator@V?$basic_string
namespace f4m_141b369d0 {
void* std_Tree_alloc_Buyheadnode(void*);

void* std_Tree_ctor(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_141b369d0

// @f4 0x141b369f0
// ??0?$_Tree_alloc@$0A@U?$_Tree_base_types@V?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@V?$myallocator@V?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@@@@std@@@std
namespace f4m_141b36a00 {
void* std_Tree_alloc_Buyheadnode(void*);

void* std_Tree_alloc_ctor(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_141b36a00

// @f4 0x141b36a20
// ??0?$_Tree_buy@V?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@V?$myallocator@V?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@@@@std@@QEAA@AEBV?$myallocator@V?$basi
namespace f4m_141b36a30 {
void* std_Tree_alloc_Buyheadnode(void*);

void* std_Tree_buy_ctor(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_141b36a30

// @f4 0x141b36a50
// ??0?$_Tree_comp@$0A@V?$_Tset_traits@V?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@U?$less@V?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@@2@V?$myallocator@V?$bas
namespace f4m_141b36a60 {
void* std_Tree_alloc_Buyheadnode(void*);

void* std_Tree_comp_ctor(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_141b36a60

// @f4 0x141b36b00
// ??0?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@QEAA@$$QEAV01@@Z
namespace f4m_141b36b10 {
struct Object
{
	volatile unsigned short u0;
	char pad02[0xe];
	volatile unsigned __int64 u10;
	volatile unsigned __int64 u18;
};
void std_basic_string_Assign_rv(Object* apThis);

Object* std_basic_string_ctor(Object* apThis)
{
	apThis->u18 = 7;
	apThis->u10 = 0;
	apThis->u0 = 0;
	std_basic_string_Assign_rv(apThis);
	return apThis;
}
}   // namespace f4m_141b36b10

// @f4 0x141b36b30
// ??0?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@QEAA@PEB_W@Z
namespace f4m_141b36b40 {
extern "C" void std_basic_string_assign(void* self, const uint16_t* str, uint64_t len);

struct Str_141b36b40 {
    uint16_t unk00;
    uint8_t unk02[6];
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" Str_141b36b40* std_basic_string_ctor_2(Str_141b36b40* self, const uint16_t* str)
{
    uint64_t len = 0;
    self->unk18 = 7;
    self->unk10 = 0;
    self->unk00 = 0;
    if (str[0] != 0) {
        len = 0xFFFFFFFFFFFFFFFFULL;
        do {
            ++len;
        } while (str[len] != 0);
    }
    std_basic_string_assign(self, str, len);
    return self;
}
}   // namespace f4m_141b36b40

// @f4 0x141b36bb0
// ??0?$set@V?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@U?$less@V?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@@2@V?$myallocator@V?$basic_string@_WU?$char_traits@
namespace f4m_141b36bc0 {
void* std_Tree_alloc_Buyheadnode(void*);

void* std_set_ctor(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_141b36bc0

// @f4 0x141b36be0
// ??1?$_Tree@V?$_Tset_traits@V?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@U?$less@V?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@@2@V?$myallocator@V?$basic_string
namespace f4m_141b36bf0 {
// The iterator the erase writes.  src: reasoned name
struct Iterator
{
    void* m_pNode;   // 0x00
    Iterator() {}
};

// Erases a range and writes the resulting iterator.  src: reasoned name
extern "C" void* std_Tree_erase(void* aTree, Iterator&& aOut, void* aFirst, void* aLast);

// The engine's deallocator hook.  src: reasoned name
extern "C" void (*DAT_145b67280)(void* aObj);

// The CRT free.  src: CRT
extern "C" __declspec(dllimport) void free(void* aObj);

// The tree.  src: reasoned name
struct Self
{
    void* m_pHead;   // 0x00
};

// Erases every node and frees the head.
// src: reasoned name
void std_Tree_dtor(Self* self)
{
    std_Tree_erase(self, Iterator(), *(void**)self->m_pHead, self->m_pHead);

    void (*dealloc)(void*) = DAT_145b67280;
    if (dealloc)
        dealloc(self->m_pHead);
    else
        free(self->m_pHead);
}
}   // namespace f4m_141b36bf0

// @f4 0x141b36c80
// ??1?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@QEAA@XZ
namespace f4m_141b36c90 {
extern void (*DAT_145b67280)(void *memory);

void std_basic_string_dtor(void *object) {
  char *bytes = static_cast<char *>(object);
  if (*reinterpret_cast<uint64_t *>(bytes + 0x18) >= 8) {
    void *memory = *reinterpret_cast<void **>(bytes);
    if (DAT_145b67280) {
      DAT_145b67280(memory);
    } else {
      free(memory);
    }
  }
  *reinterpret_cast<uint64_t *>(bytes + 0x18) = 7;
  *reinterpret_cast<uint64_t *>(bytes + 0x10) = 0;
  *reinterpret_cast<uint16_t *>(bytes) = 0;
}
}   // namespace f4m_141b36c90

// @f4 0x141b36cc0
// ??1?$set@V?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@U?$less@V?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@@2@V?$myallocator@V?$basic_string@_WU?$char_traits@
namespace f4m_141b36cd0 {
struct TreeNode
{
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
};

struct Tree
{
    TreeNode* sentinel;
    size_t size;

    void std_Tree_erase(TreeNode** next, TreeNode* first, TreeNode* last);
    void std_set_dtor();
};

extern void (*DAT_145b67280)(void* block);

inline void ReleaseTreeNode(TreeNode* node)
{
    if (DAT_145b67280)
        return DAT_145b67280(node);
    return free(node);
}

void Tree::std_set_dtor()
{
    {
        TreeNode* next;
        TreeNode* last = sentinel;
        std_Tree_erase(&next, last->left, last);
    }
    return ReleaseTreeNode(sentinel);
}
}   // namespace f4m_141b36cd0

// @f4 0x141b36e40
// ??F?$_Tree_const_iterator@V?$_Tree_val@U?$_Tree_simple_types@V?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@@std@@@std@@@std@@QEAAAEAV01@XZ
namespace f4m_141b36e50 {
void std_Tree_unchecked_const_iterator_op_decrement();

void *std_Tree_const_iterator_op_decrement(void *object) {
  std_Tree_unchecked_const_iterator_op_decrement();
  return object;
}
}   // namespace f4m_141b36e50

// @f4 0x141b36e60
// ??F?$_Tree_unchecked_const_iterator@V?$_Tree_val@U?$_Tree_simple_types@V?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@@std@@@std@@U_Iterator_base0@2@@std@@QEAAAEAV01@XZ
namespace f4m_141b36e70 {
// A red-black tree node of a std::map (VS2012 layout).
struct TreeNode_141b36e70 {
    TreeNode_141b36e70* left;
    TreeNode_141b36e70* parent;
    TreeNode_141b36e70* right;
    char color;
    char isNil;
};

struct TreeIterator_141b36e70 {
    TreeNode_141b36e70* ptr;

    TreeIterator_141b36e70& operator--();
};

// src: reasoned name (std::_Tree iterator operator--: steps to the in-order predecessor)
TreeIterator_141b36e70& TreeIterator_141b36e70::operator--()
{
    if (ptr->isNil) {
        ptr = ptr->right;
    } else if (!ptr->left->isNil) {
        TreeNode_141b36e70* node = ptr->left;
        while (!node->right->isNil)
            node = node->right;
        ptr = node;
    } else {
        TreeNode_141b36e70* node;
        while (!(node = ptr->parent)->isNil && ptr == node->left)
            ptr = node;
        if (!ptr->isNil)
            ptr = node;
    }
    return *this;
}
}   // namespace f4m_141b36e70

// @f4 0x141b36ee0
// ??R?$less@V?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@@std@@QEBA_NAEBV?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@1@0@Z
namespace f4m_141b36ef0 {
int std_basic_string_compare(void* a, void* b);

// src: reasoned; true when std_basic_string_compare on the last two arguments is negative (a less-than functor). Name unknown.
bool std_less_operator(void* unused, void* a, void* b)
{
    return std_basic_string_compare(a, b) < 0;
}
}   // namespace f4m_141b36ef0

// @f4 0x141b36f00
// ??_G?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@QEAAPEAXI@Z
namespace f4m_141b36f10 {
struct WideString
{
    union
    {
        wchar_t* heap;
        wchar_t inlineText[8];
    };
    size_t length;
    size_t capacity;

    WideString* FUN_141b36f00(uint32_t deletionFlags);
};

extern void (*DAT_145b67280)(void*);
void op_delete(void* storage);

inline void ReleaseStringBuffer(void* buffer)
{
    if (DAT_145b67280)
        DAT_145b67280(buffer);
    else
        free(buffer);
}

WideString* WideString::FUN_141b36f00(uint32_t deletionFlags)
{
    if (capacity >= 8)
        ReleaseStringBuffer(heap);
    capacity = 7;
    length = 0;
    inlineText[0] = L'\0';
    if (deletionFlags & 1)
        op_delete(this);
    return this;
}
}   // namespace f4m_141b36f10

// @f4 0x141b36fd0
// ?_Buyheadnode@?$_Tree_alloc@$0A@U?$_Tree_base_types@V?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@V?$myallocator@V?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@@
namespace f4m_141b36fe0 {
extern "C" __declspec(dllimport) void* __cdecl malloc(size_t size);
extern "C" __declspec(dllimport) void __cdecl free(void* ptr);

extern unsigned __int64 DAT_145b67288;
extern unsigned __int64 DAT_145b67280;

struct TreeNode
{
    TreeNode* parent;
    TreeNode* left;
    TreeNode* right;
    unsigned char color;
    unsigned char isNil;
};

struct TreeAllocator
{
    // std::_Tree_alloc::_Buyheadnode // src: PDB 1.10.155
    TreeNode* std_Tree_alloc_Buyheadnode();
};

TreeNode* TreeAllocator::std_Tree_alloc_Buyheadnode()
{
    TreeNode* node;
    if (DAT_145b67288 != 0)
        node = (TreeNode*)(*(void* (__cdecl*)(size_t))DAT_145b67288)(0x40);
    else
        node = (TreeNode*)malloc(0x40);

    try
    {
        if (&node->parent != nullptr)
            node->parent = node;
        if (&node->left != nullptr)
            node->left = node;
        if (&node->right != nullptr)
            node->right = node;
    }
    catch (...)
    {
        if (DAT_145b67280 != 0)
            (*(void (__cdecl*)(void*))DAT_145b67280)(node);
        else
            free(node);
        throw;
    }

    node->color = 1;
    node->isNil = 1;
    return node;
}
}   // namespace f4m_141b36fe0

// @f4 0x141b37030
// ?_Buynode0@?$_Tree_buy@V?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@V?$myallocator@V?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@@@@std@@QEAAPEAU?$_Tree_node@V
namespace f4m_141b37040 {
extern unsigned __int64 DAT_145b67288;
extern unsigned __int64 DAT_145b67280;

// The first three members of a std::_Tree node are the link pointers.
struct TreeNode {
    void* left;
    void* parent;
    void* right;
};

// std::_Tree_buy<std::basic_string<wchar_t,std::char_traits<wchar_t>,myallocator<wchar_t>>,
// myallocator<std::basic_string<wchar_t,std::char_traits<wchar_t>,myallocator<wchar_t>>>>::_Buynode0()  // src: PDB 1.10.155
void* std_Tree_buy_Buynode0(void* a1)
{
    void* pnode = DAT_145b67288
        ? ((void* (*)(size_t))DAT_145b67288)(0x40)
        : malloc(0x40);

    try {
        {
            void** p = &((TreeNode*)pnode)->left;
            if (p)
                *p = *(void**)a1;
        }
        {
            void** p = &((TreeNode*)pnode)->parent;
            if (p)
                *p = *(void**)a1;
        }
        {
            void** p = &((TreeNode*)pnode)->right;
            if (p)
                *p = *(void**)a1;
        }
    } catch (...) {
        if (DAT_145b67280)
            ((void (*)(void*))DAT_145b67280)(pnode);
        else
            free(pnode);
        throw;
    }
    return pnode;
}
}   // namespace f4m_141b37040

// @f4 0x141b37750
// ?_Xlen@?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@QEBAXXZ
namespace f4m_141b37760 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xlength_error(const char* message);
}

// src: a string in the executable ("string too long"): std::basic_string's length error (_Xlen).
void std_basic_string_Xlen()
{
    std::_Xlength_error("string too long");
}
}   // namespace f4m_141b37760

// @f4 0x141b37770
// ?_Xran@?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@QEBAXXZ
namespace f4m_141b37780 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xout_of_range(const char* message);
}

// src: a string in the executable ("invalid string position"): std::basic_string's range error (_Xran).
void std_basic_string_Xran()
{
    std::_Xout_of_range("invalid string position");
}
}   // namespace f4m_141b37780

// @f4 0x141b37a00
// ?_initPadLibrary@@YA_NXZ
namespace f4m_141b37a10 {
// src: RTTI
extern "C" __declspec(dllimport) unsigned long long _beginthread(void (*start)(void*), unsigned int stackSize, void* arg);

extern "C" unsigned char DAT_145b65d40;
extern "C" unsigned char DAT_145b65d42;
extern "C" unsigned char DAT_145b65d43;
extern "C" unsigned char DAT_145b65d44;
extern "C" unsigned long long DAT_145b65d48;
extern "C" unsigned long long DAT_145b65d50;

void libpadInitializeUtility();
void libpadInitializeAllDevice();
void FUN_141b3b0f0(void* arg);
void FUN_141b397b0(void* arg);

bool initPadLibrary()
{
    if (!DAT_145b65d40)
    {
        libpadInitializeUtility();
        libpadInitializeAllDevice();

        DAT_145b65d43 = 1;
        DAT_145b65d42 = 1;
        DAT_145b65d44 = 1;
        DAT_145b65d40 = 1;

        unsigned long long first = _beginthread(FUN_141b3b0f0, 0, 0);
        DAT_145b65d48 = first;
        if (first == (unsigned long long)-1)
            return false;

        unsigned long long second = _beginthread(FUN_141b397b0, 0, 0);
        DAT_145b65d50 = second;
        if (second == (unsigned long long)-1)
            return false;
    }
    return true;
}
}   // namespace f4m_141b37a10

// @f4 0x141b37c80
// ?_libpadGetInternalMode@@YA_NXZ
namespace f4m_141b37c90 {
extern uint8_t DAT_145b65d41;

uint32_t libpadGetInternalMode()
{
    return DAT_145b65d41;
}
}   // namespace f4m_141b37c90

// @f4 0x141b37c90
// ?_libpadGetProductId@@YAHHPEAG@Z
namespace f4m_141b37ca0 {
int libpadDeviceLock();
void libpadDeviceUnlock();

// ours: a stand-in for a libpad device record (0x1e8 bytes; fields by the offsets this function touches; the PDB has no type for it).
struct LibpadDevice
{
    wchar_t* name;        // 000 (own name)
    int deviceId;         // 008 (own name)
    uint8_t unknown010[0x16];
    uint16_t productId;   // 022 (own name)
    uint8_t unknown024[4];
    uint8_t unknown028;   // 028
    uint8_t unknown029[0x1BF];
};

extern LibpadDevice DAT_145b65d60[8];

int libpadGetProductId(int deviceId, unsigned short* productId)
{
    if (libpadDeviceLock() != 0)
    {
        return 0;
    }

    LibpadDevice* found = 0;  // Q14: matching device record, kept for the bytes (the PDB lists no such local); 418 B with it, 214 B for a pointer-walk first search
    for (int i = 0; i < 8; ++i)  // Q14: table index, kept for the bytes (the PDB lists no such local); 418 B with the index, 214 B for a pointer-walk first search
    {
        if (DAT_145b65d60[i].name != 0 && DAT_145b65d60[i].deviceId == deviceId)
        {
            found = &DAT_145b65d60[i];
        }
    }

    if (found != 0 && found->unknown028 != 0)
    {
        wchar_t* foundName = found->name;  // Q14: found record's name, kept for the bytes (the PDB lists no such local); 418 B with it, 419 B when the name is reloaded on every iteration
        for (int i = 0; i < 8; ++i)  // Q14: table index, kept for the bytes (the PDB lists no such local); 418 B with the index; a pointer-walk second search is the same 418 B extent but tests unsigned where the game's test is signed
        {
            LibpadDevice* entry = &DAT_145b65d60[i];  // Q14: table walk pointer, kept for the bytes (the PDB lists no such local); 418 B with it, 462 B when the table is indexed directly in the loop body
            if (entry->name != 0 && wcscmp(entry->name, foundName) == 0 && entry->unknown028 == 0)
            {
                *productId = entry->productId;
                libpadDeviceUnlock();
                return 0;
            }
        }
        libpadDeviceUnlock();
        return (int)0x80920007;
    }
    else if (found == 0)
    {
        libpadDeviceUnlock();
        return (int)0x80920007;
    }
    else
    {
        *productId = found->productId;
        libpadDeviceUnlock();
        return 0;
    }
}
}   // namespace f4m_141b37ca0

// @f4 0x141b384b0
// ?_libpadSendOutputReportAsync@@YAHHPEAEGP6AXHHH@Z@Z
namespace f4m_141b384c0 {
struct _RTL_CRITICAL_SECTION;
typedef _RTL_CRITICAL_SECTION CRITICAL_SECTION;
typedef void* HANDLE;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* apSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* apSection);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(HANDLE ahSemaphore, long aiReleaseCount, long* apPreviousCount);


extern CRITICAL_SECTION DAT_145b66d48; // guards both lists
extern HANDLE DAT_145b66d40;
extern void* (*DAT_145b67288)(size_t size);
extern void (*DAT_145b67280)(void* memory);

// A message waiting for the worker thread; free nodes are recycled through a separate list.
struct QueuedMessage
{
    uint32_t id;         // 00
    void* data;          // 08
    uint16_t length;     // 10
    void* callback;      // 18
    QueuedMessage* next; // 20
};

extern QueuedMessage* DAT_145b67270; // pending messages, oldest first
extern QueuedMessage* DAT_145b67278; // free nodes

// Copies the message into a new block and appends it to the pending list, then wakes the worker.
uint32_t libpadSendOutputReportAsync(uint32_t id, const void* data, uint16_t length, void* callback)
{
    uint16_t storedLength = length;
    uint32_t storedId = id;
    size_t allocationSize = storedLength;
    void* storedCallback = callback;
    const void* storedData = data;

    void* memory = DAT_145b67288 != 0 ? DAT_145b67288(allocationSize) : malloc(allocationSize);
    if (memory == 0)
        return 0x80010004;

    memcpy(memory, storedData, allocationSize);

    EnterCriticalSection(&DAT_145b66d48);
    QueuedMessage* node = 0;
    QueuedMessage* freeHead = DAT_145b67278;
    if (freeHead != 0) {
        node = freeHead;
        DAT_145b67278 = freeHead->next;
        freeHead->next = 0;
    }
    LeaveCriticalSection(&DAT_145b66d48);

    if (node == 0) {
        if (DAT_145b67280 != 0)
            DAT_145b67280(memory);
        else
            free(memory);
        return 0x80010004;
    }

    node->id = storedId;
    node->data = memory;
    node->length = storedLength;
    node->next = 0;
    node->callback = storedCallback;

    EnterCriticalSection(&DAT_145b66d48);
    node->next = 0;
    if (DAT_145b67270 == 0) {
        DAT_145b67270 = node;
    } else {
        QueuedMessage* tail = DAT_145b67270;
        while (tail->next != 0)
            tail = tail->next;
        tail->next = node;
    }
    LeaveCriticalSection(&DAT_145b66d48);

    ReleaseSemaphore(DAT_145b66d40, 1, 0);
    return 0;
}
}   // namespace f4m_141b384c0

// @f4 0x141b38a10
// ?assign@?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@QEAAAEAV12@PEB_W_K@Z
namespace f4m_141b38a20 {
struct WString;
extern WString* std_basic_string_assign_2(WString* self, const WString* rhs, size_t off, size_t count);
extern void std_basic_string_Copy(WString* self, size_t newCapacity, size_t oldSize);

struct WString {
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    } u;
    size_t size;
    size_t reserved;

    wchar_t* data() { return reserved >= 8 ? u.ptr : u.buf; }
    __forceinline void eos(size_t n)
    {
        size = n;
        data()[n] = 0;
    }
    static __forceinline void copy(wchar_t* dest, const wchar_t* src, size_t n)
    {
        if (n)
            memcpy(dest, src, n * sizeof(wchar_t));
    }
    __forceinline bool grow(size_t n)
    {
        if (n > 0x7ffffffffffffffeULL)
            std::_Xlength_error("string too long");
        if (reserved < n) {
            std_basic_string_Copy(this, n, size);
        } else if (n == 0) {
            eos(0);
        }
        return 0 < n;
    }
    WString& assign(const wchar_t* str, size_t count);
};

// src: reasoned name (basic_string<wchar_t>::assign)
WString& WString::assign(const wchar_t* str, size_t count)
{
    if (str && str >= data() && data() + size > str) {
        return *std_basic_string_assign_2(this, this, str - data(), count);
    }
    if (grow(count)) {
        copy(data(), str, count);
        eos(count);
    }
    return *this;
}
}   // namespace f4m_141b38a20

// @f4 0x141b38b80
// ?clear@?$_Tree@V?$_Tset_traits@V?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@U?$less@V?$basic_string@_WU?$char_traits@_W@std@@V?$myallocator@_W@@@std@@@2@V?$myallocator@V?$basic_st
namespace f4m_141b38b90 {
extern "C" void std_Tree_Erase(void* self, void* node);

struct List_1402739b0 {
    void* head;
    uint64_t count;
};

extern "C" void std_Tree_clear(List_1402739b0* self)
{
    void* node = self->head;
    std_Tree_Erase(self, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(node) + 8));
    void* head = self->head;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(head) + 8) = head;
    head = self->head;
    *reinterpret_cast<void**>(head) = head;
    head = self->head;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(head) + 0x10) = head;
    self->count = 0;
}
}   // namespace f4m_141b38b90

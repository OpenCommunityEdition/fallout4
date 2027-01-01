#include "f4_common.h"
#include <cstddef>
#include <map>

// @f4 0x141483080
// std::_Tree<std::_Tset_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::b   xtree:1645
namespace f4m_141483090 {
struct Reference { void *value; };
void std_Tree_buy_Buynode(void *a, void *source);

void std_Tree_Buynode_if_nil(void *a, Reference unused, void *source)
{
    std_Tree_buy_Buynode(a, source);
}
}   // namespace f4m_141483090

// @f4 0x1414830a0
// std::_Tree<std::_Tmap_traits<Json::Value::CZString,Json::Value,std::less<Json::Value::CZString>,std::allocator<std::pair<Json::Value::CZString const ,Json::Value> >,0> >::_Copy<std::integral_constant<   xtree:1930
namespace f4m_1414830b0 {
struct Node_1414830b0 {
    Node_1414830b0* unk00;   
    Node_1414830b0* unk08;   
    Node_1414830b0* unk10;   
    uint8_t unk18;           
    uint8_t unk19;           
};

struct Object_1414830b0 {
    Node_1414830b0* unk00;   
    Node_1414830b0* unk08;   
};

struct Context_1414830b0 {
    Node_1414830b0* unk00;   
    Node_1414830b0* unk08;   
};

Node_1414830b0* std_Tree_Copy_nodes(Object_1414830b0* tree, Node_1414830b0* node, Node_1414830b0* root, uint32_t flag);

void std_Tree_Copy(Object_1414830b0* tree, Context_1414830b0* context, bool flag)
{
    Node_1414830b0* root = tree->unk00;
    root->unk08 = std_Tree_Copy_nodes(tree, context->unk00->unk08, root, flag);
    tree->unk08 = context->unk08;

    Node_1414830b0* node = tree->unk00;
    Node_1414830b0* current = node->unk08;
    if (current->unk19 == 0) {
        Node_1414830b0* next = current->unk00;
        while (next->unk19 == 0) {
            current = next;
            next = next->unk00;
        }
        node->unk00 = current;

        node = tree->unk00;
        current = node->unk08;
        next = current->unk10;
        while (next->unk19 == 0) {
            current = next;
            next = next->unk10;
        }
        node->unk10 = current;
        return;
    }

    tree->unk00->unk00 = tree->unk00;
    tree->unk00->unk10 = tree->unk00;
}
}   // namespace f4m_1414830b0

// @f4 0x141483150
// std::_Tree<std::_Tmap_traits<Json::Value::CZString,Json::Value,std::less<Json::Value::CZString>,std::allocator<std::pair<Json::Value::CZString const ,Json::Value> >,0> >::_Copy_nodes<std::integral_con   xtree:1961
namespace f4m_141483160 {
// src: PC_PDB_2019 0x141483160
// std::_Tree<std::_Tmap_traits<Json::Value::CZString,Json::Value,
//   std::less<Json::Value::CZString>,
//   std::allocator<std::pair<Json::Value::CZString const,Json::Value> >,0>
// >::_Copy_nodes<std::integral_constant<bool,0> >
// Original source file: CRT/lib_json/jsoncpp.cpp

typedef struct {
    void* _Left;     // +0x00
    void* _Parent;   // +0x08
    void* _Right;    // +0x10
    char  _Color;    // +0x18
    char  _Isnil;    // +0x19
    char  _pad[6];
    char  _Myval[8]; // +0x20
} TreeNode;

extern "C" void* std_Tree_buy_Buynode_2(void* self, void* value);
extern "C" void  std_Tree_Erase(void* self, void* root);

void* std_Tree_Copy_nodes(void* self, void* rootnode, void* wherenode, char movefl)
{
    void* newroot = *(void**)self;
    TreeNode* root = (TreeNode*)rootnode;
    if (root->_Isnil == 0)
    {
        void* pnode = std_Tree_buy_Buynode_2(self, &root->_Myval);
        TreeNode* pn = (TreeNode*)pnode;
        pn->_Parent = wherenode;
        pn->_Color = root->_Color;
        if (((TreeNode*)newroot)->_Isnil)
            newroot = pnode;
        try
        {
            pn->_Left = std_Tree_Copy_nodes(self, root->_Left, pnode, movefl);
            pn->_Right = std_Tree_Copy_nodes(self, root->_Right, pnode, movefl);
        }
        catch (...)
        {
            std_Tree_Erase(self, newroot);
            throw;
        }
    }
    return newroot;
}
}   // namespace f4m_141483160

// @f4 0x1414831f0
// std::_Tree<std::_Tmap_traits<Json::Value::CZString,Json::Value,std::less<Json::Value::CZString>,std::allocator<std::pair<Json::Value::CZString const ,Json::Value> >,0> >::_Copy_or_move<std::integral_c   xtree:1949
namespace f4m_141483200 {
struct Source { void *value; };
struct Owner { void *slot[4]; Source source; };
struct Handle { Owner *owner; };
void std_Tree_buy_Buynode_2(void *a, Source *source);

void std_Tree_Copy_or_move(void *a, Handle handle)
{
    std_Tree_buy_Buynode_2(a, &handle.owner->source);
}
}   // namespace f4m_141483200

// @f4 0x141483290
// std::_Destroy_range<std::_Wrap_alloc<std::allocator<Json::OurReader::StructuredError> > >   xmemory0:79
namespace f4m_1414832a0 {
extern "C" void op_delete(void* ptr);

struct Element_1414832a0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

extern "C" void std_Destroy_range(uint8_t* self, uint8_t* end)
{
    if (self == end) {
        return;
    }
    uint8_t* p = self + 0x28;
    do {
        if (*reinterpret_cast<uint64_t*>(p) >= 0x10) {
            op_delete(*reinterpret_cast<void**>(p - 0x18));
        }
        *reinterpret_cast<uint64_t*>(p) = 0xF;
        *reinterpret_cast<uint64_t*>(p - 8) = 0;
        *reinterpret_cast<uint8_t*>(p - 0x18) = 0;
        p += 0x30;
    } while (p - 0x28 != end);
}
}   // namespace f4m_1414832a0

// @f4 0x1414832f0
// std::_Destroy_range<std::_Wrap_alloc<std::allocator<Json::OurReader::StructuredError> > >   xmemory0:87
namespace f4m_141483300 {
extern "C" void op_delete(void* ptr);

struct Element_1414832a0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

extern "C" void std_Destroy_range_2(uint8_t* self, uint8_t* end)
{
    if (self == end) {
        return;
    }
    uint8_t* p = self + 0x28;
    do {
        if (*reinterpret_cast<uint64_t*>(p) >= 0x10) {
            op_delete(*reinterpret_cast<void**>(p - 0x18));
        }
        *reinterpret_cast<uint64_t*>(p) = 0xF;
        *reinterpret_cast<uint64_t*>(p - 8) = 0;
        *reinterpret_cast<uint8_t*>(p - 0x18) = 0;
        p += 0x30;
    } while (p - 0x28 != end);
}
}   // namespace f4m_141483300

// @f4 0x141483350
// std::_Destroy_range<std::_Wrap_alloc<std::allocator<Json::Reader::StructuredError> > >   xmemory0:79
namespace f4m_141483360 {
extern "C" void op_delete(void* ptr);

struct Element_1414832a0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

extern "C" void std_Destroy_range_3(uint8_t* self, uint8_t* end)
{
    if (self == end) {
        return;
    }
    uint8_t* p = self + 0x28;
    do {
        if (*reinterpret_cast<uint64_t*>(p) >= 0x10) {
            op_delete(*reinterpret_cast<void**>(p - 0x18));
        }
        *reinterpret_cast<uint64_t*>(p) = 0xF;
        *reinterpret_cast<uint64_t*>(p - 8) = 0;
        *reinterpret_cast<uint8_t*>(p - 0x18) = 0;
        p += 0x30;
    } while (p - 0x28 != end);
}
}   // namespace f4m_141483360

// @f4 0x1414833b0
// std::_Destroy_range<std::_Wrap_alloc<std::allocator<Json::Reader::StructuredError> > >   xmemory0:87
namespace f4m_1414833c0 {
extern "C" void op_delete(void* ptr);

struct Element_1414832a0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

extern "C" void std_Destroy_range_4(uint8_t* self, uint8_t* end)
{
    if (self == end) {
        return;
    }
    uint8_t* p = self + 0x28;
    do {
        if (*reinterpret_cast<uint64_t*>(p) >= 0x10) {
            op_delete(*reinterpret_cast<void**>(p - 0x18));
        }
        *reinterpret_cast<uint64_t*>(p) = 0xF;
        *reinterpret_cast<uint64_t*>(p - 8) = 0;
        *reinterpret_cast<uint8_t*>(p - 0x18) = 0;
        p += 0x30;
    } while (p - 0x28 != end);
}
}   // namespace f4m_1414833c0

// @f4 0x141483410
// std::_Destroy_range<std::_Wrap_alloc<std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >   xmemory0:79
namespace f4m_141483420 {
void FreeDefaultAlignedAllocation(void* memory);

// A std::string-like value with 16-byte inline storage.
struct InlineString {
    ~InlineString() {
        if (capacity >= 16) {
            FreeDefaultAlignedAllocation(storage.pointer);
        }
        capacity = 15;
        size = 0;
        storage.buffer[0] = 0;
    }

    union {
        char buffer[16];
        char* pointer;
    } storage;
    size_t size;
    size_t capacity;
};

// Destroys the strings in [first, last).
void std_Destroy_range_5(InlineString* first, InlineString* last) {
    for (; first != last; ++first) {
        first->~InlineString();
    }
}
}   // namespace f4m_141483420

// @f4 0x141483470
// std::_Destroy_range<std::_Wrap_alloc<std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >   xmemory0:87
namespace f4m_141483480 {
void FreeDefaultAlignedAllocation(void* p);

struct String_141483480
{
    union
    {
        char buf[16];
        char* ptr;
    };
    uint64_t size;          // 0x10
    uint64_t capacity;      // 0x18

    void Tidy()
    {
        if (capacity >= 16)
            FreeDefaultAlignedAllocation(ptr);
        capacity = 15;
        size = 0;
        buf[0] = 0;
    }
};

void std_Destroy_range_6(String_141483480* first, String_141483480* last)
{
    for (; first != last; ++first)
        first->Tidy();
}
}   // namespace f4m_141483480

// @f4 0x1414834d0
// std::_Destroy_range<std::_Wrap_alloc<std::allocator<Json::PathArgument> > >   xmemory0:79
namespace f4m_1414834e0 {
extern "C" void op_delete(void* ptr);

struct Str_1414834e0 {
    void* data;
    uint64_t unk08;
    uint64_t size;
    uint64_t capacity;
};

extern "C" void std_Destroy_range_7(Str_1414834e0* begin, Str_1414834e0* end)
{
    if (begin == end) {
        return;
    }
    do {
        if (begin->capacity >= 0x10) {
            op_delete(begin->data);
        }
        begin->capacity = 0xF;
        begin->size = 0;
        *reinterpret_cast<char*>(begin) = 0;
        begin = reinterpret_cast<Str_1414834e0*>(reinterpret_cast<uint8_t*>(begin) + 0x28);
    } while (begin != end);
}
}   // namespace f4m_1414834e0

// @f4 0x141483530
// std::_Destroy_range<std::_Wrap_alloc<std::allocator<Json::PathArgument> > >   xmemory0:87
namespace f4m_141483540 {
extern "C" void op_delete(void* ptr);

struct Str_1414834e0 {
    void* data;
    uint64_t unk08;
    uint64_t size;
    uint64_t capacity;
};

extern "C" void std_Destroy_range_8(Str_1414834e0* begin, Str_1414834e0* end)
{
    if (begin == end) {
        return;
    }
    do {
        if (begin->capacity >= 0x10) {
            op_delete(begin->data);
        }
        begin->capacity = 0xF;
        begin->size = 0;
        *reinterpret_cast<char*>(begin) = 0;
        begin = reinterpret_cast<Str_1414834e0*>(reinterpret_cast<uint8_t*>(begin) + 0x28);
    } while (begin != end);
}
}   // namespace f4m_141483540

// @f4 0x141483590
// std::_Distance2<std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<Json::Value::CZString const ,Json::Value> > > >,unsigned __int64>   xutility:797
namespace f4m_1414835a0 {
struct Node {
    Node* _Left;
    Node* _Parent;
    Node* _Right;
    unsigned char _Color;
    unsigned char _Isnil;
};

static inline bool IsNil(Node* p) { return p->_Isnil != 0; }

static inline Node* Min(Node* p) {
    while (!IsNil(p->_Left))
        p = p->_Left;
    return p;
}

struct Iter {
    Node* _Ptr;
    Iter& operator++() {
        if (IsNil(_Ptr))
            ; // end() shouldn't be incremented, don't move
        else if (!IsNil(_Ptr->_Right))
            _Ptr = Min(_Ptr->_Right); // smallest of right subtree
        else {
            Node* _Pnode;
            while (!IsNil(_Pnode = _Ptr->_Parent) && _Ptr == _Pnode->_Right)
                _Ptr = _Pnode; // parent while right subtree
            _Ptr = _Pnode; // parent (head if end())
        }
        return *this;
    }
};

// src: PC_PDB_2019 0x1414835a0
void std_Distance2(Iter _First, Iter _Last, unsigned __int64& _Off, int) {
    for (; _First._Ptr != _Last._Ptr; ++_First)
        ++_Off;
}
}   // namespace f4m_1414835a0

// @f4 0x141483610
// std::_Distance<std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<Json::Value::CZString const ,Json::Value> > > >,unsigned __int64>   xutility:830
namespace f4m_141483620 {
namespace Json
{
    class Value
    {
    public:
        class CZString
        {
        public:
            const char* cstr_;
            int index_;
        };
        char data[0x18];
    };
}

typedef std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<const Json::Value::CZString, Json::Value> > > > ObjectIterator;

// src: PC_PDB_2019 0x141483620
template void std::_Distance<ObjectIterator, unsigned __int64>(ObjectIterator _First, ObjectIterator _Last, unsigned __int64& _Off);
}   // namespace f4m_141483620

// @f4 0x141483630
// std::_Equal<std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<Json::Value::CZString const ,Json::Value> > >,std::_Iterator_base0>,std::_Tree_unchecked_const_iterator   xutility:2954
namespace f4m_141483640 {
// Node of the map that backs a JSON object. Only the fields the comparison
// touches are named; the mapped value is passed around by address.
struct JsonMapNode {
    JsonMapNode* left;       // +0x00
    JsonMapNode* parent;     // +0x08
    JsonMapNode* right;      // +0x10
    unsigned char color;     // +0x18
    unsigned char isNil;     // +0x19
    unsigned short pad0;     // +0x1a
    const char* cstr;        // +0x20  key text (null for integer keys)
    union {
        unsigned index;      // +0x28  integer key when cstr is null
        struct {
            unsigned policy : 2;
            unsigned length : 30;
        } bits;
    } storage;
    unsigned pad1;           // +0x2c
    char value[0x40];        // +0x30  mapped value

    unsigned keyLength() const { return storage.bits.length; }
};

struct TreeIter {
    JsonMapNode* ptr;
};

extern "C" int memcmp(__int64, __int64, unsigned __int64);
extern "C" bool Json_Value_op_equals(void*, void*);

static inline void advance(JsonMapNode*& cur)
{
    if (cur->isNil == 0)
    {
        if (cur->right->isNil == 0)
        {
            JsonMapNode* p = cur->right;
            JsonMapNode* n = p->left;
            while (n->isNil == 0)
            {
                p = n;
                n = n->left;
            }
            cur = p;
        }
        else
        {
            JsonMapNode* parent = cur->parent;
            while (parent->isNil == 0 && cur == parent->right)
            {
                cur = parent;
                parent = parent->parent;
            }
            cur = parent;
        }
    }
}

// std::_Equal over the JSON object map's key/value pairs.
// src: PC_PDB_2019 0x141483640
bool std_Equal(TreeIter first1, TreeIter last1, TreeIter first2)
{
    while (first1.ptr != last1.ptr)
    {
        JsonMapNode* node1 = first1.ptr;
        JsonMapNode* node2 = first2.ptr;

        const char* keyText = node1->cstr;
        unsigned otherStorage = node2->storage.index;
        bool keysEqual;
        if (keyText == nullptr)
        {
            keysEqual = (node1->storage.index == otherStorage);
        }
        else
        {
            unsigned length = node1->keyLength();
            if (length != (otherStorage >> 2))
                return false;
            keysEqual = (memcmp((__int64)keyText, (__int64)node2->cstr, (__int64)length) == 0);
        }
        if (!keysEqual)
            return false;
        if (!Json_Value_op_equals(&node1->value, &node2->value))
            return false;

        advance(first1.ptr);
        advance(first2.ptr);
    }
    return true;
}
}   // namespace f4m_141483640

#include "f4_common.h"
#include <stdint.h>
#include <xutility>
#include <yvals.h>

// @f4 0x141487020
// std::allocator_traits<std::allocator<std::_Tree_node<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,void *> > >::destroy<std::basic_string<char,std::char_traits<char>,std::alloca   xmemory0:755
namespace f4m_141487030 {
void FreeDefaultAlignedAllocation(void* apMemory);
struct String
{
	char* pData;
	char pad[8];
	unsigned __int64 uiSize;
	unsigned __int64 uiReserved;
};

void std_allocator_traits_destroy(void* apThis, String* apString)
{
	if (apString->uiReserved >= 0x10)
		FreeDefaultAlignedAllocation(apString->pData);
	apString->uiReserved = 0xf;
	apString->uiSize = 0;
	*reinterpret_cast<char*>(apString) = 0;
}
}   // namespace f4m_141487030

// @f4 0x141487060
// std::allocator_traits<std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >::destroy<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >   xmemory0:755
namespace f4m_141487070 {
void FreeDefaultAlignedAllocation(void* apMemory);
struct String
{
	char* pData;
	char pad[8];
	unsigned __int64 uiSize;
	unsigned __int64 uiReserved;
};

void std_allocator_traits_destroy_2(void* apThis, String* apString)
{
	if (apString->uiReserved >= 0x10)
		FreeDefaultAlignedAllocation(apString->pData);
	apString->uiReserved = 0xf;
	apString->uiSize = 0;
	*reinterpret_cast<char*>(apString) = 0;
}
}   // namespace f4m_141487070

// @f4 0x1414870a0
// std::_Wrap_alloc<std::allocator<Json::OurReader::ErrorInfo> >::destroy<Json::OurReader::ErrorInfo>   xmemory0:907
namespace f4m_1414870b0 {
extern void FreeDefaultAlignedAllocation(void*);

// src: REASONED frees heap-backed string storage and restores the inline empty-string state.
void ClearInlineStringAt18(void*, uintptr_t* fields) {
    if (fields[6] >= 16) {
        FreeDefaultAlignedAllocation(reinterpret_cast<void*>(fields[3]));
    }
    fields[6] = 15;
    fields[5] = 0;
    reinterpret_cast<char*>(fields)[0x18] = 0;
}
}   // namespace f4m_1414870b0

// @f4 0x1414870e0
// std::allocator<Json::OurReader::ErrorInfo>::destroy<Json::OurReader::ErrorInfo>   xmemory0:621
namespace f4m_1414870f0 {
extern void FreeDefaultAlignedAllocation(void*);

// src: REASONED frees heap-backed string storage and restores the inline empty-string state.
void ClearInlineStringAt18_1414870f0(void*, uintptr_t* fields) {
    if (fields[6] >= 16) {
        FreeDefaultAlignedAllocation(reinterpret_cast<void*>(fields[3]));
    }
    fields[6] = 15;
    fields[5] = 0;
    reinterpret_cast<char*>(fields)[0x18] = 0;
}
}   // namespace f4m_1414870f0

// @f4 0x141487120
// std::allocator_traits<std::allocator<Json::OurReader::ErrorInfo> >::destroy<Json::OurReader::ErrorInfo>   xmemory0:755
namespace f4m_141487130 {
extern void FreeDefaultAlignedAllocation(void*);

// src: REASONED frees heap-backed string storage and restores the inline empty-string state.
void ClearInlineStringAt18_141487130(void*, uintptr_t* fields) {
    if (fields[6] >= 16) {
        FreeDefaultAlignedAllocation(reinterpret_cast<void*>(fields[3]));
    }
    fields[6] = 15;
    fields[5] = 0;
    reinterpret_cast<char*>(fields)[0x18] = 0;
}
}   // namespace f4m_141487130

// @f4 0x141487160
// std::_Wrap_alloc<std::allocator<Json::PathArgument> >::destroy<Json::PathArgument>   xmemory0:907
namespace f4m_141487170 {
void FreeDefaultAlignedAllocation(void* apMemory);
struct String
{
	char* pData;
	char pad[8];
	unsigned __int64 uiSize;
	unsigned __int64 uiReserved;
};

void std_Wrap_alloc_destroy(void* apThis, String* apString)
{
	if (apString->uiReserved >= 0x10)
		FreeDefaultAlignedAllocation(apString->pData);
	apString->uiReserved = 0xf;
	apString->uiSize = 0;
	*reinterpret_cast<char*>(apString) = 0;
}
}   // namespace f4m_141487170

// @f4 0x1414871a0
// std::allocator<Json::PathArgument>::destroy<Json::PathArgument>   xmemory0:621
namespace f4m_1414871b0 {
void FreeDefaultAlignedAllocation(void* apMemory);
struct String
{
	char* pData;
	char pad[8];
	unsigned __int64 uiSize;
	unsigned __int64 uiReserved;
};

void std_allocator_destroy(void* apThis, String* apString)
{
	if (apString->uiReserved >= 0x10)
		FreeDefaultAlignedAllocation(apString->pData);
	apString->uiReserved = 0xf;
	apString->uiSize = 0;
	*reinterpret_cast<char*>(apString) = 0;
}
}   // namespace f4m_1414871b0

// @f4 0x1414871e0
// std::allocator_traits<std::allocator<Json::PathArgument> >::destroy<Json::PathArgument>   xmemory0:755
namespace f4m_1414871f0 {
void FreeDefaultAlignedAllocation(void* apMemory);
struct String
{
	char* pData;
	char pad[8];
	unsigned __int64 uiSize;
	unsigned __int64 uiReserved;
};

void std_allocator_traits_destroy_3(void* apThis, String* apString)
{
	if (apString->uiReserved >= 0x10)
		FreeDefaultAlignedAllocation(apString->pData);
	apString->uiReserved = 0xf;
	apString->uiSize = 0;
	*reinterpret_cast<char*>(apString) = 0;
}
}   // namespace f4m_1414871f0

// @f4 0x141487220
// std::equal<std::_Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<Json::Value::CZString const ,Json::Value> > > >,std::_Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<s   xutility:2984
namespace f4m_141487230 {
// std_equal: a sort entry point: passes the range and the (empty) comparison object on to std_Equal. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_141487230 {
};

void std_Equal(void* a_first, void* a_last, Less_141487230 a_pred);

void std_equal(void* a_first, void* a_last, Less_141487230 a_pred)
{
    std_Equal(a_first, a_last, a_pred);
}
}   // namespace f4m_141487230

// @f4 0x1414875b0
// std::_Tree<std::_Tmap_traits<Json::Value::CZString,Json::Value,std::less<Json::Value::CZString>,std::allocator<std::pair<Json::Value::CZString const ,Json::Value> >,0> >::insert<std::pair<Json::Value:   xtree:1157
namespace f4m_1414875c0 {
// The range constructor.  src: traced callee
extern "C" void* std_Tree_buy_Buynode(void* self, void* a4);

// The range filler.  src: traced callee
extern "C" void std_Tree_Insert_hint(void* self, void* a2, void* a3, void* a4, void* a5);

// The owner.  src: reasoned name
struct Owner {
    uint8_t m_pad000[4];
};

// Builds the range and returns the first argument.  src: reasoned name
void* std_Tree_insert(Owner* self, void* a2, void* volatile a3, void* a4)
{
    void* result = std_Tree_buy_Buynode(self, a4);
    std_Tree_Insert_hint(self, a2, a3, (char*)result + 0x20, result);
    return a2;
}
}   // namespace f4m_1414875c0

// @f4 0x141487600
// std::_Tree<std::_Tmap_traits<Json::Value::CZString,Json::Value,std::less<Json::Value::CZString>,std::allocator<std::pair<Json::Value::CZString const ,Json::Value> >,0> >::insert<std::pair<Json::Value:   xtree:1157
namespace f4m_141487610 {
// std::map<Json::Value::CZString, Json::Value>::insert with a hint, jsoncpp's
// value map.  src: PDB 1.10.155
//
// The owning container of the ordered tree.
struct JsonMap;

// One stored key/value pair.  src: PDB 1.10.155 (pair<CZString, Value>)
struct JsonMapPair {
    void* key;    // 0x00, Json::Value::CZString
    void* value;  // 0x08, Json::Value
};

// A node of the red-black tree.  src: PDB 1.10.155 (_Tree_node)
struct TreeNode {
    TreeNode* left;      // 0x00
    TreeNode* parent;    // 0x08
    TreeNode* right;     // 0x10
    char color;          // 0x18
    char isNil;          // 0x19
    char pad[6];         // 0x1a
    JsonMapPair pair;    // 0x20
};

// A tree iterator, one node pointer.  src: PDB 1.10.155 (_Tree_iterator)
struct TreeIterator {
    TreeNode* node;
};

// Allocates a node and copies the value into it.  src: PDB 1.10.155 (_Buynode)
TreeNode* std_Tree_buy_Buynode_2(JsonMap* map, const JsonMapPair* value);

// Links the new node at the hinted position.  src: PDB 1.10.155 (_Insert_hint)
void std_Tree_Insert_hint(JsonMap* map, TreeIterator* result, const TreeNode* where, const JsonMapPair* value, TreeNode* node);

// src: PDB 1.10.155 std::_Tree<std::_Tmap_traits<Json::Value::CZString,Json::Value,...>>::insert
TreeIterator* std_Tree_insert_2(JsonMap* map, TreeIterator* result, TreeIterator where, const JsonMapPair* value)
{
    TreeNode* node = std_Tree_buy_Buynode_2(map, value);
    std_Tree_Insert_hint(map, result, where.node, &node->pair, node);
    return result;
}
}   // namespace f4m_141487610

// @f4 0x141487650
// std::lexicographical_compare<std::_Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<Json::Value::CZString const ,Json::Value> > > >,std::_Tree_const_iterator<std::_Tree_val<std::_T   xutility:3145
namespace f4m_141487660 {
// std_lexicographical_compare: a sort entry point: passes the range and the (empty) comparison object on to std_Lexicographical_compare. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_141487660 {
};

void std_Lexicographical_compare(void* a_first, void* a_last, Less_141487660 a_pred);

void std_lexicographical_compare(void* a_first, void* a_last, Less_141487660 a_pred)
{
    std_Lexicographical_compare(a_first, a_last, a_pred);
}
}   // namespace f4m_141487660

// @f4 0x141487710
// std::_Deque_alloc<0,std::_Deque_base_types<Json::Value *,std::allocator<Json::Value *> > >::_Deque_alloc<0,std::_Deque_base_types<Json::Value *,std::allocator<Json::Value *> > >   deque:877
namespace f4m_141487720 {
void* AllocateDefaultAlignedBytes(uint64_t size);

// The runtime's out-of-memory throw helper.
// src: shared symbol map (__imp_? _Xbad_alloc@std@@YAXXZ)
namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// One link of the list: two pointers.
// src: reasoned name
class Link {
public:
    void* next;  // +0x00
    void* prev;  // +0x08

    Link() : next(NULL), prev(NULL) {}

    // The engine's aligned default allocator.
    // src: shared symbol map
    static void* operator new(size_t size)
    {
        return AllocateDefaultAlignedBytes(size);
    }
};

// The list object.
// src: reasoned name
struct LinkList {
    Link* head;  // +0x00
    void* first;   // +0x08
    void* second;  // +0x10
    void* third;   // +0x18
    void* fourth;  // +0x20
};

// Creates the sentinel link and points it back at the list.
// src: reasoned name
LinkList* InitLinkList(LinkList* self)
{
    self->head = NULL;
    self->first = NULL;
    self->second = NULL;
    self->third = NULL;
    self->fourth = NULL;
    Link* link = static_cast<Link*>(AllocateDefaultAlignedBytes(sizeof(Link)));
    if (link == NULL)
        std::_Xbad_alloc();
    self->head = link;
    link->next = NULL;
    link->prev = NULL;
    self->head->next = self;
    return self;
}
}   // namespace f4m_141487720

// @f4 0x141487770
// std::_Deque_alloc<0,std::_Deque_base_types<Json::OurReader::ErrorInfo,std::allocator<Json::OurReader::ErrorInfo> > >::_Deque_alloc<0,std::_Deque_base_types<Json::OurReader::ErrorInfo,std::allocator<Js   deque:877
namespace f4m_141487780 {
uint64_t op_new(uint32_t);

uint64_t std_Deque_alloc_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = static_cast<uint64_t>(0);
    const uint64_t callResult1 = op_new(static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x10));
    if (!(callResult1 != 0)) {
        std::_Xbad_alloc();
    }
    *reinterpret_cast<uint64_t*>(arg1) = callResult1;
    *reinterpret_cast<uint64_t*>(callResult1) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(callResult1 + 0x8) = static_cast<uint64_t>(0);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(value10) = arg1;
    return arg1;
}
}   // namespace f4m_141487780

// @f4 0x1414877d0
// std::_Deque_alloc<0,std::_Deque_base_types<Json::Reader::ErrorInfo,std::allocator<Json::Reader::ErrorInfo> > >::_Deque_alloc<0,std::_Deque_base_types<Json::Reader::ErrorInfo,std::allocator<Json::Reade   deque:877
namespace f4m_1414877e0 {
uint64_t op_new(uint32_t);

uint64_t std_Deque_alloc_ctor_2(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = static_cast<uint64_t>(0);
    const uint64_t callResult1 = op_new(static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x10));
    if (!(callResult1 != 0)) {
        std::_Xbad_alloc();
    }
    *reinterpret_cast<uint64_t*>(arg1) = callResult1;
    *reinterpret_cast<uint64_t*>(callResult1) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(callResult1 + 0x8) = static_cast<uint64_t>(0);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(value10) = arg1;
    return arg1;
}
}   // namespace f4m_1414877e0

// @f4 0x141487830
// std::_Deque_const_iterator<std::_Deque_val<std::_Deque_simple_types<Json::Value *> > >::_Deque_const_iterator<std::_Deque_val<std::_Deque_simple_types<Json::Value *> > >
namespace f4m_141487840 {
extern "C" {
    extern void* DAT_142c17858;
    extern void* DAT_142c17860;
}

struct FUN_141487840_Node {
    FUN_141487840_Node* next;
};

struct FUN_141487840_Source {
    FUN_141487840_Node* head;
    uint64_t unk08;
    uint64_t unk10;
};

struct FUN_141487840_Result {
    FUN_141487840_Node* first;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" FUN_141487840_Result* std_Deque_const_iterator_ctor(FUN_141487840_Result* self, FUN_141487840_Source* src)
{
    self->first = nullptr;
    self->unk08 = 0;

    FUN_141487840_Node* node = src->head;
    if (node != nullptr) {
        FUN_141487840_Node* inner = node->next;
        if (inner == nullptr) {
            char lockit[8];
            reinterpret_cast<void(*)(void*, int)>(DAT_142c17858)(lockit, 3);
            reinterpret_cast<void(*)(void*)>(DAT_142c17860)(lockit);
        } else {
            self->first = inner->next;
        }
    }

    self->unk10 = src->unk10;
    return self;
}
}   // namespace f4m_141487840

// @f4 0x141487890
// std::_Deque_const_iterator<std::_Deque_val<std::_Deque_simple_types<Json::Value *> > >::_Deque_const_iterator<std::_Deque_val<std::_Deque_simple_types<Json::Value *> > >   deque:303
namespace f4m_1414878a0 {
namespace std
{
    class __declspec(dllimport) _Lockit
    {
    public:
        explicit _Lockit(int kind);
        ~_Lockit();
    private:
        int _Locktype;
    };
}

struct Container_1414878a0
{
    void* proxy;                    // 0x00
};

struct Iterator_1414878a0
{
    void* proxy;                    // 0x00
    void* nextIter;                 // 0x08
    void* ptr;                      // 0x10

    Iterator_1414878a0* std_Deque_const_iterator_ctor_2(void* node, const Container_1414878a0* container);
};

Iterator_1414878a0* Iterator_1414878a0::std_Deque_const_iterator_ctor_2(void* node, const Container_1414878a0* container)
{
    proxy = 0;
    nextIter = 0;
    if (container == 0)
    {
        std::_Lockit lock(3);
    }
    else
    {
        proxy = container->proxy;
    }
    ptr = node;
    return this;
}
}   // namespace f4m_1414878a0

// @f4 0x141487900
// std::_Deque_const_iterator<std::_Deque_val<std::_Deque_simple_types<Json::OurReader::ErrorInfo> > >::_Deque_const_iterator<std::_Deque_val<std::_Deque_simple_types<Json::OurReader::ErrorInfo> > >
namespace f4m_141487910 {
extern "C" {
    extern void* DAT_142c17858;
    extern void* DAT_142c17860;
}

struct FUN_141487840_Node {
    FUN_141487840_Node* next;
};

struct FUN_141487840_Source {
    FUN_141487840_Node* head;
    uint64_t unk08;
    uint64_t unk10;
};

struct FUN_141487840_Result {
    FUN_141487840_Node* first;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" FUN_141487840_Result* std_Deque_const_iterator_ctor_3(FUN_141487840_Result* self, FUN_141487840_Source* src)
{
    self->first = nullptr;
    self->unk08 = 0;

    FUN_141487840_Node* node = src->head;
    if (node != nullptr) {
        FUN_141487840_Node* inner = node->next;
        if (inner == nullptr) {
            char lockit[8];
            reinterpret_cast<void(*)(void*, int)>(DAT_142c17858)(lockit, 3);
            reinterpret_cast<void(*)(void*)>(DAT_142c17860)(lockit);
        } else {
            self->first = inner->next;
        }
    }

    self->unk10 = src->unk10;
    return self;
}
}   // namespace f4m_141487910

// @f4 0x141487960
// std::_Deque_const_iterator<std::_Deque_val<std::_Deque_simple_types<Json::OurReader::ErrorInfo> > >::_Deque_const_iterator<std::_Deque_val<std::_Deque_simple_types<Json::OurReader::ErrorInfo> > >   deque:303
namespace f4m_141487970 {
// Checked container iterator constructor: adopts the owner's proxy, then stores the element pointer.

struct ContainerProxy;

struct ContainerBase
{
    ContainerProxy* proxy;
};

struct CheckedIterator
{
    ContainerProxy* proxy;
    CheckedIterator* nextIter;
    void* ptr;

    void Adopt(const ContainerBase* parent)
    {
        if (parent == 0) {
            std::_Lockit lock(_LOCK_DEBUG);
        } else {
            proxy = parent->proxy;
        }
    }
};

CheckedIterator* std_Deque_const_iterator_ctor_4(CheckedIterator* self, void* ptr, const ContainerBase* parent)
{
    self->proxy = 0;
    self->nextIter = 0;
    self->Adopt(parent);
    self->ptr = ptr;
    return self;
}
}   // namespace f4m_141487970

// @f4 0x1414879d0
// std::_Deque_const_iterator<std::_Deque_val<std::_Deque_simple_types<Json::Reader::ErrorInfo> > >::_Deque_const_iterator<std::_Deque_val<std::_Deque_simple_types<Json::Reader::ErrorInfo> > >
namespace f4m_1414879e0 {
extern "C" {
    extern void* DAT_142c17858;
    extern void* DAT_142c17860;
}

struct FUN_141487840_Node {
    FUN_141487840_Node* next;
};

struct FUN_141487840_Source {
    FUN_141487840_Node* head;
    uint64_t unk08;
    uint64_t unk10;
};

struct FUN_141487840_Result {
    FUN_141487840_Node* first;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" FUN_141487840_Result* std_Deque_const_iterator_ctor_5(FUN_141487840_Result* self, FUN_141487840_Source* src)
{
    self->first = nullptr;
    self->unk08 = 0;

    FUN_141487840_Node* node = src->head;
    if (node != nullptr) {
        FUN_141487840_Node* inner = node->next;
        if (inner == nullptr) {
            char lockit[8];
            reinterpret_cast<void(*)(void*, int)>(DAT_142c17858)(lockit, 3);
            reinterpret_cast<void(*)(void*)>(DAT_142c17860)(lockit);
        } else {
            self->first = inner->next;
        }
    }

    self->unk10 = src->unk10;
    return self;
}
}   // namespace f4m_1414879e0

// @f4 0x141487a30
// std::_Deque_const_iterator<std::_Deque_val<std::_Deque_simple_types<Json::Reader::ErrorInfo> > >::_Deque_const_iterator<std::_Deque_val<std::_Deque_simple_types<Json::Reader::ErrorInfo> > >   deque:303
namespace f4m_141487a40 {
// Checked container iterator constructor: adopts the owner's proxy, then stores the element pointer.

struct ContainerProxy;

struct ContainerBase_141487a40
{
    ContainerProxy* proxy;
};

struct CheckedIterator_141487a40
{
    ContainerProxy* proxy;
    CheckedIterator_141487a40* nextIter;
    void* ptr;

    void Adopt(const ContainerBase_141487a40* parent)
    {
        if (parent == 0) {
            std::_Lockit lock(_LOCK_DEBUG);
        } else {
            proxy = parent->proxy;
        }
    }
};

CheckedIterator_141487a40* std_Deque_const_iterator_ctor_6(CheckedIterator_141487a40* self, void* ptr, const ContainerBase_141487a40* parent)
{
    self->proxy = 0;
    self->nextIter = 0;
    self->Adopt(parent);
    self->ptr = ptr;
    return self;
}
}   // namespace f4m_141487a40

// @f4 0x141487aa0
// std::_Deque_iterator<std::_Deque_val<std::_Deque_simple_types<Json::Value *> > >::_Deque_iterator<std::_Deque_val<std::_Deque_simple_types<Json::Value *> > >
namespace f4m_141487ab0 {
extern "C" {
    extern void* DAT_142c17858;
    extern void* DAT_142c17860;
}

struct FUN_141487840_Node {
    FUN_141487840_Node* next;
};

struct FUN_141487840_Source {
    FUN_141487840_Node* head;
    uint64_t unk08;
    uint64_t unk10;
};

struct FUN_141487840_Result {
    FUN_141487840_Node* first;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" FUN_141487840_Result* std_Deque_iterator_ctor(FUN_141487840_Result* self, FUN_141487840_Source* src)
{
    self->first = nullptr;
    self->unk08 = 0;

    FUN_141487840_Node* node = src->head;
    if (node != nullptr) {
        FUN_141487840_Node* inner = node->next;
        if (inner == nullptr) {
            char lockit[8];
            reinterpret_cast<void(*)(void*, int)>(DAT_142c17858)(lockit, 3);
            reinterpret_cast<void(*)(void*)>(DAT_142c17860)(lockit);
        } else {
            self->first = inner->next;
        }
    }

    self->unk10 = src->unk10;
    return self;
}
}   // namespace f4m_141487ab0

// @f4 0x141487b00
// std::_Deque_iterator<std::_Deque_val<std::_Deque_simple_types<Json::Value *> > >::_Deque_iterator<std::_Deque_val<std::_Deque_simple_types<Json::Value *> > >   deque:586
namespace f4m_141487b10 {
// Checked container iterator constructor: adopts the owner's proxy, then stores the element pointer.

struct ContainerProxy;

struct ContainerBase_141487b10
{
    ContainerProxy* proxy;
};

struct CheckedIterator_141487b10
{
    ContainerProxy* proxy;
    CheckedIterator_141487b10* nextIter;
    void* ptr;

    void Adopt(const ContainerBase_141487b10* parent)
    {
        if (parent == 0) {
            std::_Lockit lock(_LOCK_DEBUG);
        } else {
            proxy = parent->proxy;
        }
    }
};

CheckedIterator_141487b10* std_Deque_iterator_ctor_2(CheckedIterator_141487b10* self, void* ptr, const ContainerBase_141487b10* parent)
{
    self->proxy = 0;
    self->nextIter = 0;
    self->Adopt(parent);
    self->ptr = ptr;
    return self;
}
}   // namespace f4m_141487b10

// @f4 0x141487b70
// std::_Deque_iterator<std::_Deque_val<std::_Deque_simple_types<Json::OurReader::ErrorInfo> > >::_Deque_iterator<std::_Deque_val<std::_Deque_simple_types<Json::OurReader::ErrorInfo> > >
namespace f4m_141487b80 {
struct IteratorNode
{
    IteratorNode *next;
};

struct IteratorState
{
    IteratorNode *node;
    void *owner;
    void *value;
};

IteratorState *std_Deque_iterator_ctor_3(IteratorState *result, const IteratorState *source)
{
    result->node = 0;
    result->owner = 0;
    if (source->node) {
        if (!source->node->next) {
            std::_Lockit lock(3);
        } else {
            result->node = source->node->next->next;
        }
    }
    result->value = source->value;
    return result;
}
}   // namespace f4m_141487b80

// @f4 0x141487bd0
// std::_Deque_iterator<std::_Deque_val<std::_Deque_simple_types<Json::OurReader::ErrorInfo> > >::_Deque_iterator<std::_Deque_val<std::_Deque_simple_types<Json::OurReader::ErrorInfo> > >   deque:586
namespace f4m_141487be0 {
struct StreamRegistration
{
    void* sharedState;
    void* next;
    void* stream;
};

StreamRegistration* std_Deque_iterator_ctor_4(StreamRegistration* registration, void* stream, const StreamRegistration* source)
{
    registration->sharedState = 0;
    registration->next = 0;
    if (source == 0)
    {
        {
            std::_Lockit lock(_LOCK_DEBUG);
        }
        registration->stream = stream;
    }
    else
    {
        void* sharedState = source->sharedState;
        registration->stream = stream;
        registration->sharedState = sharedState;
    }
    return registration;
}
}   // namespace f4m_141487be0

// @f4 0x141487c40
// std::_Deque_iterator<std::_Deque_val<std::_Deque_simple_types<Json::Reader::ErrorInfo> > >::_Deque_iterator<std::_Deque_val<std::_Deque_simple_types<Json::Reader::ErrorInfo> > >
namespace f4m_141487c50 {
extern "C" {
    extern void* DAT_142c17858;
    extern void* DAT_142c17860;
}

struct FUN_141487840_Node {
    FUN_141487840_Node* next;
};

struct FUN_141487840_Source {
    FUN_141487840_Node* head;
    uint64_t unk08;
    uint64_t unk10;
};

struct FUN_141487840_Result {
    FUN_141487840_Node* first;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" FUN_141487840_Result* std_Deque_iterator_ctor_5(FUN_141487840_Result* self, FUN_141487840_Source* src)
{
    self->first = nullptr;
    self->unk08 = 0;

    FUN_141487840_Node* node = src->head;
    if (node != nullptr) {
        FUN_141487840_Node* inner = node->next;
        if (inner == nullptr) {
            char lockit[8];
            reinterpret_cast<void(*)(void*, int)>(DAT_142c17858)(lockit, 3);
            reinterpret_cast<void(*)(void*)>(DAT_142c17860)(lockit);
        } else {
            self->first = inner->next;
        }
    }

    self->unk10 = src->unk10;
    return self;
}
}   // namespace f4m_141487c50

// @f4 0x141487ca0
// std::_Deque_iterator<std::_Deque_val<std::_Deque_simple_types<Json::Reader::ErrorInfo> > >::_Deque_iterator<std::_Deque_val<std::_Deque_simple_types<Json::Reader::ErrorInfo> > >   deque:586
namespace f4m_141487cb0 {
// Checked container iterator constructor: adopts the owner's proxy, then stores the element pointer.

struct ContainerProxy;

struct ContainerBase_141487cb0
{
    ContainerProxy* proxy;
};

struct CheckedIterator_141487cb0
{
    ContainerProxy* proxy;
    CheckedIterator_141487cb0* nextIter;
    void* ptr;

    void Adopt(const ContainerBase_141487cb0* parent)
    {
        if (parent == 0) {
            std::_Lockit lock(_LOCK_DEBUG);
        } else {
            proxy = parent->proxy;
        }
    }
};

CheckedIterator_141487cb0* std_Deque_iterator_ctor_6(CheckedIterator_141487cb0* self, void* ptr, const ContainerBase_141487cb0* parent)
{
    self->proxy = 0;
    self->nextIter = 0;
    self->Adopt(parent);
    self->ptr = ptr;
    return self;
}
}   // namespace f4m_141487cb0

// @f4 0x141487d80
// std::_Tree<std::_Tmap_traits<Json::Value::CZString,Json::Value,std::less<Json::Value::CZString>,std::allocator<std::pair<Json::Value::CZString const ,Json::Value> >,0> >::_Tree<std::_Tmap_traits<Json:   xtree:1071
namespace f4m_141487d90 {
void* std_Tree_alloc_Buyheadnode(void*);

void* std_Tree_ctor(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_141487d90

// @f4 0x141487e00
// std::_Tree<std::_Tset_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::b   xtree:1071
namespace f4m_141487e10 {
void* std_Tree_alloc_Buyheadnode_2(void*);

void* std_Tree_ctor_2(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode_2(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_141487e10

// @f4 0x141487e30
// std::_Tree_alloc<0,std::_Tree_base_types<std::pair<Json::Value::CZString const ,Json::Value>,std::allocator<std::pair<Json::Value::CZString const ,Json::Value> > > >::_Tree_alloc<0,std::_Tree_base_typ   xtree:776
namespace f4m_141487e40 {
void* std_Tree_alloc_Buyheadnode(void*);

void* std_Tree_alloc_ctor(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_141487e40

// @f4 0x141487e60
// std::_Tree_alloc<0,std::_Tree_base_types<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >:   xtree:776
namespace f4m_141487e70 {
void* std_Tree_alloc_Buyheadnode_2(void*);

void* std_Tree_alloc_ctor_2(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode_2(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_141487e70

// @f4 0x141487e90
// std::_Tree_buy<std::pair<Json::Value::CZString const ,Json::Value>,std::allocator<std::pair<Json::Value::CZString const ,Json::Value> > >::_Tree_buy<std::pair<Json::Value::CZString const ,Json::Value>   xtree:893
namespace f4m_141487ea0 {
void* std_Tree_alloc_Buyheadnode(void*);

void* std_Tree_buy_ctor(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_141487ea0

// @f4 0x141487ec0
// std::_Tree_buy<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >::_Tree_buy<std::basic_string   xtree:893
namespace f4m_141487ed0 {
void* std_Tree_alloc_Buyheadnode_2(void*);

void* std_Tree_buy_ctor_2(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode_2(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_141487ed0

// @f4 0x141487ef0
// std::_Tree_comp<0,std::_Tmap_traits<Json::Value::CZString,Json::Value,std::less<Json::Value::CZString>,std::allocator<std::pair<Json::Value::CZString const ,Json::Value> >,0> >::_Tree_comp<0,std::_Tma   xtree:1007
namespace f4m_141487f00 {
void* std_Tree_alloc_Buyheadnode(void*);

void* std_Tree_comp_ctor(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_141487f00

// @f4 0x141487f20
// std::_Tree_comp<0,std::_Tset_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator   xtree:1007
namespace f4m_141487f30 {
void* std_Tree_alloc_Buyheadnode_2(void*);

void* std_Tree_comp_ctor_2(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode_2(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_141487f30

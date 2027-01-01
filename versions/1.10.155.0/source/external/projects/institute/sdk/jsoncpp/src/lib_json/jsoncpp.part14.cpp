#include "f4_common.h"
#include <vector>
#include <stdexcept>
#include <cstdint>

// @f4 0x14148e020
// std::_Tree<std::_Tmap_traits<Json::Value::CZString,Json::Value,std::less<Json::Value::CZString>,std::allocator<std::pair<Json::Value::CZString const ,Json::Value> >,0> >::_Lrotate   xtree:2113
namespace f4m_14148e030 {
struct Node_14025d170 {
    Node_14025d170* left;
    Node_14025d170* parent;
    Node_14025d170* right;
    uint8_t unk18;
    uint8_t color;
};

struct Tree_14025d170 {
    Node_14025d170* root;
};

extern "C" void std_Tree_Lrotate(Tree_14025d170* self, Node_14025d170* node)
{
    Node_14025d170* successor = node->right;
    node->right = successor->left;
    Node_14025d170* child = successor->left;
    if (child->color == 0) {
        child->parent = node;
    }
    successor->parent = node->parent;
    Node_14025d170* root = self->root;
    if (node == root->parent) {
        root->parent = successor;
        successor->left = node;
        node->parent = successor;
        return;
    }
    Node_14025d170* parent = node->parent;
    if (node == parent->left) {
        parent->left = successor;
        successor->left = node;
        node->parent = successor;
        return;
    }
    parent->right = successor;
    successor->left = node;
    node->parent = successor;
}
}   // namespace f4m_14148e030

// @f4 0x14148e080
// std::_Tree<std::_Tset_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::b   xtree:2113
namespace f4m_14148e090 {
struct MapTreeNode14148e090 {
    MapTreeNode14148e090* left;
    MapTreeNode14148e090* parent;
    MapTreeNode14148e090* right;
    char color;
    char isNil;
};

struct MapTree14148e090 {
    MapTreeNode14148e090* head;
};

// Red-black tree left rotation about the given node (std::_Tree::_Lrotate shape).
void std_Tree_Lrotate_2(MapTree14148e090* tree, MapTreeNode14148e090* where)
{
    MapTreeNode14148e090* pivot = where->right;
    where->right = pivot->left;
    if (!pivot->left->isNil)
        pivot->left->parent = where;
    pivot->parent = where->parent;
    if (where == tree->head->parent)
        tree->head->parent = pivot;
    else if (where == where->parent->left)
        where->parent->left = pivot;
    else
        where->parent->right = pivot;
    pivot->left = where;
    where->parent = pivot;
}
}   // namespace f4m_14148e090

// @f4 0x14148e8e0
// std::vector<Json::PathArgument const *,std::allocator<Json::PathArgument const *> >::_Reserve   vector:1525
namespace f4m_14148e8f0 {
// Pointer vector: make room for count more elements (std::vector::_Reserve pattern), growing by half.

void std_vector_Reallocate(std::vector<void*>* vec, unsigned __int64 newCapacity);

void std_vector_Reserve(std::vector<void*>* vec, unsigned __int64 count)
{
    if ((unsigned __int64)(vec->_Myend - vec->_Mylast) < count)
    {
        if (vec->max_size() - vec->size() < count)
            std::_Xlength_error("vector<T> too long");
        unsigned __int64 needed = vec->size() + count;
        unsigned __int64 cap = vec->capacity();
        cap = vec->max_size() - cap / 2 < cap ? 0 : cap + cap / 2;
        if (cap < needed)
            cap = needed;
        std_vector_Reallocate(vec, cap);
    }
}
}   // namespace f4m_14148e8f0

// @f4 0x14148e970
// std::vector<Json::OurReader::StructuredError,std::allocator<Json::OurReader::StructuredError> >::_Reserve   vector:1525
namespace f4m_14148e980 {
// std::vector<Json::OurReader::StructuredError>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct Json_OurReader_StructuredError_Vector {
    // Json::OurReader::StructuredError: 48 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[48];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // std::vector::_Grow_to  // src: modding community (Buffout 4 PDB)
    size_t std_vector_Grow_to(size_t count) const;
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void std_vector_Reallocate_2(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void Json_OurReader_StructuredError_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate_2(std_vector_Grow_to(size() + count));
    }
}
}   // namespace f4m_14148e980

// @f4 0x14148ea10
// std::vector<Json::Reader::StructuredError,std::allocator<Json::Reader::StructuredError> >::_Reserve   vector:1525
namespace f4m_14148ea20 {
// std::vector<Json::Reader::StructuredError>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct Json_Reader_StructuredError_Vector {
    // Json::Reader::StructuredError: 48 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[48];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // std::vector::_Grow_to  // src: modding community (Buffout 4 PDB)
    size_t std_vector_Grow_to_2(size_t count) const;
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void std_vector_Reallocate_3(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void Json_Reader_StructuredError_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate_3(std_vector_Grow_to_2(size() + count));
    }
}
}   // namespace f4m_14148ea20

// @f4 0x14148eab0
// std::vector<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >::_Reserve   vector:1525
namespace f4m_14148eac0 {
extern "C" void std_vector_Reallocate_4(void* vec, uint64_t newCap);

struct _14148eac0_Elem { uint8_t bytes[32]; };

struct _VectorBuffer_14148eac0 {
    _14148eac0_Elem* first;
    _14148eac0_Elem* last;
    _14148eac0_Elem* end;

    void ReserveCapacity_14148eac0(uint64_t count);
};

// Ensures vector buffer has space for at least count additional elements.
// src: reasoned name
void _VectorBuffer_14148eac0::ReserveCapacity_14148eac0(uint64_t count) {
    if ((uint64_t)(end - last) < count) {
        if (0x7ffffffffffffffULL - (uint64_t)(last - first) < count) {
            std::_Xlength_error("vector<T> too long");
        }
        uint64_t needed = (uint64_t)(last - first) + count;
        uint64_t cap = (uint64_t)(end - first);
        if (0x7ffffffffffffffULL - (cap >> 1) < cap) {
            cap = 0;
        } else {
            cap = cap + (cap >> 1);
        }
        if (cap < needed) {
            cap = needed;
        }
        std_vector_Reallocate_4(this, cap);
    }
}
}   // namespace f4m_14148eac0

// @f4 0x14148eb40
// std::vector<Json::PathArgument,std::allocator<Json::PathArgument> >::_Reserve   vector:1525
namespace f4m_14148eb50 {
// std::vector<Json::PathArgument>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct Json_PathArgument_Vector {
    // Json::PathArgument: 40 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[40];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // std::vector::_Grow_to  // src: modding community (Buffout 4 PDB)
    size_t std_vector_Grow_to_3(size_t count) const;
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void std_vector_Reallocate_5(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void Json_PathArgument_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate_5(std_vector_Grow_to_3(size() + count));
    }
}
}   // namespace f4m_14148eb50

// @f4 0x14148ec40
// std::_Tree<std::_Tmap_traits<Json::Value::CZString,Json::Value,std::less<Json::Value::CZString>,std::allocator<std::pair<Json::Value::CZString const ,Json::Value> >,0> >::_Rrotate   xtree:2143
namespace f4m_14148ec50 {
struct Node
{
    Node* unknown000;
    Node* unknown008;
    Node* unknown010;
    uint8_t unknown018[1];
    uint8_t unknown019;
};

struct List
{
    Node* unknown000;
};

void std_Tree_Rrotate(List* list, Node* entry)
{
    Node* node = entry->unknown000;
    entry->unknown000 = node->unknown010;
    if (node->unknown010->unknown019 == 0)
        node->unknown010->unknown008 = entry;
    node->unknown008 = entry->unknown008;
    Node* head = list->unknown000;
    if (entry == head->unknown008)
    {
        head->unknown008 = node;
        node->unknown010 = entry;
        entry->unknown008 = node;
        return;
    }
    if (entry == entry->unknown008->unknown010)
    {
        entry->unknown008->unknown010 = node;
        node->unknown010 = entry;
        entry->unknown008 = node;
        return;
    }
    entry->unknown008->unknown000 = node;
    node->unknown010 = entry;
    entry->unknown008 = node;
}
}   // namespace f4m_14148ec50

// @f4 0x14148eca0
// std::_Tree<std::_Tset_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::b   xtree:2143
namespace f4m_14148ecb0 {
struct Node
{
    Node* unknown000;
    Node* unknown008;
    Node* unknown010;
    uint8_t unknown018[1];
    uint8_t unknown019;
};

struct List
{
    Node* unknown000;
};

void std_Tree_Rrotate_2(List* list, Node* entry)
{
    Node* node = entry->unknown000;
    entry->unknown000 = node->unknown010;
    if (node->unknown010->unknown019 == 0)
        node->unknown010->unknown008 = entry;
    node->unknown008 = entry->unknown008;
    Node* head = list->unknown000;
    if (entry == head->unknown008)
    {
        head->unknown008 = node;
        node->unknown010 = entry;
        entry->unknown008 = node;
        return;
    }
    if (entry == entry->unknown008->unknown010)
    {
        entry->unknown008->unknown010 = node;
        node->unknown010 = entry;
        entry->unknown008 = node;
        return;
    }
    entry->unknown008->unknown000 = node;
    node->unknown010 = entry;
    entry->unknown008 = node;
}
}   // namespace f4m_14148ecb0

// @f4 0x14148ed00
// std::_Deque_const_iterator<std::_Deque_val<std::_Deque_simple_types<Json::Value *> > >::_Setcont   deque:531
namespace f4m_14148ed10 {
extern "C" __declspec(dllimport) void __stdcall FUN_142c17858(void* lock, int flag);
extern "C" __declspec(dllimport) void __stdcall FUN_142c17860(void* lock);

extern "C" void std_Deque_const_iterator_Setcont(void* self, void* src)
{
    if (src == nullptr) {
        char lock[8];
        FUN_142c17858(lock, 3);
        FUN_142c17860(lock);
        return;
    }
    *reinterpret_cast<uint64_t*>(self) = *reinterpret_cast<uint64_t*>(src);
}
}   // namespace f4m_14148ed10

// @f4 0x14148ed40
// std::_Deque_const_iterator<std::_Deque_val<std::_Deque_simple_types<Json::OurReader::ErrorInfo> > >::_Setcont   deque:531
namespace f4m_14148ed50 {
extern "C" __declspec(dllimport) void __stdcall FUN_142c17858(void* lock, int flag);
extern "C" __declspec(dllimport) void __stdcall FUN_142c17860(void* lock);

extern "C" void std_Deque_const_iterator_Setcont_2(void* self, void* src)
{
    if (src == nullptr) {
        char lock[8];
        FUN_142c17858(lock, 3);
        FUN_142c17860(lock);
        return;
    }
    *reinterpret_cast<uint64_t*>(self) = *reinterpret_cast<uint64_t*>(src);
}
}   // namespace f4m_14148ed50

// @f4 0x14148ed80
// std::_Deque_const_iterator<std::_Deque_val<std::_Deque_simple_types<Json::Reader::ErrorInfo> > >::_Setcont   deque:531
namespace f4m_14148ed90 {
extern "C" __declspec(dllimport) void __stdcall FUN_142c17858(void* lock, int flag);
extern "C" __declspec(dllimport) void __stdcall FUN_142c17860(void* lock);

extern "C" void std_Deque_const_iterator_Setcont_3(void* self, void* src)
{
    if (src == nullptr) {
        char lock[8];
        FUN_142c17858(lock, 3);
        FUN_142c17860(lock);
        return;
    }
    *reinterpret_cast<uint64_t*>(self) = *reinterpret_cast<uint64_t*>(src);
}
}   // namespace f4m_14148ed90

// @f4 0x14148edc0
// std::_Tree<std::_Tmap_traits<Json::Value::CZString,Json::Value,std::less<Json::Value::CZString>,std::allocator<std::pair<Json::Value::CZString const ,Json::Value> >,0> >::_Tidy   xtree:2215
namespace f4m_14148edd0 {
// src: reasoned layout: a list whose head node starts with its first-node pointer
struct Node_14148edd0 {
    Node_14148edd0* next;  // 00
};

struct List_14148edd0 {
    Node_14148edd0* head;  // 00
};

void std_Tree_erase(List_14148edd0* list, void** result, Node_14148edd0* first, Node_14148edd0* last);

// src: reasoned; std_Tree_erase over [head->next, head) into a discarded result (like clear() via erase(begin, end)). Name unknown.
void std_Tree_Tidy(List_14148edd0* list)
{
    void* result;
    std_Tree_erase(list, &result, list->head->next, list->head);
}
}   // namespace f4m_14148edd0

// @f4 0x14148ede0
// std::_Tree<std::_Tset_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::b   xtree:2215
namespace f4m_14148edf0 {
// src: reasoned layout: a list whose head node starts with its first-node pointer
struct Node_14148edf0 {
    Node_14148edf0* next;  // 00
};

struct List_14148edf0 {
    Node_14148edf0* head;  // 00
};

void std_Tree_erase_2(List_14148edf0* list, void** result, Node_14148edf0* first, Node_14148edf0* last);

// src: reasoned; std_Tree_erase_2 over [head->next, head) into a discarded result (a second list type). Name unknown.
void std_Tree_Tidy_2(List_14148edf0* list)
{
    void* result;
    std_Tree_erase_2(list, &result, list->head->next, list->head);
}
}   // namespace f4m_14148edf0

// @f4 0x14148eec0
// std::vector<Json::PathArgument const *,std::allocator<Json::PathArgument const *> >::_Tidy   vector:1535
namespace f4m_14148eed0 {
extern "C" {
    void op_delete(void* param);
}

struct TargetStruct {
    void* ptr_0;
    void* ptr_8;
    void* ptr_10;
};

void std_vector_Tidy(TargetStruct* self) {
    void* sub_ptr = self->ptr_0;
    if (sub_ptr != nullptr) {
        op_delete(sub_ptr);
        self->ptr_0 = nullptr;
        self->ptr_8 = nullptr;
        self->ptr_10 = nullptr;
    }
}
}   // namespace f4m_14148eed0

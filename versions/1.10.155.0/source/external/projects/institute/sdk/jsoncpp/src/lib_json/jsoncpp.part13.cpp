#include "f4_common.h"
#include <cstddef>
#include <map>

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

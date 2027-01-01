#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14148de80
// std::_Tree<std::_Tmap_traits<Json::Value::CZString,Json::Value,std::less<Json::Value::CZString>,std::allocator<std::pair<Json::Value::CZString const ,Json::Value> >,0> >::_Lbound   xtree:2091
namespace f4m_14148de90 {
struct StringKey_14148de90
{
    const char* data;       // 0x00
    uint32_t lengthAndFlags;    // 0x08
};

struct TreeNode_14148de90
{
    TreeNode_14148de90* left;       // 0x00
    TreeNode_14148de90* parent;     // 0x08
    TreeNode_14148de90* right;      // 0x10
    char color;                     // 0x18
    char isNil;                     // 0x19
    char pad1a[6];
    StringKey_14148de90 key;        // 0x20
};

struct Tree_14148de90
{
    TreeNode_14148de90* head;
};

template <class T>
static const T& Min_14148de90(const T& a, const T& b)
{
    return b < a ? b : a;
}

static bool Less_14148de90(const StringKey_14148de90* lhs, const StringKey_14148de90* rhs)
{
    if (!lhs->data)
        return lhs->lengthAndFlags < rhs->lengthAndFlags;
    uint32_t a = lhs->lengthAndFlags >> 2;
    uint32_t b = rhs->lengthAndFlags >> 2;
    int cmp = memcmp(lhs->data, rhs->data, Min_14148de90(a, b));
    if (cmp < 0)
        return true;
    if (cmp > 0)
        return false;
    return a < b;
}

TreeNode_14148de90* std_Tree_Lbound(Tree_14148de90* tree, const StringKey_14148de90* key)
{
    TreeNode_14148de90* result = tree->head;
    TreeNode_14148de90* node = result->parent;
    while (!node->isNil)
    {
        if (Less_14148de90(&node->key, key))
            node = node->right;
        else
        {
            result = node;
            node = node->left;
        }
    }
    return result;
}
}   // namespace f4m_14148de90

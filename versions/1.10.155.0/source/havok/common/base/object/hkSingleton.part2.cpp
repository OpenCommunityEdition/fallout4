#include "f4_common.h"
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x14175b7a0
// hkSingletonInitNode::findByName   hksingleton.cpp:54
namespace f4m_14175b7b0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkString
{
    int strCmp(char const * first, char const * second);
}

struct hkSingletonInitNode
{
    char const * name;
    unsigned char unknown008[0x8];
    hkSingletonInitNode* next;

    hkSingletonInitNode* hkSingletonInitNode_findByName(char const * targetName);
};

hkSingletonInitNode* hkSingletonInitNode::hkSingletonInitNode_findByName(char const * targetName)
{
    hkSingletonInitNode* node = this;
    do
    {
        char const * name = node->name;
        if (name != NULL && hkString::strCmp(targetName, name) == 0)
            return node;
        node = node->next;
    } while (node != NULL);
    return NULL;
}
}   // namespace f4m_14175b7b0

// @f4 0x14175b7f0
// hkStringMap<hkSingletonInitNode const *,hkContainerHeapAllocator>::hkStringMap<hkSingletonInitNode const *,hkContainerHeapAllocator>   hkstringmap.h:48
namespace f4m_14175b800 {
// src: PC_PDB_2019 0x14175b800
// hkStringMap<hkSingletonInitNode const*, hkContainerHeapAllocator>::hkStringMap
// Starts the map empty.

struct hkSingletonInitNode;

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

// The hash table a string map is built on.
template <typename OPS, typename ALLOC>
struct hkCachedHashMap
{
public:
	hkCachedHashMap(OPS a_ops);
};

template <typename KEY, typename ALLOC>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, ALLOC>
{
public:
	hkStringMap();
};

template <typename KEY, typename ALLOC>
hkStringMap<KEY, ALLOC>::hkStringMap()
	: hkCachedHashMap<hkStringMapOperations, ALLOC>(hkStringMapOperations())
{
}

template class hkStringMap<hkSingletonInitNode const*, hkContainerHeapAllocator>;
}   // namespace f4m_14175b800

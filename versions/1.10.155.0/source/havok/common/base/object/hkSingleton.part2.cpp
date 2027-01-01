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

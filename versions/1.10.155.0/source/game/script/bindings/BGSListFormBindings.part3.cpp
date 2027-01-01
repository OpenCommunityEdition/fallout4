#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include <utility>

// @f4 0x1413d3620
// GameScript::`anonymous namespace'::mem_FormList_GetSize   bgslistformbindings.cpp:47
namespace f4m_1413d3630 {
int BGSListForm_QSizeOfArray(void* node);

struct Child_1413d3630 {
    uint64_t unk00;
    uint64_t unk08;
    int value;
};

struct Node_1413d3630 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    Child_1413d3630* child;
};

int GameScript_mem_FormList_GetSize(Node_1413d3630* node, Node_1413d3630* other, Node_1413d3630* target)
{
    int extra;
    if (target->child != 0)
        extra = target->child->value;
    else
        extra = 0;
    return BGSListForm_QSizeOfArray(target) + extra;
}
}   // namespace f4m_1413d3630

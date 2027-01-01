#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <locale.h>
#include <windows.h>
#include <emmintrin.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1416fd4f0
// BSiStateTaggingListenerSingleton::BSiStateTaggingListenerSingleton   bsistatetagginglistenersingleton.cpp:14
namespace f4m_1416fd500 {
// BSiStateTaggingListenerSingleton::BSiStateTaggingListenerSingleton  // src: PDB 1.10.155
// Singleton constructor: when self == -8 (static init sentinel), clears the instance pointer;
// otherwise stores self as the instance. Both paths set the vtable.

struct BSiStateTaggingListenerSingleton {  // src: PDB 1.10.155
    void* vftable;
};

extern "C" unsigned __int64 DAT_145a58608;
extern "C" const unsigned __int8 DAT_142dc1a60[];

BSiStateTaggingListenerSingleton* BSiStateTaggingListenerSingleton_ctor(BSiStateTaggingListenerSingleton* self)
{
    __int64 base = (__int64)self + 8;
    if (base != 0) {
        DAT_145a58608 = (unsigned __int64)(base - 8);
        self->vftable = (void*)DAT_142dc1a60;
        return self;
    }
    DAT_145a58608 = 0;
    self->vftable = (void*)DAT_142dc1a60;
    return self;
}
}   // namespace f4m_1416fd500

// @f4 0x1416fd570
// BSiStateTaggingListenerSingleton::OnStateListenerEnterImpl   bsistatetagginglistenersingleton.cpp:24
namespace f4m_1416fd580 {
struct Node
{
    uint8_t unknown000[0x30];
    Node* next;
};

struct Manager
{
    uint8_t unknown000[0x80];
    Node* target;
};

struct Holder
{
    Manager* manager;
    Node* node;
};

void BShkbAnimationGraph_PushiState(Node* node, uint32_t value, uint32_t index, void* data);

void BSiStateTaggingListenerSingleton_OnStateListenerEnterImpl(void* object, Holder* holder, void* data, uint32_t value, uint32_t index)
{
    Node* node = holder->node;
    uint32_t saved = value;
    if (node == 0)
    {
        node = holder->manager->target;
        if (node == 0)
            return;
    }
    Node* current = node->next;
    if (current == 0)
        return;
    BShkbAnimationGraph_PushiState(current, saved, index, data);
}
}   // namespace f4m_1416fd580

// @f4 0x1416fd5b0
// BSiStateTaggingListenerSingleton::OnStateListenerExitImpl   bsistatetagginglistenersingleton.cpp:34
namespace f4m_1416fd5c0 {
struct Node
{
    uint8_t unknown000[0x30];
    Node* next;
};

struct Manager
{
    uint8_t unknown000[0x80];
    Node* target;
};

struct Holder
{
    Manager* manager;
    Node* node;
};

void BShkbAnimationGraph_PopiState(Node* node, uint32_t value, uint32_t index, void* data);

void BSiStateTaggingListenerSingleton_OnStateListenerExitImpl(void* object, Holder* holder, void* data, uint32_t value, uint32_t index)
{
    Node* node = holder->node;
    uint32_t saved = value;
    if (node == 0)
    {
        node = holder->manager->target;
        if (node == 0)
            return;
    }
    Node* current = node->next;
    if (current == 0)
        return;
    BShkbAnimationGraph_PopiState(current, saved, index, data);
}
}   // namespace f4m_1416fd5c0

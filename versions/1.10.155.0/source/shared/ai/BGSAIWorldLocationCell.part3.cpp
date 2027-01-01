#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include "TESForm.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <float.h>

// @f4 0x140007540
// BGSAIWorldLocationInteriorCell::Allocate   bgsaiworldlocationcell.cpp:40
namespace f4m_140007540 {
// Node produced by the shared provider and filled in with the caller's state.
struct Node
{
    void* unk00;
    void* owner;
    NiPoint3 pos;
    NiPoint3 rot;
};

class Provider
{
public:
    virtual void* vf00();
    virtual Node* GetNode();
};

extern Provider* BGSAIWorldLocationInteriorCell_LocFactory;

void TESObjectCELL_DetermineCOCPlacement(void* self, NiPoint3* pos, NiPoint3* rot);

void* BGSAIWorldLocationInteriorCell_Allocate(void* self)
{
    Node* node = BGSAIWorldLocationInteriorCell_LocFactory->GetNode();
    node->owner = self;

    NiPoint3 rot;
    TESObjectCELL_DetermineCOCPlacement(self, &node->pos, &rot);
    return node;
}
}   // namespace f4m_140007540

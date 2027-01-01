#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141ac5ea0
// hkTrackerPadSpuLayoutHandler::getReferences   hktrackerpadspulayouthandler.cpp:17
namespace f4m_141ac5eb0 {
struct HkTrackerTypeTreeNode
{
    int m_type;                              // 0x00
    void* m_nameData;                        // 0x08
    void* m_nameExtra;                       // 0x10
    int m_dimension;                         // 0x18
    int m_unknown1C;                         // 0x1c
    const HkTrackerTypeTreeNode* m_contains; // 0x20
};

void hkTrackerLayoutCalculator_getReferencesRecursive(void* apCalc, void* apBlock, const void* apData, const HkTrackerTypeTreeNode* apType, void* apArray);

// src: PC_PDB_2019 0x141ac5eb0
void hkTrackerPadSpuLayoutHandler_getReferences(void* apThis, void* apBlock, const void* apData, const HkTrackerTypeTreeNode* apType, void* apCalc, void* apArray)
{
    hkTrackerLayoutCalculator_getReferencesRecursive(apCalc, apBlock, apData, apType->m_contains, apArray);
}
}   // namespace f4m_141ac5eb0

// @f4 0x141ac5ec0
// hkTrackerPadSpuLayoutHandler::getSize   hktrackerpadspulayouthandler.cpp:28
namespace f4m_141ac5ed0 {
// Virtual slot 1 of CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>:
// a constant accessor returning 8.
int hkTrackerPadSpuLayoutHandler_getSize()
{
    return 8;
}
}   // namespace f4m_141ac5ed0

// @f4 0x141ac5ed0
// hkPadSpu<void *>::ref   hkbasetypes.h:873
namespace f4m_141ac5ee0 {
// src: PC_PDB_2019 0x141ac5ee0  void*& hkPadSpu<void*>::ref() const
struct hkPadSpu_ref
{
    hkPadSpu_ref();
};

hkPadSpu_ref::hkPadSpu_ref()
{
}
}   // namespace f4m_141ac5ee0

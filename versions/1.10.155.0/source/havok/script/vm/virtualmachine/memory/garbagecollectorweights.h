#pragma once

namespace hkbInternal {

namespace hks {

struct HksGcWeights {
    void initialize();
    int calculateScale();
    int m_removeString;  // 0x0
    int m_finalizeUserdataNoMM;  // 0x4
    int m_finalizeUserdataGcMM;  // 0x8
    int m_cleanCoroutine;  // 0xc
    int m_removeWeak;  // 0x10
    int m_markObject;  // 0x14
    int m_traverseString;  // 0x18
    int m_traverseUserdata;  // 0x1c
    int m_traverseCoroutine;  // 0x20
    int m_traverseWeakTable;  // 0x24
    int m_freeChunk;  // 0x28
    int m_sweepTraverse;  // 0x2c
};

// The names that a script uses for the weights, and the weights in the same order.
extern const char * const hksGcWeightNames[];
extern int HksGcWeights::* const hksGcWeightMembers[];

}  // namespace hks

}  // namespace hkbInternal

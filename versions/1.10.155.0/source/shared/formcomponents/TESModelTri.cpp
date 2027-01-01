#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140161cf0
// TESModelTri::SetModel   tesmodeltri.cpp:28
namespace f4m_140161d00 {
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// class key unknown (no RTTI)
class BSFixedString {
public:
    // BSFixedString::operator<<(char*)  // src: modding community (Buffout 4 PDB)
    void BSFixedString_op_shift_left(char* value);
};

// src: RTTI (class key)
class TESModelTri {
public:
    void SetModel(char* value);

    uint8_t pad00[0x8];
    BSFixedString bSFixedString;
};

// Forwards to the bSFixedString in memory context 98.  src: modding community (Buffout 4 PDB)
void TESModelTri::SetModel(char* value)
{
    MemoryContextScope context(98);
    bSFixedString.BSFixedString_op_shift_left(value);
}
}   // namespace f4m_140161d00

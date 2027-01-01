#pragma once
#include "havok/havokenums.h"

namespace hkbInternal { namespace hks { struct rg_state; }}

namespace hkbInternal {

namespace hks {

struct match_stack {
    unsigned __int64 index;  // 0x0
    hkbInternal::hks::rg_state * repeat;  // 0x8
};

namespace `anonymous-namespace' {

class SafePattern {
public:
    SafePattern(const char *, const unsigned __int64);
    char operator*();
    bool nextCharIs(char);
    void operator++();
    bool isFinished() const;
    bool oneCharLeft() const;
    operator hkbInternal::hks::state_type();
    bool wasUsedCorrectly();
private:
    const char * m_patternCurrent;  // 0x0
    const char * m_patternEnd;  // 0x8
};

}  // namespace `anonymous-namespace'

}  // namespace hks

}  // namespace hkbInternal

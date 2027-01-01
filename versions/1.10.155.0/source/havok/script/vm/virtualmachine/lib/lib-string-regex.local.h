#pragma once
#include "havok/havokenums.h"

namespace hkbInternal { namespace hks { struct rg_state; }}

namespace hkbInternal {

namespace hks {

struct match_stack {
    unsigned __int64 index;  // 0x0
    hkbInternal::hks::rg_state * repeat;  // 0x8
};

namespace {

class SafePattern {
public:
    SafePattern(const char * pattern, const unsigned __int64 length) : m_patternCurrent(pattern), m_patternEnd(pattern + length) {}
    char operator*();
    bool nextCharIs(char);
    void operator++();
    bool isFinished() const;
    bool oneCharLeft() const { return m_patternCurrent + 1 == m_patternEnd; }
    operator hkbInternal::hks::state_type() { return static_cast<hkbInternal::hks::state_type>(static_cast<unsigned char>(*m_patternCurrent)); }
    bool wasUsedCorrectly();
private:
    const char * m_patternCurrent;  // 0x0
    const char * m_patternEnd;  // 0x8
};

}  // namespace

}  // namespace hks

}  // namespace hkbInternal

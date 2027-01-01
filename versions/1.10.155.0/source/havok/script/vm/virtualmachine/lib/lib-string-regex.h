#pragma once
#include "havok/havokenums.h"

namespace hkbInternal { namespace hks { struct rg_state; }}

namespace hkbInternal {

namespace hks {

struct RegexCapture {
    int startp;  // 0x0
    int endp;  // 0x4
};

struct rg_state {
    hkbInternal::hks::state_type op;  // 0x0
    int value;  // 0x4
    unsigned int * r;  // 0x8
    hkbInternal::hks::rg_state * out0;  // 0x10
    hkbInternal::hks::rg_state * out1;  // 0x18
    int num_captures;  // 0x20
};

}  // namespace hks

}  // namespace hkbInternal

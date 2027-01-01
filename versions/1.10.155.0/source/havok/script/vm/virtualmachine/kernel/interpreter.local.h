#pragma once
#include "havok/havokenums.h"

namespace hkbInternal {

namespace hks {

struct OpcodeAdd {
    static float go(float, float);
    static const char * const name;
    static const hkbInternal::hks::Metamethod metamethod;
};

struct OpcodeSub {
    static float go(float, float);
    static const char * const name;
    static const hkbInternal::hks::Metamethod metamethod;
};

struct OpcodeMul {
    static float go(float, float);
    static const char * const name;
    static const hkbInternal::hks::Metamethod metamethod;
};

struct OpcodeDiv {
    static float go(float, float);
    static const char * const name;
    static const hkbInternal::hks::Metamethod metamethod;
};

struct OpcodeMod {
    static float go(float, float);
    static const char * const name;
    static const hkbInternal::hks::Metamethod metamethod;
};

struct OpcodePow {
    static float go(float, float);
    static const char * const name;
    static const hkbInternal::hks::Metamethod metamethod;
};

struct OpcodeUnm {
    static float go(float, float);
    static const char * const name;
    static const hkbInternal::hks::Metamethod metamethod;
};

}  // namespace hks

}  // namespace hkbInternal

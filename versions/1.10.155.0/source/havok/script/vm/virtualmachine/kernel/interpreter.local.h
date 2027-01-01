#pragma once
#include "havok/havokenums.h"

namespace hkbInternal {

namespace hks {

struct OpcodeAdd {
    static float go(float, float);
    static const char * const name;
    static const hkbInternal::hks::Metamethod metamethod = M_ADD;
};

struct OpcodeSub {
    static float go(float, float);
    static const char * const name;
    static const hkbInternal::hks::Metamethod metamethod = M_SUB;
};

struct OpcodeMul {
    static float go(float, float);
    static const char * const name;
    static const hkbInternal::hks::Metamethod metamethod = M_MUL;
};

struct OpcodeDiv {
    static float go(float, float);
    static const char * const name;
    static const hkbInternal::hks::Metamethod metamethod = M_DIV;
};

struct OpcodeMod {
    static float go(float, float);
    static const char * const name;
    static const hkbInternal::hks::Metamethod metamethod = M_MOD;
};

struct OpcodePow {
    static float go(float, float);
    static const char * const name;
    static const hkbInternal::hks::Metamethod metamethod = M_POW;
};

struct OpcodeUnm {
    static float go(float, float);
    static const char * const name;
    static const hkbInternal::hks::Metamethod metamethod = M_UNM;
};

}  // namespace hks

}  // namespace hkbInternal

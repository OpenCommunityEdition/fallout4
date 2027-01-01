#include "havok/common/base/math/qtransform/hkqtransformf.h"

void hkQTransformf::setMul(const hkQTransformf &qt1, const hkQTransformf &qt2) {
    _setMul(qt1, qt2);
}

void hkQTransformf::setMulInverseMul(const hkQTransformf &qt1, const hkQTransformf &qt2) {
    _setMulInverseMul(qt1, qt2);
}

void hkQTransformf::setMulMulInverse(const hkQTransformf &qt1, const hkQTransformf &qt2) {
    _setMulMulInverse(qt1, qt2);
}

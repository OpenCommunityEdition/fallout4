#pragma once

namespace hkCompileError {

template <int N>
struct MX_UNROLL_NOT_IMPLEMENTED_FOR_THIS_VECTOR_LENGTH {
};

}  // namespace hkCompileError

template <int OPERATION, int M, int N>
struct hkMxUnroller {
};

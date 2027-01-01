#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141f7e8a0
// hclOperator::spuSupported   hcloperator.cpp:13
namespace f4m_141f7e8b0 {
// A one-byte result returned through memory.
struct Result_141f7e8b0
{
    Result_141f7e8b0(uint8_t value) : value(value) {}

    uint8_t value;
};

struct Object_141f7e8b0
{
    Result_141f7e8b0 hclOperator_spuSupported();
};

// Always returns 0.
Result_141f7e8b0 Object_141f7e8b0::hclOperator_spuSupported()
{
    return Result_141f7e8b0(0);
}
}   // namespace f4m_141f7e8b0

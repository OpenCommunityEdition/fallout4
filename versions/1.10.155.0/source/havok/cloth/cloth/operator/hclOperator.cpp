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

// @f4 0x141f7e8b0
// hclOperator::spuElfsSupported   hcloperator.cpp:19
namespace f4m_141f7e8c0 {
class hclOperator;

int hclOperator_spuElfsSupported(const hclOperator*)
{
    return 0;
}
}   // namespace f4m_141f7e8c0

// @f4 0x141f7e8c0
// hclOperator::notifyPreExecution   hcloperator.cpp:25
namespace f4m_141f7e8d0 {
class hclOperator;

// src: RTTI (slot 6 of hclOperator's vtable, shared with 33 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void hclOperator_notifyPreExecution(hclOperator* object)
{
}
}   // namespace f4m_141f7e8d0

// @f4 0x141f7e8d0
// hclOperator::_getStepTempMemorySize   hcloperator.cpp:31
namespace f4m_141f7e8e0 {
class hclOperator;

int hclOperator_getStepTempMemorySize(const hclOperator*)
{
    return 0;
}
}   // namespace f4m_141f7e8e0

// @f4 0x141f7e8e0
// hclOperator::_prepareStepTempMemory   hcloperator.cpp:36
namespace f4m_141f7e8f0 {
class hclOperator;

int hclOperator_prepareStepTempMemory(const hclOperator*)
{
    return 0;
}
}   // namespace f4m_141f7e8f0

// @f4 0x141f7e8f0
// hclOperator::_getOperatorTempMemorySize   hcloperator.cpp:41
namespace f4m_141f7e900 {
class hclOperator;

int hclOperator_getOperatorTempMemorySize(const hclOperator*)
{
    return 0;
}
}   // namespace f4m_141f7e900

// @f4 0x141f7e900
// hclOperator::_prepareOperatorTempMemory   hcloperator.cpp:46
namespace f4m_141f7e910 {
class hclOperator;

int hclOperator_prepareOperatorTempMemory(const hclOperator*)
{
    return 0;
}
}   // namespace f4m_141f7e910

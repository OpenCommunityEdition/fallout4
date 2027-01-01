#include "f4_common.h"
#include <xmmintrin.h>
#include "BSSpinLock.h"
#include <cstdint>

// @f4 0x140adc160
// <lambda_41816e3cf5b4b1ecf322eecf32d58851>::operator()   hudtargethealthmodel.cpp:233
namespace f4m_140adc170 {
struct Closure140adc0e0
{
    float operator()() const;
};

struct CachedPercentFloat
{
    float value;
    uint8_t initialized;
    uint8_t pad05[3];
    Closure140adc0e0 evaluator;

    float Get()
    {
        if (!initialized)
        {
            value = evaluator();
            if (!initialized)
                initialized = 1;
        }
        return value;
    }
};

// src: PC_PDB_2019 0x140adc170 (<lambda_41816e3cf5b4b1ecf322eecf32d58851>::operator())
struct ClampedPercentLambda
{
    CachedPercentFloat* cachedValue;

    float operator()() const;
};

// src: PC_PDB_2019 0x140adc170
float ClampedPercentLambda::operator()() const
{
    if (0.0f == cachedValue->Get())
        return 0.0f;
    float result = cachedValue->Get() * 100.0f;
    if (result > 100.0f)
        return 100.0f;
    return result >= 1.0f ? result : 1.0f;
}
}   // namespace f4m_140adc170

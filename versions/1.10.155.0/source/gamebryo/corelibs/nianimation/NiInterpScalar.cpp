#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x141c56c70
// NiInterpScalar::Linear   niinterpscalar.cpp:22
namespace f4m_141c56c80 {
float NiInterpScalar_Linear(float afArg0, float afArg1, float afArg2)
{

	return ((1.0f - afArg0) * afArg1) + (afArg0 * afArg2);
}
}   // namespace f4m_141c56c80

// @f4 0x141c56ca0
// NiInterpScalar::Bezier   niinterpscalar.cpp:28
namespace f4m_141c56cb0 {
float NiInterpScalar_Bezier(float arg1, float arg2, float arg3, float arg4, float arg5)
{
    const float value331 = 2.0f;
    const float value491 = 3.0f;
    const float value631 = 2.0f;
    return ((((((((arg3 + arg5) - ((arg4 - arg2) * value631)) * arg1) + (((arg4 - arg2) * value491) - ((arg3 * value331) + arg5))) * arg1) + arg3) * arg1) + arg2);
}
}   // namespace f4m_141c56cb0

// @f4 0x141c56d20
// NiInterpScalar::TCB   niinterpscalar.cpp:40
namespace f4m_141c56d30 {
float NiInterpScalar_TCB(float arg1, float arg2, float arg3, float arg4, float arg5)
{
    const float value331 = 2.0f;
    const float value491 = 3.0f;
    const float value631 = 2.0f;
    return ((((((((arg3 + arg5) - ((arg4 - arg2) * value631)) * arg1) + (((arg4 - arg2) * value491) - ((arg3 * value331) + arg5))) * arg1) + arg3) * arg1) + arg2);
}
}   // namespace f4m_141c56d30

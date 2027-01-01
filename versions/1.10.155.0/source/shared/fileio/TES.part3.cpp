#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <intrin.h>
#include <Windows.h>
#include "BSSpinLock.h"

// @f4 0x140109b20
// FloatToInt   bsutilities.h:163
namespace f4m_140109b30 {
int FloatToIntTruncate(float value)
{
    return (int)value;
}
}   // namespace f4m_140109b30

// @f4 0x140109b30
// FloatToIntTruncate   bsutilities.h:155
namespace f4m_140109b40 {
int32_t FloatToIntTruncate(float value)
{
    return (int32_t)value;
}
}   // namespace f4m_140109b40

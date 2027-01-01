#include "f4_common.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <float.h>
#include <math.h>

// @f4 0x1406f1e40
// NiPoint3::CloseEnoughXY   nipoint3.h:727
namespace f4m_1406f1e50 {
struct Point2
{
    float x;
    float y;
};

bool NiPoint3_CloseEnoughXY(const Point2* first, const Point2* second, float tolerance)
{
    return fabsf(first->x - second->x) < tolerance && fabsf(first->y - second->y) < tolerance;
}
}   // namespace f4m_1406f1e50

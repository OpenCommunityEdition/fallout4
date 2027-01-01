#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <new>

// @f4 0x1423e5b70
// Scaleform::Render::Text::TextFilter::UpdateShadowOffset   text_filterdesc.h:57
namespace f4m_1423e5b80 {
struct Offset2
{
    float x;
    float y;

    void Set(const float& newX, const float& newY)
    {
        y = newY;
        x = newX;
    }
};

struct OrbitPoint
{
    unsigned char baseState[0x2c];
    Offset2 offset;
    unsigned char animationState[0x10];
    float phase;
    float radius;
};

void Text_TextFilter_UpdateShadowOffset(OrbitPoint* point)
{
    const float x = cosf(point->phase) * point->radius;
    const float y = sinf(point->phase) * point->radius;
    point->offset.Set(x, y);
}
}   // namespace f4m_1423e5b80

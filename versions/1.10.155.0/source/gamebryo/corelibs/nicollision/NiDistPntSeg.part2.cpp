#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x141bff450
// NiSqrDistance::Compute   nidistpntseg.cpp:24
namespace f4m_141bff460 {
struct Point_141bff460
{
    float x, y, z;

    Point_141bff460() {}
    Point_141bff460(float x, float y, float z) : x(x), y(y), z(z) {}
    Point_141bff460 operator-(const Point_141bff460& o) const { return Point_141bff460(x - o.x, y - o.y, z - o.z); }
    Point_141bff460 operator*(float s) const { return Point_141bff460(x * s, y * s, z * s); }
    float Dot(const Point_141bff460& o) const { return x * o.x + y * o.y + z * o.z; }
};

struct Segment_141bff460
{
    Point_141bff460 start;      // 0x00
    Point_141bff460 dir;        // 0x0c
};

float NiSqrDistance_Compute(const Point_141bff460* p, const Segment_141bff460* s, float* t)
{
    Point_141bff460 d = *p - s->start;
    float dot = d.Dot(s->dir);
    *t = dot;
    if (!(dot > 0.0f))
    {
        *t = 0.0f;
    }
    else
    {
        float yy = s->dir.y * s->dir.y;
        float zz = s->dir.z * s->dir.z;
        float xx = s->dir.x * s->dir.x;
        float len2 = xx + yy + zz;
        if (dot >= len2)
        {
            *t = 1.0f;
            d = d - s->dir;
        }
        else
        {
            float u = dot / len2;
            *t = u;
            d = d - s->dir * u;
        }
    }
    return d.Dot(d);
}
}   // namespace f4m_141bff460

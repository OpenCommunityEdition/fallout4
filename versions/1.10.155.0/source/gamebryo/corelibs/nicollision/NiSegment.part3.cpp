#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x141c07650
// NiSegment::GetPoint   nisegment.cpp:22
namespace f4m_141c07660 {
struct Point3 { float x,y,z; };
struct Segment { Point3 origin,direction; Point3 NiSegment_GetPoint(float distance); };
// Evaluates origin plus a scaled direction.
Point3 Segment::NiSegment_GetPoint(float distance) {
 Point3 scaled,point;
 scaled.x=distance*direction.x; scaled.y=distance*direction.y; scaled.z=distance*direction.z;
 point.x=origin.x+scaled.x; point.y=origin.y+scaled.y; point.z=origin.z+scaled.z;
 return point;
}
}   // namespace f4m_141c07660

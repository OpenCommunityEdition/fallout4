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

// @f4 0x141c07740
// NiSegment::LoadBinary   nisegment.cpp:38
namespace f4m_141c07750 {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0xc.  src: reasoned name
struct Owner {
    char unknown000[0xc];
    Member member;

    void NiSegment_LoadBinary(Arg* arg);
};

void NiPoint3_LoadBinary(Owner* owner, Arg* arg);
void NiPoint3_LoadBinary(Member* member, Arg* arg);

// Lets the object and then its member handle the argument.
void Owner::NiSegment_LoadBinary(Arg* arg)
{
    NiPoint3_LoadBinary(this, arg);
    NiPoint3_LoadBinary(&member, arg);
}
}   // namespace f4m_141c07750

// @f4 0x141c07780
// NiSegment::SaveBinary   nisegment.cpp:44
namespace f4m_141c07790 {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0xc.  src: reasoned name
struct Owner {
    char unknown000[0xc];
    Member member;

    void NiSegment_SaveBinary(Arg* arg);
};

void NiPoint3_SaveBinary(Owner* owner, Arg* arg);
void NiPoint3_SaveBinary(Member* member, Arg* arg);

// Lets the object and then its member handle the argument.
void Owner::NiSegment_SaveBinary(Arg* arg)
{
    NiPoint3_SaveBinary(this, arg);
    NiPoint3_SaveBinary(&member, arg);
}
}   // namespace f4m_141c07790

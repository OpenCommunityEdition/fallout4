#pragma once
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"

class NiQuaternion;
namespace NVFlex { struct Quaternion; struct Triangle; }

namespace NVFlex {

struct CollisionObjectInfo {
    unsigned int ng;  // 0x0
    unsigned int ns;  // 0x4
    unsigned int g0;  // 0x8
    unsigned int s0;  // 0xc
    unsigned int idx;  // 0x10
    hknpBodyId bodyId;  // 0x14
    bool keepInCache;  // 0x18
    bool isStatic;  // 0x19
};

struct Triangle {
    Triangle(int _a, int _b, int _c);
    Triangle(int, const NVFlex::Triangle &);
    Triangle(const NVFlex::Triangle & t);
    Triangle(int, const hkGeometry::Triangle &);
    Triangle();
    void sub(unsigned int);
    static const NVFlex::Triangle DUD;
    int a;  // 0x0
    int b;  // 0x4
    int c;  // 0x8
};

struct Quaternion {
    Quaternion(const NiQuaternion & q);
    Quaternion(const NVFlex::Quaternion & q);
    Quaternion(float _x, float _y, float _z, float _w);
    Quaternion();
    float x;  // 0x0
    float y;  // 0x4
    float z;  // 0x8
    float w;  // 0xc
};

}  // namespace NVFlex

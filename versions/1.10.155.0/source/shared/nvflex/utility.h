#pragma once
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#ifdef BETAVERSION
#include "bscore/bstarray.h"
#endif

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
    Triangle(int _a, int _b, int _c) : a(_a), b(_b), c(_c) {}
    Triangle(int, const NVFlex::Triangle &);
    Triangle(const NVFlex::Triangle &t) : a(t.a), b(t.b), c(t.c) {}
    Triangle(int, const hkGeometry::Triangle &);
    Triangle() : a(-1), b(-1), c(-1) {}
    void sub(unsigned int);
    static const NVFlex::Triangle DUD;
    int a;  // 0x0
    int b;  // 0x4
    int c;  // 0x8
};

struct Quaternion {
    Quaternion(const NiQuaternion &q) : x(q.m_fX), y(q.m_fY), z(q.m_fZ), w(q.m_fW) {}
    Quaternion(const NVFlex::Quaternion &q) : x(q.x), y(q.y), z(q.z), w(q.w) {}
    Quaternion(float _x, float _y, float _z, float _w) : x(_x), y(_y), z(_z), w(_w) {}
    Quaternion() : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}
    float x;  // 0x0
    float y;  // 0x4
    float z;  // 0x8
    float w;  // 0xc
};

inline Quaternion operator+(const Quaternion &a, const Quaternion &b) { return Quaternion(a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w); }
inline Quaternion operator-(const Quaternion &a, const Quaternion &b) { return Quaternion(a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w); }
inline Quaternion operator*(const Quaternion &q, float s) { return Quaternion(q.x * s, q.y * s, q.z * s, q.w * s); }

}  // namespace NVFlex

#ifdef BETAVERSION
class BSTArrayHeapAllocator;
class NiColorA;
class NiPoint3;
class hkAabb;
struct hkAabb16;

namespace NVFlex {

struct FlexDebugDraw {
    FlexDebugDraw(float duration);
    void flush();
    void drawBounds(const NiPoint3 &l, const NiPoint3 &u, const NiColorA &color);
    void drawHkAabb(const hkAabb &b, const NiColorA &color);
    void drawHkAabb16(const hkAabb16 &b16, const NiColorA &color);
    void drawTriangle(const NiPoint3 &a, const NiPoint3 &b, const NiPoint3 &c, const NiColorA &color);
    BSTArray<NiPoint3> vertices;
    BSTArray<NiColorA> colors;
    BSTArray<unsigned short> indices;
    float drawTime;
};

}  // namespace NVFlex
#endif

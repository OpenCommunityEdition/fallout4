#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include <cmath>

// @f4 0x141bb7b90
// NiBillboardNode::UpdateWorldBound   nibillboardnode.cpp:227
namespace f4m_141bb7ba0 {
// src: PC_PDB_2019 0x141bb7ba0
class NiPoint3
{
public:
    float x, y, z;

    NiPoint3 operator-(const NiPoint3& rhs) const
    {
        NiPoint3 result(*this);
        result.x -= rhs.x;
        result.y -= rhs.y;
        result.z -= rhs.z;
        return result;
    }

    float Length() const { return sqrtf(x * x + y * y + z * z); }

    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};
class NiBound
{
public:
    NiPoint3 center;
    float fRadius;
    void Set(const NiPoint3& pos, float radius)
    {
        center = pos;
        fRadius = radius;
    }
};
class NiTransform
{
public:
    float rotate[3][4];
    NiPoint3 translate;
    float scale;
};
class NiAVObject
{
public:
    virtual void UpdateWorldBound();
    unsigned char beforeWorld[0x68];
    NiTransform world;
    NiBound worldBound;
    unsigned char remaining[0x60];
};
template<class T> class NiPointer { T* ptr; };
template<class T> class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();
    T* data;
    unsigned short capacity, freeIndex, size, growth;
};
class NiNode : public NiAVObject
{
protected:
    NiTObjectArray<NiPointer<NiAVObject> > children;
    unsigned char tail[8];
};
template<class T, class Owner> class NiTFlags { T bits; };
class NiBillboardNode : public NiNode
{
public:
    virtual void UpdateWorldBound();
    NiTFlags<unsigned short, NiBillboardNode> m_uFlags;
    unsigned char tail[14];
};
static_assert(sizeof(NiBillboardNode) == 0x150, "NiBillboardNode layout");

void NiBillboardNode::UpdateWorldBound()
{
    if (children.size)
    {
        float distance = (worldBound.center - world.translate).Length();
        worldBound.Set(world.translate, worldBound.fRadius + distance);
    }
}
}   // namespace f4m_141bb7ba0

// @f4 0x141bb8ad0
// NiBillboardNode::RotateToCenter   nibillboardnode.cpp:27
namespace f4m_141bb8ae0 {
struct NiPoint3 {
  float x, y, z;

  NiPoint3() {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &p) const {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  NiPoint3 operator*(float f) const { return NiPoint3(x * f, y * f, z * f); }
  float squaredLength() const { return x * x + y * y + z * z; }
  float dot(const NiPoint3 &p) const {
    float sum = y * p.y;
    sum += x * p.x;
    return sum + z * p.z;
  }
  void normalize() {
    float length = sqrtf(squaredLength());
    if (length > 1e-6f) {
      float scale = 1.0f / length;
      x *= scale;
      y *= scale;
      z *= scale;
    } else
      *this = NiPoint3(0, 0, 0);
  }
  NiPoint3 NiPoint3_UnitCross(const NiPoint3 &) const;
};

struct NiMatrix3 {
  __declspec(align(16)) float entry[3][4];
  void NiMatrix3_MakeRotation(float angle, float x, float y, float z);
  NiPoint3 transform(const NiPoint3 &p) const {
    return NiPoint3(p.x * entry[0][0] + p.y * entry[1][0] + p.z * entry[2][0],
                    p.x * entry[0][1] + p.y * entry[1][1] + p.z * entry[2][1],
                    p.x * entry[0][2] + p.y * entry[1][2] + p.z * entry[2][2]);
  }
};

struct CameraPose {
  char sceneObject[0x70];
  struct Axis {
    NiPoint3 value;
    float alignment;
  } axes[3];
  NiPoint3 position;
  NiPoint3 getAxis(int i) const { return axes[i].value; }
};

struct NiBillboardNode {
  bool NiBillboardNode_RotateToCenter(const CameraPose &camera, const NiPoint3 &position,
                     NiPoint3 &direction, NiPoint3 &up, NiPoint3 &right) const;
};

bool NiBillboardNode::NiBillboardNode_RotateToCenter(const CameraPose &camera,
                                    const NiPoint3 &position,
                                    NiPoint3 &direction, NiPoint3 &up,
                                    NiPoint3 &right) const {
  NiPoint3 line = camera.position - position;
  if (line.squaredLength() < 0.001f)
    return false;
  line.normalize();
  const NiPoint3 facing = line;
  direction = camera.getAxis(0) * -1.0f;
  up = camera.getAxis(1);
  right = camera.getAxis(2);
  float cosine = line.dot(direction);
  if (cosine < 0.999999f) {
    float angle =
        cosine > -1.0f ? (cosine < 1.0f ? acosf(cosine) : 0.0f) : 3.14159265f;
    NiPoint3 axis = line.NiPoint3_UnitCross(direction);
    NiMatrix3 rotation;
    rotation.NiMatrix3_MakeRotation(angle, axis.x, axis.y, axis.z);
    direction = facing;
    up = rotation.transform(up);
    right = rotation.transform(right);
  }
  return true;
}
}   // namespace f4m_141bb8ae0

// @f4 0x142aef3c0
// `dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT''   niquaternion.inl:220
namespace f4m_142aef3d0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float ISQRT_ADDITIVE_CONSTANT_f;

void init_ISQRT_ADDITIVE_CONSTANT()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_f = result;
}
}   // namespace f4m_142aef3d0

// @f4 0x142aef3e0
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142aef3f0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float ISQRT_FACTOR_f;

void init_ISQRT_FACTOR()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_f = result;
}
}   // namespace f4m_142aef3f0

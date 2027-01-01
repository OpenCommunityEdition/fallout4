#include "f4_common.h"
#include "NiObject.h"
#include <math.h>
#include <xmmintrin.h>
#include <cmath>

// @f4 0x141c58cb0
// NiPSysMeshEmitter::IsEqual   nipsysmeshemitter.cpp:702
namespace f4m_141c58cc0 {
// NiPSysMeshEmitter::IsEqual (vtable slot 31): equal when the base emitter
// data matches, both hold equal emitter meshes, and the velocity type,
// emission type and emission axis are the same.
struct NiPSysMeshEmitter
{
	char pad00[0xB8];
	NiObject** meshes;        // +0xB8
	uint16_t meshCapacity;    // +0xC0
	uint16_t meshCount;       // +0xC2
	char padC4[0xE0 - 0xC4];
	uint32_t velocityType;    // +0xE0
	uint32_t emissionType;    // +0xE4
	char padE8[8];
	float axisX;              // +0xF0
	float axisY;              // +0xF4
	float axisZ;              // +0xF8
};

bool NiPSysEmitter_IsEqual(NiPSysMeshEmitter* self, NiPSysMeshEmitter* other);

bool NiPSysMeshEmitter_IsEqual(NiPSysMeshEmitter* self, NiPSysMeshEmitter* other)
{
	if (!NiPSysEmitter_IsEqual(self, other))
		return false;
	unsigned int count = self->meshCount;
	if (count != other->meshCount)
		return false;
	for (unsigned int i = 0; i < count; ++i) {
		NiObject* mine = self->meshes[i];
		NiObject* theirs = other->meshes[i];
		if (mine) {
			if (!theirs || !mine->IsEqual(theirs))
				return false;
		} else if (theirs)
			return false;
	}
	if (self->velocityType != other->velocityType)
		return false;
	if (self->emissionType != other->emissionType)
		return false;
	if (self->axisX != other->axisX || self->axisY != other->axisY || self->axisZ != other->axisZ)
		return false;
	return true;
}
}   // namespace f4m_141c58cc0

// @f4 0x141c59cd0
// NiPSysMeshEmitter::EmitFromSkinnedVertex   nipsysmeshemitter.cpp:478
namespace f4m_141c59ce0 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

union NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    struct { float x, y, z; };
    __m128 v;
};

class BSGeometry {};
class BSTriShape : public BSGeometry {
public:
    char reserved[0x160];
    unsigned int TriangleCount;
    unsigned short VertexCount;
    char tail[8];
};

namespace BSRandom {
float Float0To1();
}

void GetSkinnedVertex_f(BSTriShape*, int, NiPoint3&, NiPoint3&);

class NiPSysMeshEmitter {
public:
    char reserved[0xe0];
    int m_eInitVelocityType;

protected:
    bool EmitFromSkinnedVertex(BSTriShape* pkGeomEmitter, NiPoint3& kPosition, NiPoint3& kVelocity);
};

// src: PC_PDB_2019 0x141c59ce0
bool NiPSysMeshEmitter::EmitFromSkinnedVertex(BSTriShape* pkGeomEmitter, NiPoint3& kPosition, NiPoint3& kVelocity)
{
    const float fRandom = BSRandom::Float0To1();
    const unsigned int uiCount = pkGeomEmitter->VertexCount - 1;
    const int iVertex = static_cast<int>(static_cast<float>(uiCount) * fRandom);

    NiPoint3 kVertex(NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8);
    NiPoint3 kNormal(NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8);
    GetSkinnedVertex_f(pkGeomEmitter, iVertex, kVertex, kNormal);

    kPosition = kVertex;

    if (m_eInitVelocityType == 0)
    {
        const float fLen = sqrtf(kVelocity.x * kVelocity.x + kVelocity.y * kVelocity.y + kVelocity.z * kVelocity.z);
        const __m128 scaled = _mm_mul_ps(_mm_set1_ps(fLen), kNormal.v);
        kVelocity.y = _mm_cvtss_f32(_mm_shuffle_ps(scaled, scaled, 0x55));
        kVelocity.x = _mm_cvtss_f32(scaled);
        kVelocity.z = _mm_cvtss_f32(_mm_shuffle_ps(scaled, scaled, 0xaa));
    }

    return true;
}
}   // namespace f4m_141c59ce0

// @f4 0x141c5abe0
// `anonymous namespace'::GetSkinnedVertex   nipsysmeshemitter.cpp:430
namespace f4m_141c5abf0 {
struct __declspec(align(16)) Point {
  float x, y, z;
  __m128 vector() const { return _mm_load_ps(&x); }
  Point &operator+=(__m128 p) {
    set(_mm_add_ps(p, vector()));
    return *this;
  }
  void set(__m128 p) { _mm_store_ps(&x, p); }
};
struct Vector {
  __m128 v;
  Vector(__m128 value) : v(value) {}
  operator __m128() const { return v; }
  Vector operator+(const Vector &other) const { return _mm_add_ps(v, other.v); }
  Vector operator*(const Vector &other) const { return _mm_mul_ps(v, other.v); }
  Vector w() const { return _mm_shuffle_ps(v, v, 0xff); }
  Vector rotate(const __m128 *rows) const {
    Vector x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), rows[0]);
    Vector y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), rows[1]);
    Vector z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), rows[2]);
    return x + y + z;
  }
};
struct __declspec(align(16)) TranslationScale {
  float x, y, z, scale;
  __m128 vector() const { return _mm_load_ps(&x); }
};
struct Transform {
  Transform NiTransform_op_times(const Transform &) const;
  __m128 basis[3];
  TranslationScale translateScale;
  Vector apply(Vector p) const {
    Vector translation = translateScale.vector();
    Vector rotated = p.rotate(basis);
    Vector scale = translation.w();
    return rotated * scale + translation;
  }
};

struct BindPose {
  char bound[0x10];
  Transform transform;
};
struct BindData {
  char header[16];
  BindPose *bones;
};
struct Skin {
  char state[0x28];
  Transform **boneTransforms;
  char options[0x10];
  BindData *bind;
};
struct GeometryData {
  char header[0x18];
  unsigned short *vectors;
  unsigned char *weights;
};
extern void *BSPositionData_TagS;
struct Point3 {
  float x, y, z;
};
extern const Point3 NiPoint3_ZERO;
extern float DirectX_PackedVector_XMConvertHalfToFloat(unsigned short);
static inline void readPoint(Point &point, const unsigned short *stream) {

  point.x = DirectX_PackedVector_XMConvertHalfToFloat(stream[0]);
  point.y = DirectX_PackedVector_XMConvertHalfToFloat(stream[1]);
  point.z = DirectX_PackedVector_XMConvertHalfToFloat(stream[2]);
}
struct Geometry {
  char header[0x140];
  Skin *skin;
  char meshData[0x1c];
  unsigned short vertexCount;
  GeometryData *NiObjectNET_GetExtraData(void **);
  void GetSkinnedVertex_f(unsigned, Point &, Point &);
};

void Geometry::GetSkinnedVertex_f(unsigned vertex, Point &position, Point &normal) {
  Skin *instance = skin;
  GeometryData *data = NiObjectNET_GetExtraData(&BSPositionData_TagS);
  if (data && instance) {
    unsigned short *positions = data->vectors;
    unsigned short *normals = positions + 3u * vertexCount;
    unsigned offset = vertex * 3;
    readPoint(position, positions + offset);
    readPoint(normal, normals + offset);
    float weights[4];
    unsigned char indices[4];
    unsigned char *stream = data->weights;
    unsigned base = vertex * 12;
    weights[0] = DirectX_PackedVector_XMConvertHalfToFloat(
        *reinterpret_cast<const unsigned short *>(stream + (vertex * 12)));
    weights[1] = DirectX_PackedVector_XMConvertHalfToFloat(
        *reinterpret_cast<const unsigned short *>(stream + (vertex * 12 + 2)));
    weights[2] = DirectX_PackedVector_XMConvertHalfToFloat(
        *reinterpret_cast<const unsigned short *>(stream + (vertex * 12 + 4)));

    indices[0] = stream[base + 8];
    indices[1] = stream[base + 9];
    indices[2] = stream[base + 10];
    indices[3] = stream[base + 11];
    weights[3] = 1.0f - (weights[0] + weights[1] + weights[2]);
    Point result = {NiPoint3_ZERO.x, NiPoint3_ZERO.y, NiPoint3_ZERO.z};

    for (unsigned i = 0; i < 4; ++i) {
      float weight = weights[i];
      if (weight == 0)
        break;
      unsigned index = indices[i];
      Transform *bone = instance->boneTransforms[index];
      if (bone) {
        Transform transform =
            bone->NiTransform_op_times(instance->bind->bones[index].transform);
        __m128 weighted =
            _mm_mul_ps(transform.apply(position.vector()), _mm_set1_ps(weight));
        result += weighted;
      }
    }
    position.set(result.vector());
  }
}
}   // namespace f4m_141c5abf0

// @f4 0x142af2410
// `dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT''   niquaternion.inl:220
namespace f4m_142af2420 {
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
}   // namespace f4m_142af2420

// @f4 0x142af2430
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142af2440 {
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
}   // namespace f4m_142af2440

#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1414dad40
// hknpBody::getBodyToMotionTransform   hknpbody.cpp:107
namespace f4m_1414dad50 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?getBodyToMotionTransform@hknpBody@@QEBAXAEAUhkQTransform@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Dynamics/Body/hknpBody.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
#define hkPackedUnitVector_m_offset hkPackedUnitVector_m_offset_f
struct hkAabb16;
class hkRefCountedProperties;
class hknpBody;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
struct hknpCollisionDispatchType;
struct hknpCollisionFlags;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpShape;
struct hkAabb16
{
	unsigned short m_min[3];
	unsigned short m_key;
	unsigned short m_max[3];
	unsigned short m_key1;
};
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
	explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
	hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
struct hknpBodyQualityId : public hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>
{
	hknpBodyQualityId() {}
	explicit hknpBodyQualityId(int value) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(value) {}
	hknpBodyQualityId(const hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>& handle) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(handle) {}
};
struct hknpCollisionFlags : public hkFlags<void,int>
{
};
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
	hknpMaterialId() {}
	explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
	hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
struct hknpMotionId : public hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>
{
	hknpMotionId() {}
	explicit hknpMotionId(int value) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(value) {}
	hknpMotionId(const hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(handle) {}
};
class hknpBody
{
public:
	enum SpuFlagsEnum {};
	void getBodyToMotionTransform(hkQTransform & transform) const;
	hkTransformf m_transform;
	hknpCollisionFlags m_flags;
	unsigned int m_collisionFilterInfo;
	const hknpShape* m_shape;
	hkAabb16 m_aabb;
	hknpBodyId m_id;
	hknpBodyId m_nextAttachedBodyId;
	hknpMotionId m_motionId;
	unsigned int m_broadPhaseId;
	hknpMaterialId m_materialId;
	hknpBodyQualityId m_qualityId;
	unsigned char m_timAngle;
	unsigned short m_maxTimDistance;
	unsigned short m_maxContactDistance;
	unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
	hkHalf m_radiusOfComCenteredBoundingSphere;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	unsigned char m_shapeSizeDiv16;
	hkPackedUnitVector<4> m_motionToBodyRotation;
	unsigned __int64 m_userData;
};
struct hknpBodyIdBaseDiscriminant
{
};
struct hknpMotionIdBaseDiscriminant
{
};
struct hknpMaterialIdBaseDiscriminant
{
};
struct hknpBodyQualityIdBaseDiscriminant
{
};
void hknpBody::getBodyToMotionTransform(hkQTransform& transform) const
{
    hkQTransform m2b;
    m_motionToBodyRotation.unpackAligned16(&m2b.m_rotation.m_vec);
    m2b.m_translation.set(m_transform.getColumn<0>()(3), m_transform.getColumn<1>()(3), m_transform.getColumn<2>()(3), 0.0f);
    transform._setInverse(m2b);
}
}   // namespace f4m_1414dad50

// @f4 0x1414dae30
// hknpBody::updateMotionToBodyTransform   hknpbody.cpp:54
namespace f4m_1414dae40 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkPackedUnitVector_m_offset hkPackedUnitVector_m_offset_f

struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, struct hknpMotionIdBaseDiscriminant> {};
struct hknpMaterialId : hkHandle<hkUint16, 0xffff, struct hknpMaterialIdBaseDiscriminant> {};
struct hknpBodyQualityId : hkHandle<hkUint8, 0xff, struct hknpBodyQualityIdBaseDiscriminant> {};
struct hknpCollisionFlags : hkFlags<void, int> {};

struct hkAabb16
{
    hkUint16 m_min[4]; // layout guessed: 3 coords plus one extra word each
    hkUint16 m_max[4];
};

class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
};

class hknpBody
{
public:
    enum SpuFlagsEnum {};
    hkTransformf m_transform;
    hknpCollisionFlags m_flags;
    hkUint32 m_collisionFilterInfo;
    const class hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id, m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    hkUint32 m_broadPhaseId;
    hknpMaterialId m_materialId;
    hknpBodyQualityId m_qualityId;
    hkUint8 m_timAngle;
    hkUint16 m_maxTimDistance, m_maxContactDistance;
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    hkFlags<SpuFlagsEnum, hkUint8> m_spuFlags;
    hkUint8 m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;

    void setBodyToMotionTranslation(const hkVector4f&);
    void updateMotionToBodyTransform(const hknpMotion& motion, const hkQuaternionf* cachedBodyOrientation);
};

// src: PC_PDB_2019 0x1414dae40
void hknpBody::updateMotionToBodyTransform(const hknpMotion& motion, const hkQuaternionf* cachedBodyOrientation)
{
    {
        hkVector4f centerOfMassLocal;
        hkVector4f delta;
        delta.setSub(motion.m_centerOfMassAndMassFactor, m_transform.getTranslation());
        centerOfMassLocal._setRotatedInverseDir(m_transform.getRotation(), delta);
        setBodyToMotionTranslation(centerOfMassLocal);
    }

    hkQuaternionf rotation;
    if (cachedBodyOrientation)
        rotation.setInverseMul(*cachedBodyOrientation, motion.m_orientation);
    else
    {
        hkQuaternionf bodyOrientation;
        bodyOrientation.set(m_transform.getRotation());
        rotation.setInverseMul(bodyOrientation, motion.m_orientation);
    }
    m_motionToBodyRotation.pack(rotation.m_vec);
}
}   // namespace f4m_1414dae40

// @f4 0x1414db0a0
// hknpBody::syncStaticMotionToBodyTransform   hknpbody.cpp:98
namespace f4m_1414db0b0 {
#define hkPackedUnitVector_m_offset hkPackedUnitVector_m_offset_f

class hknpShape;

// src: PC_PDB_2019 (class hknpBody, 144 bytes)
class hknpBody
{
public:
    void syncStaticMotionToBodyTransform();
    void setBodyToMotionTranslation(const hkVector4f& translation);

    hkTransformf m_transform;                                  // 00
    hkUint32 m_flags;                                          // 40
    hkUint32 m_collisionFilterInfo;                            // 44
    const hknpShape* m_shape;                                  // 48
    hkUint64 m_aabb[2];                                        // 50
    hkUint32 m_id;                                             // 60
    hkUint32 m_nextAttachedBodyId;                             // 64
    hkUint32 m_motionId;                                       // 68
    hkUint32 m_broadPhaseId;                                   // 6C
    hkUint16 m_materialId;                                     // 70
    hkUint8 m_qualityId;                                       // 72
    hkUint8 m_timAngle;                                        // 73
    hkUint16 m_maxTimDistance;                                 // 74
    hkUint16 m_maxContactDistance;                             // 76
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;       // 78
    hkUint16 m_radiusOfComCenteredBoundingSphere;              // 7C
    hkUint8 m_spuFlags;                                        // 7E
    hkUint8 m_shapeSizeDiv16;                                  // 7F
    hkPackedUnitVector<4> m_motionToBodyRotation;              // 80
    hkUint64 m_userData;                                       // 88
};

// src: PC_PDB_2019 0x1414db0b0
void hknpBody::syncStaticMotionToBodyTransform()
{
    hkQTransformf m2b;
    {
        // Q14: tfm in its own scope gives the game's frame (m2b below tfm, tfm's dead translation store dropped)
        hkQTransformf tfm;
        tfm.set(m_transform);
        m2b._setInverse(tfm);
    }
    m_motionToBodyRotation.pack(m2b.m_rotation.m_vec);
    setBodyToMotionTranslation(m2b.m_translation);
}
}   // namespace f4m_1414db0b0

// @f4 0x1414db320
// hkRefPtr<hkLocalFrame>::operator=   hkrefptr.inl:109
namespace f4m_1414db330 {
struct Object;

struct Object
{
    void* m0; // +0x0
};



struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkRefPtr_op_assign(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    if (apArg1->m0 != 0)
    {
        HkRemoveReference(apArg1->m0);
    }
    apArg1->m0 = apArg2;
}
}   // namespace f4m_1414db330

// @f4 0x1414db3b0
// hkQTransformf::_setInverse   hkqtransformf.inl:166
namespace f4m_1414db3c0 {
// src: PC_PDB_2019 0x1414db3c0

extern const __m128 DAT_143828570;

class hkSimdFloat32
{
public:
    __m128 m_quad;
    __forceinline hkSimdFloat32() {}
    __forceinline hkSimdFloat32(__m128 q) : m_quad(q) {}
    __forceinline hkSimdFloat32 operator*(const hkSimdFloat32& o) const {
        return _mm_mul_ps(m_quad, o.m_quad);
    }
    __forceinline hkSimdFloat32 operator-(const hkSimdFloat32& o) const {
        return _mm_sub_ps(m_quad, o.m_quad);
    }
};

class hkQuaternionf;

class hkVector4f
{
public:
    __m128 m_quad;

    __forceinline hkVector4f() {}
    __forceinline hkVector4f(__m128 q) : m_quad(q) {}

    __forceinline void setMul(const hkVector4f& a, const hkSimdFloat32& r) {
        m_quad = _mm_mul_ps(a.m_quad, r.m_quad);
    }
    __forceinline void addMul(const hkVector4f& a, const hkSimdFloat32& r) {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(r.m_quad, a.m_quad));
    }
    __forceinline void addMul(const hkSimdFloat32& r, const hkVector4f& a) {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, r.m_quad));
    }
    __forceinline hkSimdFloat32 dot3(const hkVector4f& b) const
    {
        __m128 p = _mm_mul_ps(m_quad, b.m_quad);
        __m128 y = _mm_shuffle_ps(p, p, 0x55);
        __m128 x = _mm_shuffle_ps(p, p, 0x00);
        __m128 z = _mm_shuffle_ps(p, p, 0xaa);
        __m128 xy = _mm_add_ps(y, x);
        return _mm_add_ps(xy, z);
    }
    __forceinline void setCross(const hkVector4f& a, const hkVector4f& b)
    {
        __m128 a_shuf = _mm_shuffle_ps(a.m_quad, a.m_quad, 0xc9);
        __m128 b_shuf = _mm_shuffle_ps(b.m_quad, b.m_quad, 0xc9);
        __m128 p1 = _mm_mul_ps(b_shuf, a.m_quad);
        __m128 p2 = _mm_mul_ps(a_shuf, b.m_quad);
        __m128 diff = _mm_sub_ps(p1, p2);
        m_quad = _mm_shuffle_ps(diff, diff, 0xc9);
    }
    __forceinline void setAdd(const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_add_ps(a.m_quad, b.m_quad);
    }
    __forceinline void _setRotatedDir(const hkQuaternionf& quat, const hkVector4f& direction);
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;

    __forceinline const hkVector4f& getImag() const { return m_vec; }
    __forceinline hkSimdFloat32 getRealPart() const {
        return _mm_shuffle_ps(m_vec.m_quad, m_vec.m_quad, 0xff);
    }
    __forceinline void setInverse(const hkQuaternionf& q, __m128i sign) {
        m_vec.m_quad = _mm_xor_ps(_mm_castsi128_ps(_mm_shuffle_epi32(sign, 0x40)), q.m_vec.m_quad);
    }
};

__forceinline void hkVector4f::_setRotatedDir(const hkQuaternionf& quat, const hkVector4f& direction)
{
    const hkVector4f& u = quat.getImag();
    const hkSimdFloat32 s = quat.getRealPart();

    hkVector4f result;
    result.setMul(direction, s * s - DAT_143828570);
    result.addMul(u, u.dot3(direction));

    hkVector4f cross;
    cross.setCross(u, direction);
    result.addMul(cross, s);

    setAdd(result, result);
}

class hkQTransformf
{
public:
    hkQuaternionf m_rotation;    // 0x00 (16 bytes)
    hkVector4f m_translation;    // 0x10 (16 bytes)
    void _setInverse(const hkQTransformf& qt);
};

void hkQTransformf::_setInverse(const hkQTransformf& qt)
{
    __m128i sign = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1);

    m_rotation.setInverse(qt.m_rotation, sign);

    hkVector4f t;
    t._setRotatedDir(m_rotation, qt.m_translation);
    m_translation.m_quad = _mm_xor_ps(t.m_quad, _mm_castsi128_ps(_mm_shuffle_epi32(sign, 0)));
}
}   // namespace f4m_1414db3c0

// @f4 0x1414db540
// hkQTransformf::set   hkqtransformf.inl:47
namespace f4m_1414db550 {
// hkTransformf: 3x4 rotation matrix (48 B) followed by a 16-byte translation vector.
struct hkTransformf {
    float rotation[12];   // +0x00 .. +0x2f
    __m128 translation;   // +0x30
};

// hkQTransformf: quaternion at +0, translation at +0x10.
struct hkQTransformf {
    __m128 m_rotation;    // +0x00
    __m128 m_translation; // +0x10
};

extern void hkQuaternionf_set(hkQTransformf* self, const hkTransformf* otherTransform);

// src: PC_PDB_2019 0x1414db550
void hkQTransformf_set(hkQTransformf* self, const hkTransformf* otherTransform)
{
    hkQuaternionf_set(self, otherTransform);
    self->m_translation = otherTransform->translation;
}
}   // namespace f4m_1414db550

// @f4 0x1414db570
// hkTransformf::set   hktransformf.inl:106
namespace f4m_1414db580 {
struct Vec4_1414db580 {
    float x;
    float y;
    float z;
    float w;
};

struct Object_1414db580 {
    uint8_t unk00[0x30];
    Vec4_1414db580 unk30;   
};

void hkRotationf_set(Object_1414db580* self);

void hkTransformf_set(Object_1414db580* self, void* unused, const Vec4_1414db580* value)
{
    hkRotationf_set(self);
    __m128 v = *(__m128*)value;
    *(__m128*)&self->unk30 = v;
}
}   // namespace f4m_1414db580

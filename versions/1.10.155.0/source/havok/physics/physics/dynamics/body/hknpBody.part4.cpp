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

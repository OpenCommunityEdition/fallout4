#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"

// @f4 0x1418bca00
// hkaPose::syncLocalSpace   hkapose.cpp:156
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1418bca10 {
#define HK_DISABLE_MATH_CONSTRUCTORS


extern const hkQuadFloat32 hkMath_hkSse_floatTwo; // 2.0f in each lane
extern const hkQuadFloat32 DAT_143828570; // 0.5f in each lane

static __forceinline hkQuadFloat32 reciprocal(const hkQuadFloat32& scale)
{
    const hkQuadFloat32 estimate = _mm_rcp_ps(scale);
    const hkQuadFloat32 scaledEstimate = _mm_mul_ps(scale, estimate);
    const hkQuadFloat32 correction = _mm_sub_ps(hkMath_hkSse_floatTwo, scaledEstimate);
    return _mm_mul_ps(estimate, correction);
}

static __forceinline void invertTransform(hkQsTransformf& inverse, const hkQsTransformf& transform)
{
    inverse.m_translation.setRotatedInverseDir(transform.m_rotation, transform.m_translation);
    inverse.m_translation.setNeg<4>(inverse.m_translation);
    inverse.m_rotation.setInverse(transform.m_rotation);
    inverse.m_scale.m_quad = reciprocal(transform.m_scale.m_quad);
    inverse.m_scale.zeroComponent<3>();
}

static __forceinline void rotateDirection(hkVector4f& result, const hkQuaternionf& rotation, const hkVector4f& direction)
{
    const hkSimdFloat32 real = rotation.m_vec.getComponent<3>();
    const hkSimdFloat32 realTerm = real * real - hkSimdFloat32::convert(DAT_143828570);
    hkVector4f rotated;
    rotated.setMul(direction, realTerm);
    const hkSimdFloat32 imaginaryDot = rotation.getImag().dot<3>(direction);
    rotated.addMul(rotation.getImag(), imaginaryDot);
    hkVector4f cross;
    cross.setCross(rotation.getImag(), direction);
    rotated.addMul(cross, real);
    result.setAdd(rotated, rotated);
}

static __forceinline void multiplyTransforms(hkQsTransformf& result, const hkQsTransformf& a, const hkQsTransformf& b)
{
    hkVector4f extraTranslation;
    rotateDirection(extraTranslation, a.m_rotation, b.m_translation);
    result.m_translation.setAdd(a.m_translation, extraTranslation);
    result.m_rotation.setMul(a.m_rotation, b.m_rotation);
    result.m_scale.setMul(a.m_scale, b.m_scale);
}

static __forceinline void setRelativeTransform(hkQsTransformf& result, const hkQsTransformf& parent, const hkQsTransformf& child)
{
    hkQsTransformf inverse;
    invertTransform(inverse, parent);
    multiplyTransforms(result, inverse, child);
}


class hkaBone;

class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

class hkaPose
{
public:
    void syncLocalSpace() const;

private:
    enum BoneFlag { LOCAL_DIRTY = 1, MODEL_DIRTY = 2 };

    const hkaSkeleton* m_skeleton;
    mutable hkArray<hkQsTransformf> m_localPose;
    mutable hkArray<hkQsTransformf> m_modelPose;
    mutable hkArray<hkUint32> m_boneFlags;
    mutable hkBool m_modelInSync;
    mutable hkBool m_localInSync;
    mutable hkArray<hkFloat32> m_floatSlotValues;

    const hkQsTransformf& calculateBoneModelSpace(int bone) const;
    const hkQsTransformf& getBoneModelSpace(int bone) const
    {
        return !(m_boneFlags[bone] & MODEL_DIRTY) ? m_modelPose[bone] : calculateBoneModelSpace(bone);
    }
};

// src: PC_PDB_2019 0x1418bca10
void hkaPose::syncLocalSpace() const
{
    if (m_localInSync) {
        return;
    }

    const int numBones = m_skeleton->m_bones.getSize();
    for (int bone = 0; bone < numBones; ++bone) {
        if (m_boneFlags[bone] & LOCAL_DIRTY) {
            const hkQsTransformf& model = m_modelPose[bone];
            const hkInt16 parent = m_skeleton->m_parentIndices[bone];
            if (parent != -1) {
                const hkQsTransformf& parentModel = getBoneModelSpace(parent);
                setRelativeTransform(m_localPose[bone], parentModel, model);
            } else {
                m_localPose[bone] = model;
            }
            m_boneFlags[bone] &= ~LOCAL_DIRTY;
        }
    }

    m_localInSync = true;
}
}   // namespace f4m_1418bca10
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418bccb0
// hkaPose::syncModelSpace   hkapose.cpp:202
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1418bccc0 {
#define HK_DISABLE_MATH_CONSTRUCTORS


extern const hkQuadFloat32 hkMath_hkSse_floatTwo; // 2.0f in each lane
extern const hkQuadFloat32 DAT_143828570; // 0.5f in each lane

static __forceinline hkQuadFloat32 reciprocal(const hkQuadFloat32& scale)
{
    const hkQuadFloat32 estimate = _mm_rcp_ps(scale);
    const hkQuadFloat32 scaledEstimate = _mm_mul_ps(scale, estimate);
    const hkQuadFloat32 correction = _mm_sub_ps(hkMath_hkSse_floatTwo, scaledEstimate);
    return _mm_mul_ps(estimate, correction);
}

static __forceinline void invertTransform(hkQsTransformf& inverse, const hkQsTransformf& transform)
{
    inverse.m_translation.setRotatedInverseDir(transform.m_rotation, transform.m_translation);
    inverse.m_translation.setNeg<4>(inverse.m_translation);
    inverse.m_rotation.setInverse(transform.m_rotation);
    inverse.m_scale.m_quad = reciprocal(transform.m_scale.m_quad);
    inverse.m_scale.zeroComponent<3>();
}

static __forceinline void rotateDirection(hkVector4f& result, const hkQuaternionf& rotation, const hkVector4f& direction)
{
    const hkSimdFloat32 real = rotation.m_vec.getComponent<3>();
    const hkSimdFloat32 realTerm = real * real - hkSimdFloat32::convert(DAT_143828570);
    hkVector4f rotated;
    rotated.setMul(direction, realTerm);
    const hkSimdFloat32 imaginaryDot = rotation.getImag().dot<3>(direction);
    rotated.addMul(rotation.getImag(), imaginaryDot);
    hkVector4f cross;
    cross.setCross(rotation.getImag(), direction);
    rotated.addMul(cross, real);
    result.setAdd(rotated, rotated);
}

static __forceinline void multiplyTransforms(hkQsTransformf& result, const hkQsTransformf& a, const hkQsTransformf& b)
{
    hkVector4f extraTranslation;
    rotateDirection(extraTranslation, a.m_rotation, b.m_translation);
    result.m_translation.setAdd(a.m_translation, extraTranslation);
    result.m_rotation.setMul(a.m_rotation, b.m_rotation);
    result.m_scale.setMul(a.m_scale, b.m_scale);
}

static __forceinline void setRelativeTransform(hkQsTransformf& result, const hkQsTransformf& parent, const hkQsTransformf& child)
{
    hkQsTransformf inverse;
    invertTransform(inverse, parent);
    multiplyTransforms(result, inverse, child);
}


class hkaBone;

class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

class hkaPose
{
public:
    void syncLocalSpace() const;
    void syncModelSpace() const;

private:
    enum BoneFlag { LOCAL_DIRTY = 1, MODEL_DIRTY = 2, INTERNAL_FLAG1 = 8 };

    const hkaSkeleton* m_skeleton;
    mutable hkArray<hkQsTransformf> m_localPose;
    mutable hkArray<hkQsTransformf> m_modelPose;
    mutable hkArray<hkUint32> m_boneFlags;
    mutable hkBool m_modelInSync;
    mutable hkBool m_localInSync;
    mutable hkArray<hkFloat32> m_floatSlotValues;

    const hkQsTransformf& calculateBoneModelSpace(int bone) const;
    const hkQsTransformf& getBoneModelSpace(int bone) const
    {
        return !(m_boneFlags[bone] & MODEL_DIRTY) ? m_modelPose[bone] : calculateBoneModelSpace(bone);
    }
};

// src: PC_PDB_2019 0x1418bccc0
void hkaPose::syncModelSpace() const
{
    if (m_modelInSync) {
        return;
    }
    const int numBones = m_skeleton->m_bones.getSize();
    for (int bone = 0; bone < numBones; ++bone) {
        if (m_boneFlags[bone] & MODEL_DIRTY) {
            const hkQsTransformf& local = m_localPose[bone];
            const hkInt16 parent = m_skeleton->m_parentIndices[bone];
            if (parent != -1) {
                m_modelPose[bone].setMul(m_modelPose[parent], local);
            } else {
                m_modelPose[bone] = local;
            }
            m_boneFlags[bone] &= ~MODEL_DIRTY;
        }
    }
    m_modelInSync = true;
}
}   // namespace f4m_1418bccc0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"

// @f4 0x1418853c0
// hkaSkeletonUtils::transformLocalBoneToModelBone   hkaskeletonutils.cpp:33
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_1418853d0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_f


class hkaSkeletonUtils {
public:
    static void transformLocalBoneToModelBone(int, const short *, const hkQsTransformf *, hkQsTransformf &);
};

// src: PC_PDB_2019 0x1418853d0
void hkaSkeletonUtils::transformLocalBoneToModelBone(int boneIndex, const short *parentIndices,
        const hkQsTransformf *poseLocal, hkQsTransformf &boneModelOut) {
    boneModelOut = poseLocal[boneIndex];
    int parent = parentIndices[boneIndex];
    while (parent >= 0) {
        boneModelOut.setMul(poseLocal[parent], boneModelOut);
        parent = parentIndices[parent];
    }
}
}   // namespace f4m_1418853d0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141885570
// hkaSkeletonUtils::transformModelPoseToWorldPose   hkaskeletonutils.cpp:72
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141885580 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_f


class hkaSkeletonUtils {
public:
    static void transformModelPoseToWorldPose(int, const hkQsTransformf &, const hkQsTransformf *__restrict, hkQsTransformf *__restrict);
};

// src: PC_PDB_2019 0x141885580
void hkaSkeletonUtils::transformModelPoseToWorldPose(int numTransforms, const hkQsTransformf &worldFromModel,
        const hkQsTransformf *__restrict poseModel, hkQsTransformf *__restrict poseWorldOut) {
    for (int i = 0; i < numTransforms; ++i)
        poseWorldOut[i].setMul(worldFromModel, poseModel[i]);
}
}   // namespace f4m_141885580
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141885700
// hkaSkeletonUtils::transformWorldPoseToModelPose   hkaskeletonutils.cpp:81
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141885710 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_f


class hkaSkeletonUtils {
public:
    static void transformWorldPoseToModelPose(int, const hkQsTransformf &, const hkQsTransformf *__restrict, hkQsTransformf *__restrict);
};

// src: PC_PDB_2019 0x141885710
void hkaSkeletonUtils::transformWorldPoseToModelPose(int numTransforms, const hkQsTransformf &worldFromModel,
        const hkQsTransformf *__restrict poseWorld, hkQsTransformf *__restrict poseModelOut) {
    for (int i = 0; i < numTransforms; ++i)
        poseModelOut[i].setMulInverseMul(worldFromModel, poseWorld[i]);
}
}   // namespace f4m_141885710
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141885910
// hkaSkeletonUtils::transformLocalPoseToWorldPose   hkaskeletonutils.cpp:21
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141885920 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_f


class hkaSkeletonUtils {
public:
    static void transformLocalPoseToWorldPose(int, const short *, const hkQsTransformf &, const hkQsTransformf *__restrict, hkQsTransformf *__restrict);
};

// src: PC_PDB_2019 0x141885920
void hkaSkeletonUtils::transformLocalPoseToWorldPose(int numTransforms, const short *parentIndices,
        const hkQsTransformf &worldFromModel, const hkQsTransformf *__restrict poseLocal,
        hkQsTransformf *__restrict poseWorldOut) {
    for (int i = 0; i < numTransforms; ++i) {
        const int parent = parentIndices[i];
        const hkQsTransformf &worldFromParent = parent != -1 ? poseWorldOut[parent] : worldFromModel;
        poseWorldOut[i].setMul(worldFromParent, poseLocal[i]);
    }
}
}   // namespace f4m_141885920
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141885a90
// hkaSkeletonUtils::transformWorldPoseToLocalPose   hkaskeletonutils.cpp:55
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141885aa0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_f


class hkaSkeletonUtils {
public:
    static void transformWorldPoseToLocalPose(int, const short *, const hkQsTransformf &,
                                               const hkQsTransformf *__restrict, hkQsTransformf *__restrict);
};

// src: PC_PDB_2019 0x141885aa0
void hkaSkeletonUtils::transformWorldPoseToLocalPose(int numTransforms, const short *parentIndices,
        const hkQsTransformf &worldFromModel, const hkQsTransformf *__restrict poseWorld,
        hkQsTransformf *__restrict poseLocalOut) {
    for (int i = 0; i < numTransforms; ++i) {
        const int parent = parentIndices[i];
        const hkQsTransformf &worldFromParent = parent != -1 ? poseWorld[parent] : worldFromModel;
        poseLocalOut[i].setMulInverseMul(worldFromParent, poseWorld[i]);
    }
}
}   // namespace f4m_141885aa0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141885e00
// hkaSkeletonUtils::blendPoses   hkaskeletonutils.cpp:464
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141885e10 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_f


class hkaSkeletonUtils {
public:
    static void blendPoses(unsigned int numBones, const hkQsTransformf *__restrict poseA, const hkQsTransformf *poseB,
                           float weight, hkQsTransformf *poseOut);
};

// src: PC_PDB_2019 0x141885e10
void hkaSkeletonUtils::blendPoses(unsigned int numBones, const hkQsTransformf *__restrict poseA, const hkQsTransformf *poseB,
                                  float weight, hkQsTransformf *poseOut) {
    const hkSimdFloat32 w = hkSimdFloat32::fromFloat(weight);
    for (unsigned int i = 0; i < numBones; ++i) {
        poseOut[i].m_translation.setInterpolate(poseA[i].m_translation, poseB[i].m_translation, w);
        hkVector4f rotB;
        rotB.setFlipSign(poseB[i].m_rotation.m_vec, poseA[i].m_rotation.m_vec.dot<4>(poseB[i].m_rotation.m_vec));
        hkQuaternionf rot;
        rot.m_vec.setInterpolate(poseA[i].m_rotation.m_vec, rotB, w);
        poseOut[i].m_scale.setInterpolate(poseA[i].m_scale, poseB[i].m_scale, w);
        const hkSimdFloat32 quatNorm = rot.m_vec.lengthSquared<4>();
        hkQuaternionf normRotation = rot;
        normRotation.normalize();
        poseOut[i].m_rotation.m_vec.setSelect(quatNorm.less(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()), hkVector4f::getConstant<HK_QUADREAL_0001>(), normRotation.m_vec);
    }
}
}   // namespace f4m_141885e10
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141885f20
// hkaSkeletonUtils::blendPosesNoAlias   hkaskeletonutils.cpp:475
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141885f30 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_f


class hkaSkeletonUtils {
public:
    static void blendPosesNoAlias(unsigned int numBones, const hkQsTransformf *__restrict poseA,
                                  const hkQsTransformf *__restrict poseB, const float *__restrict weights,
                                  hkQsTransformf *__restrict poseOut);
};

// src: PC_PDB_2019 0x141885f30
void hkaSkeletonUtils::blendPosesNoAlias(unsigned int numBones, const hkQsTransformf *__restrict poseA,
                                         const hkQsTransformf *__restrict poseB, const float *__restrict weights,
                                         hkQsTransformf *__restrict poseOut) {
    for (unsigned int i = 0; i < numBones; ++i) {
        hkSimdFloat32 w;
        w.load<1>(&weights[i]);
        poseOut[i].m_translation.setInterpolate(poseA[i].m_translation, poseB[i].m_translation, w);
        hkVector4f rotB;
        rotB.setFlipSign(poseB[i].m_rotation.m_vec, poseA[i].m_rotation.m_vec.dot<4>(poseB[i].m_rotation.m_vec));
        hkQuaternionf rot;
        rot.m_vec.setInterpolate(poseA[i].m_rotation.m_vec, rotB, w);
        poseOut[i].m_scale.setInterpolate(poseA[i].m_scale, poseB[i].m_scale, w);
        const hkSimdFloat32 quatNorm = rot.m_vec.lengthSquared<4>();
        hkQuaternionf normRotation = rot;
        normRotation.normalize();
        poseOut[i].m_rotation.m_vec.setSelect(quatNorm.less(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()), hkVector4f::getConstant<HK_QUADREAL_0001>(), normRotation.m_vec);
    }
}
}   // namespace f4m_141885f30
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141886080
// hkaSkeletonUtils::blendPosesNoAlias   hkaskeletonutils.cpp:491
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141886090 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_f


class hkaSkeletonUtils {
public:
    static void blendPosesNoAlias(unsigned int numBones, const hkQsTransformf *__restrict poseA,
                                  const hkQsTransformf *__restrict poseB, float weight,
                                  hkQsTransformf *__restrict poseOut);
};

// src: PC_PDB_2019 0x141886090
void hkaSkeletonUtils::blendPosesNoAlias(unsigned int numBones, const hkQsTransformf *__restrict poseA,
                                         const hkQsTransformf *__restrict poseB, float weight,
                                         hkQsTransformf *__restrict poseOut) {
    const hkSimdFloat32 w = hkSimdFloat32::fromFloat(weight);
    for (unsigned int i = 0; i < numBones; ++i) {
        poseOut[i].m_translation.setInterpolate(poseA[i].m_translation, poseB[i].m_translation, w);
        hkVector4f rotB;
        rotB.setFlipSign(poseB[i].m_rotation.m_vec, poseA[i].m_rotation.m_vec.dot<4>(poseB[i].m_rotation.m_vec));
        hkQuaternionf rot;
        rot.m_vec.setInterpolate(poseA[i].m_rotation.m_vec, rotB, w);
        poseOut[i].m_scale.setInterpolate(poseA[i].m_scale, poseB[i].m_scale, w);
        const hkSimdFloat32 quatNorm = rot.m_vec.lengthSquared<4>();
        hkQuaternionf normRotation = rot;
        normRotation.normalize();
        poseOut[i].m_rotation.m_vec.setSelect(quatNorm.less(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()), hkVector4f::getConstant<HK_QUADREAL_0001>(), normRotation.m_vec);
    }
}
}   // namespace f4m_141886090
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1418861e0
// hkaSkeletonUtils::blendPartialPoses   hkaskeletonutils.cpp:505
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_1418861f0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_f


class hkaSkeletonUtils {
public:
    static void blendPartialPoses(unsigned int numBones, short *bones, const hkQsTransformf *__restrict poseA,
                                  const hkQsTransformf *__restrict poseB, float weight, hkQsTransformf *__restrict poseOut);
};

// src: PC_PDB_2019 0x1418861f0
void hkaSkeletonUtils::blendPartialPoses(unsigned int numBones, short *bones, const hkQsTransformf *__restrict poseA,
                                         const hkQsTransformf *__restrict poseB, float weight,
                                         hkQsTransformf *__restrict poseOut) {
    const hkSimdFloat32 w = hkSimdFloat32::fromFloat(weight);
    for (unsigned int i = 0; i < numBones; ++i) {
        const hkInt16 b = bones[i];
        poseOut[b].m_translation.setInterpolate(poseA[b].m_translation, poseB[b].m_translation, w);
        hkVector4f const bRot = poseB[b].m_rotation.m_vec;
        hkVector4f rotB;
        rotB.setFlipSign(bRot, poseA[b].m_rotation.m_vec.dot<4>(bRot));
        hkQuaternionf rot;
        rot.m_vec.setInterpolate(poseA[b].m_rotation.m_vec, rotB, w);
        poseOut[b].m_scale.setInterpolate(poseA[b].m_scale, poseB[b].m_scale, w);
        const hkSimdFloat32 quatNorm = rot.m_vec.lengthSquared<4>();
        hkQuaternionf normRotation = rot;
        normRotation.normalize();
        poseOut[b].m_rotation.m_vec.setSelect(quatNorm.less(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()), hkVector4f::getConstant<HK_QUADREAL_0001>(), normRotation.m_vec);
    }
}
}   // namespace f4m_1418861f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1418872f0
// hkaSkeletonUtils::normalizeRotations   hkaskeletonutils.cpp:546
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141887300 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_f


class hkaSkeletonUtils {
public:
    static void normalizeRotations(hkQsTransformf* transformsInOut, int numTransforms);
};

// src: PC_PDB_2019 0x141887300
void hkaSkeletonUtils::normalizeRotations(hkQsTransformf* transformsInOut, int numTransforms)
{
    const hkUint32 numBlocks = numTransforms / 4;
    const hkUint32 rest = numTransforms % 4;
    for (hkUint32 i = 0; i < numBlocks; i++) {
        hkVector4f dots;
        hkVector4UtilImpl<hkFloat32>::dot4_4vs4(transformsInOut[0].m_rotation.m_vec, transformsInOut[0].m_rotation.m_vec, transformsInOut[1].m_rotation.m_vec, transformsInOut[1].m_rotation.m_vec,
                                                transformsInOut[2].m_rotation.m_vec, transformsInOut[2].m_rotation.m_vec, transformsInOut[3].m_rotation.m_vec, transformsInOut[3].m_rotation.m_vec, dots);
        hkVector4f invLength;
        invLength.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_IGNORE>(dots);
        transformsInOut[0].m_rotation.m_vec.mul(invLength.getComponent<0>());
        transformsInOut[1].m_rotation.m_vec.mul(invLength.getComponent<1>());
        transformsInOut[2].m_rotation.m_vec.mul(invLength.getComponent<2>());
        transformsInOut[3].m_rotation.m_vec.mul(invLength.getComponent<3>());
        transformsInOut += 4;
    }
    for (hkUint32 i = 0; i < rest; i++)
        transformsInOut[i].m_rotation.normalize();
}
}   // namespace f4m_141887300
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")


#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418a53a0
// hkaPoseMatchingUtility::hkaPoseMatchingUtility   hkaposematchingutility.cpp:51
namespace f4m_1418a53b0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
    __m128 m10; // +0x10
    unsigned short m20; // +0x20
    unsigned short m22; // +0x22
    unsigned short m24; // +0x24
};

struct Object2
{
    __m128 m0; // +0x0
};



Object* hkaPoseMatchingUtility_ctor(Object* apArg1, unsigned short apArg2, unsigned short apArg3, unsigned short apArg4, Object2* apArg5)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    (&apArg1->m20)[0] = apArg2;
    (&apArg1->m8)[0] = 0;
    apArg1->m22 = apArg3;
    (&apArg1->m24)[0] = apArg4;
    (&apArg1->m10)[0] = (&apArg5->m0)[0];
    return apArg1;
}
}   // namespace f4m_1418a53b0

// @f4 0x1418a53e0
// hkaPoseMatchingUtility::findBestCandidatePoseIndex   hkaposematchingutility.cpp:87
namespace f4m_1418a53f0 {
// src: rebuilt from the listing and PDB layouts (hkaPoseMatchingUtility.cpp is not in the 2014 SDK or projectanarchy_2013; header decls hkaPoseMatchingUtility.h); prelude constant tables bound to the game copies by #define (g_intVectorConstants = g_intVectorConstants_f, as HK_MASKTOCMP_F and hkSse_*)
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
extern "C" __declspec(align(16)) const int hkVector4fComparison_maskToComparison_f[16*4];
#define hkVector4Comparison_maskToLastIndex hkVector4Comparison_maskToLastIndex_f
#define g_intVectorConstants g_intVectorConstants_f
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?findBestCandidatePoseIndex@hkaPoseMatchingUtility@@QEBAHPEBVhkQsTransformf@@AEAM@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuAnimation/Animation/hkaAnimation.h -Gd -TP
// source: Havok/Animation/Animation/Rig/hkaPoseMatchingUtility.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
class hkaAnimatedReferenceFrame;
class hkaAnimation;
class hkaAnimationBinding;
class hkaAnnotationTrack;
class hkaPoseMatchingUtility;
class hkaPoseMatchingUtility
{
public:
	struct CandidatePoseInfo;
	struct CandidatePoseInfo
	{
		hkQuaternionf m_reference;
		const hkaAnimationBinding* m_binding;
		float m_time;
	};
	int findBestCandidatePoseIndex(hkQsTransformf const * poseModelSpace, float & error) const;
private:
	void computeOrientation(hkQsTransformf const * poseModelSpace, hkQuaternionf & frameOut) const;
public:
	hkArray<hkaPoseMatchingUtility::CandidatePoseInfo,hkContainerHeapAllocator> m_candidatePoses;
	hkVector4f m_rotationAxis;
	short m_rootBoneIdx;
	short m_otherBoneIdx;
	short m_anotherBoneIdx;
};

int hkaPoseMatchingUtility::findBestCandidatePoseIndex(const hkQsTransformf* poseModelSpace, float& error) const
{
    hkQuaternionf frame;
    computeOrientation(poseModelSpace, frame);

    const hkVector4f& axis = m_rotationAxis;
    const int k = axis.getIndexOfMaxAbsComponent<3>();
    const int c1 = (1 << k) & 3;
    const hkVector4f unit = hkVector4f::getConstant((hkVectorConstant)(c1 + (int)HK_QUADREAL_1000));

    hkVector4f rotated;
    rotated._setRotatedDir(frame, unit);
    hkVector4f n;
    n.setCross(rotated, axis);
    n.normalize<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();

    hkVector4f c0;
    c0.setCross(axis, n);
    hkRotationf rot;
    rot.setCols(c0, axis, n);
    hkQuaternionf axisFrame;
    axisFrame.set(rot);
    hkQuaternionf inv;
    inv.setInverse(axisFrame);
    frame.setMul(inv, frame);

    hkSimdFloat32 bestError = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    hkIntVector bestIndex;
    bestIndex.splatImmediate32<-1>();
    hkIntVector current;
    current.setZero();
    const hkIntVector inc = hkIntVector::getConstant<HK_QUADINT_1>();
    const __int64 n2 = m_candidatePoses.getSize();
    if (n2 > 0)
    {
        const hkaPoseMatchingUtility::CandidatePoseInfo* p = m_candidatePoses.begin();
        for (__int64 i = 0; i < n2; ++i, ++p)
        {
            const hkVector4f ref = p->m_reference.m_vec;
            const hkSimdFloat32 d = ref.dot<4>(frame.m_vec);
            hkSimdFloat32 a;
            a.setAbs(d);
            const hkSimdFloat32 err = hkSimdFloat32::getConstant<HK_QUADREAL_1>() - a;
            const hkVector4fComparison better = err.less(bestError);
            bestIndex.setSelect(better, current, bestIndex);
            bestError.setSelect(better, err, bestError);
            current.setAddU32(inc, current);
        }
    }
    error = bestError.getReal();
    return bestIndex.getU32<0>();
}
}   // namespace f4m_1418a53f0

// @f4 0x1418a5970
// hkaPoseMatchingUtility::computeReferenceFrame   hkaposematchingutility.cpp:162
namespace f4m_1418a5980 {
class hkaPoseMatchingUtility {
    char pad_00[0x10];
    hkVector4f m_upAxis;
    hkInt16 m_rootBone;

    void computeOrientation(const hkQsTransformf* pose, hkQuaternionf& qOut) const;
public:
    void computeAlignment(const hkQsTransformf* poseA, const hkQsTransformf* poseB, hkQsTransformf& alignAxisOut, hkQsTransformf& alignFullOut) const;
};

void hkaPoseMatchingUtility::computeAlignment(const hkQsTransformf* poseA, const hkQsTransformf* poseB, hkQsTransformf& alignAxisOut, hkQsTransformf& alignFullOut) const {
    hkQuaternionf qA;
    hkQuaternionf qB;
    computeOrientation(poseA, qA);
    computeOrientation(poseB, qB);
    alignFullOut.setIdentity();
    const hkQsTransformf& rootB = poseB[m_rootBone];
    const hkQsTransformf& rootA = poseA[m_rootBone];
    alignFullOut.m_translation = rootB.m_translation;
    alignFullOut.m_rotation.setMulInverse(qB, qA);
    hkVector4f rotatedA;
    rotatedA._setRotatedDir(alignFullOut.m_rotation, rootA.m_translation);
    alignFullOut.m_translation.sub(rotatedA);
    alignAxisOut.setIdentity();
    alignAxisOut = alignFullOut;
    hkQuaternionf rest;
    hkSimdFloat32 angle;
    alignAxisOut.m_rotation.decomposeRestAxis(m_upAxis, rest, angle);
    alignAxisOut.m_rotation.setAxisAngle(m_upAxis, angle);
}
}   // namespace f4m_1418a5980

// @f4 0x1418a5b50
// hkaPoseMatchingUtility::computeOrientation   hkaposematchingutility.cpp:60
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1418a5b60 {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkaPoseMatchingUtility {
    struct CandidatePoseInfo;
    hkArray<CandidatePoseInfo> m_candidatePoses;
    hkVector4f m_rotationAxis;
    short m_rootBoneIdx, m_otherBoneIdx, m_anotherBoneIdx;
    void computeOrientation(const hkQsTransformf* poseModelSpace, hkQuaternionf& frameOut) const;
};

// src: PC_PDB_2019 0x1418a5b60
void hkaPoseMatchingUtility::computeOrientation(const hkQsTransformf* poseModelSpace, hkQuaternionf& frameOut) const
{
    const hkVector4f& root = poseModelSpace[m_rootBoneIdx].m_translation;
    hkVector4f axis, side, normal;
    axis.setSub(poseModelSpace[m_otherBoneIdx].m_translation, root);
    side = poseModelSpace[m_anotherBoneIdx].m_translation;
    axis.normalize<3>();
    side.sub(root);
    side.normalize<3>();
    normal.setCross(side, axis);
    normal.normalize<3>();
    side.setCross(normal, axis);
    side.normalize<3>();
    hkRotationf r;
    r.setColumn<0>(side);
    normal.setCross(axis, side);
    r.setColumn<1>(normal);
    r.setColumn<2>(axis);
    frameOut.set(r);
}
}   // namespace f4m_1418a5b60
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1418a6020
// hkArrayBase<hkaPoseMatchingUtility::CandidatePoseInfo>::_pushBack   hkarray.inl:274
namespace f4m_1418a6030 {
// addr: 0x1418a6030
// src: reasoned from the exported symbol name and instruction flow

class hkMemoryAllocator;

struct hkArrayUtilBase_1418a6030 {};
struct hkArrayUtil : hkArrayUtilBase_1418a6030 {
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};

struct Entry_1418a6030
{
    __m128 unk00;
    __m128 unk10;
};

struct EntryArray_1418a6030
{
    Entry_1418a6030* data;
    int32_t size;
    uint32_t sizeAndFlags;
};

void hkArrayBase_pushBack(EntryArray_1418a6030* array, hkMemoryAllocator& allocator, const Entry_1418a6030* entry)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(allocator, array, 0x20);

    Entry_1418a6030* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk10 = entry->unk10;
    }

    ++array->size;
}
}   // namespace f4m_1418a6030

// @f4 0x1418a6090
// hkArray<hkaPoseMatchingUtility::CandidatePoseInfo,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1418a60a0 {
// addr: 0x1418a60a0
// src: reasoned from Havok hkArray pushBack of a 32-byte element

struct Entry_1418a60a0
{
    __m128 unk00;   
    __m128 unk10;   
};

struct EntryArray_1418a60a0
{
    Entry_1418a60a0* data;   
    int32_t size;            
    uint32_t capacity;       
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, void*, int);

void hkArray_pushBack(EntryArray_1418a60a0* array, const Entry_1418a60a0* entry)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x20);

    Entry_1418a60a0* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk10 = entry->unk10;
    }

    ++array->size;
}
}   // namespace f4m_1418a60a0

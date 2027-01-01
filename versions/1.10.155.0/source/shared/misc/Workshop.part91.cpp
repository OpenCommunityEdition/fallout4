#include "f4_common.h"
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "NiTransform.h"
#include "hkPlanarPrelude.h"
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x1401fc900
// `anonymous namespace'::BuildMagPoints   workshop.cpp:619
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_1401fc910 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiAVObject;
struct ReferenceBoundsMethods {
    void* beforeGet3D[140];
    NiAVObject* (*get3D)(const TESObjectREFR*);
    void* beforeBounds[6];
    // Both by-value point returns use caller storage in the second argument.
    NiPoint3* (*getBoundMin)(const TESObjectREFR*, NiPoint3*);
    NiPoint3* (*getBoundMax)(const TESObjectREFR*, NiPoint3*);
};
struct BodyBoundsVisitor {
    hkAabb& body;
    hkAabb& bounds;
};
extern float TESObjectREFR_GetModelBoundSize(const TESObjectREFR*);
extern unsigned BSVisit_TraverseScenegraphNPCollision(NiAVObject*, const BodyBoundsVisitor&);
extern const __m128 DAT_142c66ab0, DAT_142c66aa0, DAT_143828570, vBS2HkScaleSC;
extern float fBS2HkScaleSC;
extern const __m128 DirectX_g_XMMask3;
extern const __m128i DirectX_g_XMIdentityR3;
static inline void SetMagPoint(hkVector4f &curPoint, hkVector4f &out, float x, float y) {
    curPoint(0) = x;
    curPoint(1) = y;
    out = curPoint;
}

// src: PC_PDB_2019 0x1401fc910
void BuildMagPoints(TESObjectREFR& arRefr, const NiPoint3& arCurLoc, const NiPoint3& arCurRot,
                    unsigned auiMagPointASize, hkVector4f* arMagPointA) {
    hkAabb aabb;
    aabb.m_min.m_quad = DAT_142c66ab0;
    aabb.m_max.m_quad = DAT_142c66aa0;
    const ReferenceBoundsMethods* const* methods = reinterpret_cast<const ReferenceBoundsMethods* const*>(&arRefr);
    if (TESObjectREFR_GetModelBoundSize(&arRefr) > 0.0f) {
        NiPoint3 result;
        const NiPoint3& lo = *(*methods)->getBoundMin(&arRefr, &result);
        aabb.m_min(0) = fBS2HkScaleSC * lo.x;
        aabb.m_min(1) = fBS2HkScaleSC * lo.y;
        aabb.m_min(2) = fBS2HkScaleSC * lo.z;
        aabb.m_min(3) = 0.0f;
        const NiPoint3& hi = *(*methods)->getBoundMax(&arRefr, &result);
        aabb.m_max(0) = fBS2HkScaleSC * hi.x;
        aabb.m_max(1) = fBS2HkScaleSC * hi.y;
        aabb.m_max(2) = fBS2HkScaleSC * hi.z;
        aabb.m_max(3) = 0.0f;
    } else {
        hkAabb body;
        BodyBoundsVisitor transformBodyAABB = {body, aabb};
        BSVisit_TraverseScenegraphNPCollision((*methods)->get3D(&arRefr), transformBodyAABB);
    }
    hkVector4f mid;
    mid.m_quad = _mm_mul_ps(_mm_add_ps(aabb.m_max.m_quad, aabb.m_min.m_quad), DAT_143828570);
    const hkVector4f& lo = aabb.m_min;
    const hkVector4f& hi = aabb.m_max;
    hkVector4f curPoint;
    curPoint(2) = hi(2);
    SetMagPoint(curPoint, arMagPointA[0], hi(0), hi(1));
    SetMagPoint(curPoint, arMagPointA[1], hi(0), mid(1));
    SetMagPoint(curPoint, arMagPointA[2], hi(0), lo(1));
    SetMagPoint(curPoint, arMagPointA[3], lo(0), hi(1));
    SetMagPoint(curPoint, arMagPointA[4], mid(0), hi(1));
    SetMagPoint(curPoint, arMagPointA[5], mid(0), lo(1));
    SetMagPoint(curPoint, arMagPointA[6], lo(0), mid(1));
    SetMagPoint(curPoint, arMagPointA[7], lo(0), lo(1));
    SetMagPoint(curPoint, arMagPointA[8], mid(0), mid(1));
    curPoint(2) = mid(2);
    SetMagPoint(curPoint, arMagPointA[9], hi(0), hi(1));
    SetMagPoint(curPoint, arMagPointA[10], hi(0), mid(1));
    SetMagPoint(curPoint, arMagPointA[11], hi(0), lo(1));
    SetMagPoint(curPoint, arMagPointA[12], lo(0), hi(1));
    SetMagPoint(curPoint, arMagPointA[13], mid(0), hi(1));
    SetMagPoint(curPoint, arMagPointA[14], mid(0), lo(1));
    SetMagPoint(curPoint, arMagPointA[15], lo(0), mid(1));
    SetMagPoint(curPoint, arMagPointA[16], lo(0), lo(1));
    curPoint(2) = lo(2);
    SetMagPoint(curPoint, arMagPointA[17], hi(0), hi(1));
    SetMagPoint(curPoint, arMagPointA[18], hi(0), mid(1));
    SetMagPoint(curPoint, arMagPointA[19], hi(0), lo(1));
    SetMagPoint(curPoint, arMagPointA[20], lo(0), hi(1));
    SetMagPoint(curPoint, arMagPointA[21], mid(0), hi(1));
    SetMagPoint(curPoint, arMagPointA[22], mid(0), lo(1));
    SetMagPoint(curPoint, arMagPointA[23], lo(0), mid(1));
    SetMagPoint(curPoint, arMagPointA[24], lo(0), lo(1));
    SetMagPoint(curPoint, arMagPointA[25], mid(0), mid(1));
    NiTransform niTransf;
    niTransf.m_fScale = 1.0f;
    niTransf.m_Translate = arCurLoc;
    niTransf.m_Rotate.FromEulerAnglesZXY(arCurRot.z, arCurRot.x, arCurRot.y);
    hkTransformf hkTransf;
    hkTransf.getColumn(0).m_quad = _mm_and_ps(_mm_load_ps(niTransf.m_Rotate.m_pEntry[0].m_pt), DirectX_g_XMMask3);
    hkTransf.getColumn(1).m_quad = _mm_and_ps(_mm_load_ps(niTransf.m_Rotate.m_pEntry[1].m_pt), DirectX_g_XMMask3);
    hkTransf.getColumn(2).m_quad = _mm_and_ps(_mm_load_ps(niTransf.m_Rotate.m_pEntry[2].m_pt), DirectX_g_XMMask3);
    niTransf.m_fScale = 1.0f;
    __m128 scaled = _mm_mul_ps(_mm_load_ps(&niTransf.m_Translate.x), vBS2HkScaleSC);
    _mm_store_si128(reinterpret_cast<__m128i*>(&hkTransf.getTranslation()),
                    _mm_or_si128(_mm_castps_si128(scaled), DirectX_g_XMIdentityR3));
    for (unsigned i = 0; i < auiMagPointASize; ++i)
        arMagPointA[i].setTransformedPos(hkTransf, arMagPointA[i]);
}
}   // namespace f4m_1401fc910
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x14024c9b0
// Workshop::hknpClosestConnectPointCollector::SetParentConnectPoint   workshop.cpp:9245
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_14024c9c0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (NiPoint3A, 0x10 bytes: a NiPoint3 padded to one aligned SIMD register; its operator= kept copy
// 0x1401863e0 is one movaps load and store)
__declspec(align(16)) class NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& pt) : NiPoint3(pt) {}
    NiPoint3A& operator+=(const NiPoint3A& pt) { _mm_store_ps(&x, _mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&pt.x))); return *this; }
    NiPoint3A& operator*=(float fScalar) { _mm_store_ps(&x, _mm_mul_ps(_mm_set1_ps(fScalar), _mm_load_ps(&x))); return *this; }

    float pad_000c;
};

// src: PC_PDB_2019 (NiMatrix3, 0x30 bytes)
class NiMatrix3
{
public:
    float m_pEntry[3][4];
};

// src: PC_PDB_2019 (NiTransform, 0x40 bytes; operator*(const NiPoint3&) returns NiPoint3A, kept copy 0x14000a540)
class NiTransform
{
public:
    NiPoint3A operator*(const NiPoint3& kPoint) const
    {
        NiPoint3A kTranslate(m_Translate);
        // Q14: the rotation is written straight into the aligned result, then scaled and offset in place (the kept
        // copy's schedule; going through NiMatrix3::operator* and a NiPoint3 temporary orders the rows differently)
        NiPoint3A kResult;
        kResult.x = kPoint.x * m_Rotate.m_pEntry[0][0] + kPoint.y * m_Rotate.m_pEntry[1][0] + kPoint.z * m_Rotate.m_pEntry[2][0];
        kResult.y = kPoint.x * m_Rotate.m_pEntry[0][1] + kPoint.y * m_Rotate.m_pEntry[1][1] + kPoint.z * m_Rotate.m_pEntry[2][1];
        kResult.z = kPoint.x * m_Rotate.m_pEntry[0][2] + kPoint.y * m_Rotate.m_pEntry[1][2] + kPoint.z * m_Rotate.m_pEntry[2][2];
        kResult *= m_fScale;
        kResult += kTranslate;
        return kResult;
    }

    NiMatrix3 m_Rotate;      // 0x00
    NiPoint3 m_Translate;    // 0x30
    float m_fScale;          // 0x3c
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther);
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace BSConnectPoint
{
// src: reasoned layout (only the connect point's position at +0x28 is used here)
class Parent
{
public:
    char pad00[0x28];
    NiPoint3 kPosition;   // 0x28
};
}

// src: reasoned layout (the Havok hit collector base the PDB names; 0x400 bytes, of which only the early-out
// threshold at 0x10 and the hit count at 0x28 are used here)
class hknpUniqueBodyIdHitCollector
{
public:
    virtual ~hknpUniqueBodyIdHitCollector();

    // src: reasoned name (clears the hits and reopens the early-out threshold)
    void reset()
    {
        m_earlyOutThreshold = hkSimdReal::getConstant<HK_QUADREAL_HIGH>();
        m_numHits = 0;
    }

    unsigned int m_hints;            // 0x08
    hkSimdReal m_earlyOutThreshold;  // 0x10
    char pad20[0x8];
    int m_numHits;                   // 0x28
    char pad2c[0x400 - 0x2c];
};

namespace Workshop
{
class hknpClosestConnectPointCollector : public hknpUniqueBodyIdHitCollector
{
public:
    void SetParentConnectPoint(const BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>& arspParentConnectPoint);

    const NiTransform& DetectTransfWS;     // 0x400
    NiPoint3 kParentConnectPointLocation;  // 0x408
    char pad414[0x560 - 0x414];
    BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> spParentConnectPoint;   // 0x560
};
}

// src: PC_PDB_2019 0x14024c9c0
// Remembers the parent connect point, keeps its position in world space and restarts the hit collection.
void Workshop::hknpClosestConnectPointCollector::SetParentConnectPoint(const BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>& arspParentConnectPoint)
{
    spParentConnectPoint = arspParentConnectPoint;
    kParentConnectPointLocation = DetectTransfWS * arspParentConnectPoint->kPosition;
    reset();
}
}   // namespace f4m_14024c9c0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

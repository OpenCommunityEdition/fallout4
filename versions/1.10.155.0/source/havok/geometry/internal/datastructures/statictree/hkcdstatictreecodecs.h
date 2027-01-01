#pragma once
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"

class hkAabb;
class hkClass;
class hkIntVector;
struct hkInternalClassMember;
namespace hkTrait { template <bool B> struct TraitBool; }
namespace hkcdStaticTree { struct Codec3Axis; struct CodecRaw; }

namespace hkcdStaticTree {

struct Codec3Axis {
    static const hkClass &staticClass();
    char operator==(const hkTrait::TraitBool<1> &) const;
    static void pack(const hkAabb &parent, const hkAabb &child, hkcdStaticTree::Codec3Axis &nodeOut);
    static void unpack(const hkAabb &parent, const hkcdStaticTree::Codec3Axis &childA, const hkcdStaticTree::Codec3Axis &childB,
                       hkAabb &aabbOutA, hkAabb &aabbOutB) {
        // Every byte has the distances to both sides of the parent, as the roots of a 226th.
        hkVector4f extents;
        extents.setSub(parent.m_max, parent.m_min);
        extents.mul(hkVector4f::getConstant<HK_QUADREAL_INV_226>());
        const __m128i zero = _mm_setzero_si128();
        __m128i xyzA = _mm_castps_si128(_mm_load_ss(reinterpret_cast<const float *>(childA.m_xyz)));
        __m128i xyzB = _mm_castps_si128(_mm_load_ss(reinterpret_cast<const float *>(childB.m_xyz)));
        xyzA = _mm_unpacklo_epi16(_mm_unpacklo_epi8(xyzA, zero), zero);
        xyzB = _mm_unpacklo_epi16(_mm_unpacklo_epi8(xyzB, zero), zero);
        hkVector4f minA, maxA, minB, maxB;
        minA.m_quad = _mm_cvtepi32_ps(_mm_srli_epi32(xyzA, 4));
        maxA.m_quad = _mm_cvtepi32_ps(_mm_and_si128(xyzA, v_mask.m_quad));
        minB.m_quad = _mm_cvtepi32_ps(_mm_srli_epi32(xyzB, 4));
        maxB.m_quad = _mm_cvtepi32_ps(_mm_and_si128(xyzB, v_mask.m_quad));
        minA.mul(minA);
        maxA.mul(maxA);
        minB.mul(minB);
        maxB.mul(maxB);
        aabbOutA.m_min.setAddMul(parent.m_min, minA, extents);
        aabbOutA.m_max.setSubMul(parent.m_max, maxA, extents);
        aabbOutB.m_min.setAddMul(parent.m_min, minB, extents);
        aabbOutB.m_max.setSubMul(parent.m_max, maxB, extents);
    }
    static void unpack(const hkAabb &parent, const hkcdStaticTree::Codec3Axis &child, hkAabb &aabbOut);
    static const hkInternalClassMember Members[];
    static const unsigned int s_mask[4];
    static const hkIntVector v_mask;
    unsigned char m_xyz[3];
};

struct Codec3Axis4 : public hkcdStaticTree::Codec3Axis {
    static const hkClass &staticClass();
    char operator==(const hkTrait::TraitBool<1> &) const;
    unsigned int isInternal() const { return m_data & 1; }
    void setDelta(int delta) { m_data = delta | 1; }
    int getDelta() const { return m_data & 0xFE; }
    void setData(int data) { m_data = data << 1; }
    int getData() const { return m_data >> 1; }
    static const hkInternalClassMember Members[];
    unsigned char m_data;
};

struct Codec3Axis5 : public hkcdStaticTree::Codec3Axis {
    static const hkClass &staticClass();
    char operator==(const hkTrait::TraitBool<1> &) const;
    unsigned int isInternal() const { return m_hiData & 0x80; }
    void setDelta(int delta) {
        m_loData = delta >> 1;
        m_hiData = (delta >> 9) | 0x80;
    }
    int getDelta() const { return ((m_hiData & 0x7F) << 8 | m_loData) * 2; }
    void setData(int data) {
        m_loData = data;
        m_hiData = (data >> 8) & 0x7F;
    }
    int getData() const { return m_hiData << 8 | m_loData; }
    static const hkInternalClassMember Members[];
    unsigned char m_hiData;
    unsigned char m_loData;
};

struct Codec3Axis6 : public hkcdStaticTree::Codec3Axis {
    static const hkClass &staticClass();
    char operator==(const hkTrait::TraitBool<1> &) const;
    unsigned int isInternal() const { return m_hiData & 0x80; }
    void setDelta(int delta) {
        m_loData = delta >> 1;
        m_hiData = (delta >> 17) | 0x80;
    }
    int getDelta() const { return ((m_hiData & 0x7F) << 16 | m_loData) * 2; }
    void setData(int data) {
        m_loData = data;
        m_hiData = (data >> 16) & 0x7F;
    }
    int getData() const { return m_hiData << 16 | m_loData; }
    static const hkInternalClassMember Members[];
    unsigned char m_hiData;
    unsigned short m_loData;
};

struct CodecRaw {
    static const hkClass &staticClass();
    char operator==(const hkTrait::TraitBool<1> &) const;
    static void pack(const hkAabb &, const hkAabb &, hkcdStaticTree::CodecRaw &);
    static void unpack(const hkAabb &, const hkcdStaticTree::CodecRaw &, const hkcdStaticTree::CodecRaw &, hkAabb &, hkAabb &);
    static void unpack(const hkAabb &, const hkcdStaticTree::CodecRaw &, hkAabb &);
    unsigned int isInternal() const;
    void setDelta(int);
    int getDelta() const;
    void setData(int);
    int getData() const;
private:
    int getRawData() const;
    void setRawData(int);
public:
    static const hkInternalClassMember Members[];
    hkAabb m_aabb;
};

}  // namespace hkcdStaticTree

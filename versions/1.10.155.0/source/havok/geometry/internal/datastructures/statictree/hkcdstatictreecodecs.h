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
        hkVector4f extent;
        extent.setSub(parent.m_max, parent.m_min);
        extent.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_226>());

        hkIntVector bitsA;
        bitsA.load<1>(reinterpret_cast<const unsigned int *>(&childA));
        bitsA.setSplit8To32(bitsA);
        hkIntVector bitsB;
        bitsB.load<1>(reinterpret_cast<const unsigned int *>(&childB));
        bitsB.setSplit8To32(bitsB);

        hkIntVector iminA;
        hkIntVector iminB;
        iminA.setShiftRight32<4>(bitsA);
        iminB.setShiftRight32<4>(bitsB);
        hkIntVector imaxA;
        hkIntVector imaxB;
        imaxA.setAnd(bitsA, v_mask);
        imaxB.setAnd(bitsB, v_mask);

        hkVector4f minA;
        hkVector4f maxA;
        hkVector4f minB;
        hkVector4f maxB;
        iminA.convertS32ToF32(minA);
        minA.mul(minA);
        imaxA.convertS32ToF32(maxA);
        maxA.mul(maxA);
        iminB.convertS32ToF32(minB);
        minB.mul(minB);
        imaxB.convertS32ToF32(maxB);
        maxB.mul(maxB);

        aabbOutA.m_min.setAddMul(parent.m_min, minA, extent);
        aabbOutA.m_max.setSubMul(parent.m_max, maxA, extent);
        aabbOutB.m_min.setAddMul(parent.m_min, minB, extent);
        aabbOutB.m_max.setSubMul(parent.m_max, maxB, extent);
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
        delta >>= 1;
        m_hiData = (delta >> 8) | 0x80;
        m_loData = delta;
    }
    int getDelta() const { return ((m_hiData & 0x7F) << 8 | m_loData) * 2; }
    void setData(int data) {
        m_hiData = (data >> 8) & 0x7F;
        m_loData = data;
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
        delta >>= 1;
        m_hiData = (delta >> 16) | 0x80;
        m_loData = delta;
    }
    int getDelta() const { return ((m_hiData & 0x7F) << 16 | m_loData) * 2; }
    void setData(int data) {
        m_hiData = (data >> 16) & 0x7F;
        m_loData = data;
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

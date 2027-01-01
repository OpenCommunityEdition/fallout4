#pragma once
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"

class hkAabb;
class hkClass;
class hkIntVector;
struct hkInternalClassMember;
namespace hkTrait { template <int T> struct TraitBool; }
namespace hkcdStaticTree { struct Codec3Axis; struct CodecRaw; }

namespace hkcdStaticTree {

struct Codec3Axis {
    static const hkClass & staticClass();
    char operator==(const hkTrait::TraitBool<1> &) const;
    static void pack(const hkAabb & parent, const hkAabb & child, hkcdStaticTree::Codec3Axis & nodeOut);
    static void unpack(const hkAabb & parent, const hkcdStaticTree::Codec3Axis & childA, const hkcdStaticTree::Codec3Axis & childB, hkAabb & aabbOutA, hkAabb & aabbOutB);
    static void unpack(const hkAabb & parent, const hkcdStaticTree::Codec3Axis & child, hkAabb & aabbOut);
    static const hkInternalClassMember Members[0];
    static const unsigned int s_mask[4];
    static const hkIntVector v_mask;
    unsigned char m_xyz[3];  // 0x0
};

struct Codec3Axis4 : public hkcdStaticTree::Codec3Axis {
    static const hkClass & staticClass();
    char operator==(const hkTrait::TraitBool<1> &) const;
    unsigned int isInternal() const;
    void setDelta(int delta);
    int getDelta() const;
    void setData(int data);
    int getData() const;
    static const hkInternalClassMember Members[0];
    unsigned char m_data;  // 0x3
};

struct Codec3Axis5 : public hkcdStaticTree::Codec3Axis {
    static const hkClass & staticClass();
    char operator==(const hkTrait::TraitBool<1> &) const;
    unsigned int isInternal() const;
    void setDelta(int delta);
    int getDelta() const;
    void setData(int data);
    int getData() const;
    static const hkInternalClassMember Members[0];
    unsigned char m_hiData;  // 0x3
    unsigned char m_loData;  // 0x4
};

struct Codec3Axis6 : public hkcdStaticTree::Codec3Axis {
    static const hkClass & staticClass();
    char operator==(const hkTrait::TraitBool<1> &) const;
    unsigned int isInternal() const;
    void setDelta(int delta);
    int getDelta() const;
    void setData(int data);
    int getData() const;
    static const hkInternalClassMember Members[0];
    unsigned char m_hiData;  // 0x3
    unsigned short m_loData;  // 0x4
};

struct CodecRaw {
    static const hkClass & staticClass();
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
    static const hkInternalClassMember Members[0];
    hkAabb m_aabb;  // 0x0
};

}  // namespace hkcdStaticTree

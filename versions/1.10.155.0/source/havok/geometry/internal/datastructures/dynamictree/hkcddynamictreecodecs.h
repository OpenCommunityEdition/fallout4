#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/common/base/types/geometry/aabb/hkaabbhalf.h"
#include "havok/common/base/types/geometry/aabb16/hkaabb16.h"

class hkAabb;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
namespace hkTrait { template <bool B> struct TraitBool; }

namespace hkcdDynamicTree {

template <class INDEX>
struct CodecRaw {
    typedef hkAabb PackAabb;
    typedef hkAabb RawAabb;
    typedef INDEX Index;
    char operator==(const hkTrait::TraitBool<1> &) const;
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(CodecRaw);
    CodecRaw(hkFinishLoadedObjectFlag f) {}
    CodecRaw() {}
    void getAabb(hkAabb &aabb) const { aabb = m_aabb; }
    void setAabb(const hkAabb &aabb) { m_aabb = aabb; }
    INDEX getChild(int index) const { return m_children[index]; }
    void setChild(int index, INDEX value) { m_children[index] = value; }
    INDEX getData() const { return m_children[1]; }

    template <class TYPE>
    void setData(TYPE data) {
        typedData<TYPE>() = data;
    }

    template <class TYPE>
    TYPE &typedData() {
        return reinterpret_cast<TYPE &>(m_children[1]);
    }

    template <class TYPE>
    const TYPE &typedData() const {
        return reinterpret_cast<const TYPE &>(m_children[1]);
    }

    INDEX getParent() const { return m_parent; }
    void setParent(INDEX parent) { m_parent = parent; }
    unsigned int isInternal() const { return static_cast<unsigned int>(m_children[0]); }
    void merge(const hkAabb &x, const hkAabb &y) {
        m_aabb.m_min.setMin(x.m_min, y.m_min);
        m_aabb.m_max.setMax(x.m_max, y.m_max);
    }
    void include(const hkAabb &x) {
        m_aabb.m_min.setMin(m_aabb.m_min, x.m_min);
        m_aabb.m_max.setMax(m_aabb.m_max, x.m_max);
    }
    static const hkInternalClassMember Members[];
protected:
    hkAabb m_aabb;
    INDEX m_parent;
    INDEX m_children[2];
};

struct CodecRawUlong : public hkcdDynamicTree::CodecRaw<unsigned __int64> {
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(CodecRawUlong);
    CodecRawUlong(hkFinishLoadedObjectFlag flag) : CodecRaw<unsigned __int64>(flag) {}
    CodecRawUlong() {}
    static const hkInternalClassMember Members[];
};

struct CodecRawUint : public hkcdDynamicTree::CodecRaw<unsigned int> {
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(CodecRawUint);
    CodecRawUint(hkFinishLoadedObjectFlag flag) : CodecRaw<unsigned int>(flag) {}
    CodecRawUint() {}
    static const hkInternalClassMember Members[];
};

struct Codec32 {
    typedef hkAabb PackAabb;
    typedef hkAabb RawAabb;
    typedef unsigned short Index;
    char operator==(const hkTrait::TraitBool<1> &) const;
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Codec32);
    Codec32(hkFinishLoadedObjectFlag f) {}
    Codec32() {}
    void getAabb(hkAabb &aabb) const {
        aabb.m_max.setXYZ_0(m_aabb.m_max);
        aabb.m_min = m_aabb.m_min;
    }
    void setAabb(const hkAabb &aabb) {
        m_aabb.m_min.setXYZ(aabb.m_min);
        m_aabb.m_max.setXYZ(aabb.m_max);
    }
    unsigned short getChild(int index) const { return m_aabb.m_max.m_quad.m128_u16[6 + index]; }
    void setChild(int index, unsigned short value) { m_aabb.m_max.m_quad.m128_u16[6 + index] = value; }
    unsigned short getData() const { return m_aabb.m_max.m_quad.m128_u16[7]; }
    void setData(unsigned short);

    template <class TYPE>
    void setData(TYPE data) {
        m_aabb.m_max.m_quad.m128_u16[7] = static_cast<unsigned short>(data);
    }

    unsigned short getParent() const { return m_aabb.m_min.m_quad.m128_u16[6]; }
    void setParent(unsigned short parent) { m_aabb.m_min.setInt24W(parent); }
    unsigned int isInternal() const { return getChild(0); }
    void merge(const hkAabb &x, const hkAabb &y) {
        hkAabb aabb;
        aabb.m_min.setMin(x.m_min, y.m_min);
        aabb.m_max.setMax(x.m_max, y.m_max);
        setAabb(aabb);
    }
    void include(const hkAabb &x) {
        hkAabb aabb;
        getAabb(aabb);
        aabb.m_min.setMin(x.m_min, aabb.m_min);
        aabb.m_max.setMax(x.m_max, aabb.m_max);
        setAabb(aabb);
    }
    static const hkInternalClassMember Members[];
protected:
    hkAabb m_aabb;
};

struct Codec18 {
    typedef hkAabbHalf PackAabb;
    typedef hkAabb RawAabb;
    typedef unsigned short Index;
    char operator==(const hkTrait::TraitBool<1> &) const;
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Codec18);
    Codec18(hkFinishLoadedObjectFlag f) {}
    Codec18();
    void getAabb(hkAabb &) const;
    void setAabb(const hkAabb &);
    unsigned short getChild(int) const;
    void setChild(int, unsigned short);
    unsigned short getData() const;
    void setData(unsigned short);
    unsigned short getParent() const;
    void setParent(unsigned short);
    unsigned int isInternal() const;
    void merge(const hkAabb &, const hkAabb &);
    void include(const hkAabb &);
    static const hkInternalClassMember Members[];
protected:
    hkAabbHalf m_aabb;
    unsigned short m_parent;
};

struct CodecInt16 {
    struct IntAabb : public hkAabb16 {
        char operator==(const hkTrait::TraitBool<1> &) const;
        static const hkClass &staticClass();
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(IntAabb);
        static const hkInternalClassMember Members[];
    };
    typedef IntAabb PackAabb;
    typedef IntAabb RawAabb;
    typedef unsigned int Index;
    char operator==(const hkTrait::TraitBool<1> &) const;
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(CodecInt16);
    CodecInt16(hkFinishLoadedObjectFlag f) {}
    CodecInt16();
    void getAabb(IntAabb &) const;
    void setAabb(const IntAabb &);
    unsigned int getChild(int) const;
    void setChild(int, unsigned int);
    unsigned int getData() const;
    unsigned int getParent() const;
    void setParent(unsigned int);
    unsigned int isInternal() const;
    void merge(const IntAabb &, const IntAabb &);
    void include(const IntAabb &);
    static const hkInternalClassMember Members[];
protected:
    IntAabb m_aabb;
    unsigned int m_parent;
    unsigned int m_children[2];
    unsigned int m_pad;
};

}  // namespace hkcdDynamicTree

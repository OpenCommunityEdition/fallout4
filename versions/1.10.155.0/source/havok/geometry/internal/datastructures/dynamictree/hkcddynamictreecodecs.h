#pragma once
#include "havok/common/base/types/geometry/aabb/hkaabbhalf.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/common/base/types/geometry/aabb16/hkaabb16.h"

class hkAabb;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
namespace hkTrait { template <int T> struct TraitBool; }

namespace hkcdDynamicTree {

template <class T>
struct CodecRaw {
    typedef hkAabb PackAabb;
    typedef hkAabb RawAabb;
    typedef T Index;
    char operator==(const hkTrait::TraitBool<1> &) const;
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64 n, void * p);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    CodecRaw(hkFinishLoadedObjectFlag f);
    CodecRaw();
    void getAabb(hkAabb & aabb) const;
    void setAabb(const hkAabb & aabb);
    T getChild(int index) const;
    void setChild(int index, T value);
    T getData() const;
    T getParent() const;
    void setParent(T parent);
    unsigned int isInternal() const;
    void merge(const hkAabb & x, const hkAabb & y);
    void include(const hkAabb & x);
    static const hkInternalClassMember Members[0];
protected:
    hkAabb m_aabb;
    T m_parent;
    T m_children[2];
};

struct CodecRawUlong : public hkcdDynamicTree::CodecRaw<unsigned __int64> {
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64 n, void * p);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    CodecRawUlong(hkFinishLoadedObjectFlag flag);
    CodecRawUlong();
    static const hkInternalClassMember Members[0];
};

struct CodecRawUint : public hkcdDynamicTree::CodecRaw<unsigned int> {
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64 n, void * p);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    CodecRawUint(hkFinishLoadedObjectFlag flag);
    CodecRawUint();
    static const hkInternalClassMember Members[0];
};

struct Codec32 {
    typedef hkAabb PackAabb;
    typedef hkAabb RawAabb;
    typedef unsigned short Index;
    char operator==(const hkTrait::TraitBool<1> &) const;
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64 n, void * p);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    Codec32(hkFinishLoadedObjectFlag f);
    Codec32();
    void getAabb(hkAabb & aabb) const;
    void setAabb(const hkAabb & aabb);
    unsigned short getChild(int index) const;
    void setChild(int index, unsigned short value);
    unsigned short getData() const;
    void setData(unsigned short);
    unsigned short getParent() const;
    void setParent(unsigned short parent);
    unsigned int isInternal() const;
    void merge(const hkAabb & x, const hkAabb & y);
    void include(const hkAabb & x);
    static const hkInternalClassMember Members[0];
protected:
    hkAabb m_aabb;  // 0x0
};

struct Codec18 {
    typedef hkAabbHalf PackAabb;
    typedef hkAabb RawAabb;
    typedef unsigned short Index;
    char operator==(const hkTrait::TraitBool<1> &) const;
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64 n, void * p);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    Codec18(hkFinishLoadedObjectFlag f);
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
    static const hkInternalClassMember Members[0];
protected:
    hkAabbHalf m_aabb;  // 0x0
    unsigned short m_parent;  // 0x10
};

struct CodecInt16 {
    struct IntAabb : public hkAabb16 {
        char operator==(const hkTrait::TraitBool<1> &) const;
        static const hkClass & staticClass();
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkInternalClassMember Members[0];
    };
    typedef hkcdDynamicTree::CodecInt16::IntAabb PackAabb;
    typedef hkcdDynamicTree::CodecInt16::IntAabb RawAabb;
    typedef unsigned int Index;
    char operator==(const hkTrait::TraitBool<1> &) const;
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64 n, void * p);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    CodecInt16(hkFinishLoadedObjectFlag f);
    CodecInt16();
    void getAabb(hkcdDynamicTree::CodecInt16::IntAabb &) const;
    void setAabb(const hkcdDynamicTree::CodecInt16::IntAabb &);
    unsigned int getChild(int) const;
    void setChild(int, unsigned int);
    unsigned int getData() const;
    unsigned int getParent() const;
    void setParent(unsigned int);
    unsigned int isInternal() const;
    void merge(const hkcdDynamicTree::CodecInt16::IntAabb &, const hkcdDynamicTree::CodecInt16::IntAabb &);
    void include(const hkcdDynamicTree::CodecInt16::IntAabb &);
    static const hkInternalClassMember Members[0];
protected:
    hkcdDynamicTree::CodecInt16::IntAabb m_aabb;  // 0x0
    unsigned int m_parent;  // 0x10
    unsigned int m_children[2];  // 0x14
    unsigned int m_pad;  // 0x1c
};

}  // namespace hkcdDynamicTree

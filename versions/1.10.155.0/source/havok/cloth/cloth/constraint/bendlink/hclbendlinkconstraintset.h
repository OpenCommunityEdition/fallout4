#pragma once
#include "havok/source/cloth/cloth/constraint/hclconstraintset.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hclClothInstance;
class hclSimClothInstance;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hclBendLinkConstraintSet : public hclConstraintSet {
public:
    struct Link {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        Link();
        static const hkInternalClassMember Members[0];
        unsigned short m_particleA;  // 0x0
        unsigned short m_particleB;  // 0x2
        float m_bendMinLength;  // 0x4
        float m_stretchMaxLength;  // 0x8
        float m_bendStiffness;  // 0xc
        float m_stretchStiffness;  // 0x10
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hclBendLinkConstraintSet(hkFinishLoadedObjectFlag);
    hclBendLinkConstraintSet();
    virtual hkBool spuSupported(const hclSimClothInstance *) const;
    virtual unsigned int spuElfsSupported() const;
    virtual void apply(hclSimClothInstance *, const hclClothInstance *, int, float, bool) const;
    static const hkInternalClassMember Members[0];
    hkArray<hclBendLinkConstraintSet::Link, hkContainerHeapAllocator> m_links;  // 0x20
};

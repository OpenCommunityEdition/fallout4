#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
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
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Link);
        static const hkClass & staticClass();

        Link()
            : m_particleA(0), m_particleB(0), m_bendMinLength(0.0f), m_stretchMaxLength(0.0f), m_bendStiffness(1.0f),
              m_stretchStiffness(1.0f) {}

        static const hkInternalClassMember Members[0];
        unsigned short m_particleA;  // 0x0
        unsigned short m_particleB;  // 0x2
        float m_bendMinLength;  // 0x4
        float m_stretchMaxLength;  // 0x8
        float m_bendStiffness;  // 0xc
        float m_stretchStiffness;  // 0x10
    };
    HK_DECLARE_CLASS_ALLOCATOR(hclBendLinkConstraintSet);
    static const hkClass & staticClass();
    hclBendLinkConstraintSet(hkFinishLoadedObjectFlag flag) : hclConstraintSet(flag), m_links(flag) {}
    hclBendLinkConstraintSet() : hclConstraintSet(HCL_CONSTRAINTSET_BEND_LINK) {}
    virtual hkBool spuSupported(const hclSimClothInstance *) const;
    virtual unsigned int spuElfsSupported() const;
    virtual void apply(hclSimClothInstance *, const hclClothInstance *, int, float, bool) const;
    static const hkInternalClassMember Members[0];
    hkArray<hclBendLinkConstraintSet::Link, hkContainerHeapAllocator> m_links;  // 0x20
};

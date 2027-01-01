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

class hclStandardLinkConstraintSet : public hclConstraintSet {
public:
    struct Link {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Link);
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        unsigned short m_particleA;  // 0x0
        unsigned short m_particleB;  // 0x2
        float m_restLength;  // 0x4
        float m_stiffness;  // 0x8
    };
    HK_DECLARE_CLASS_ALLOCATOR(hclStandardLinkConstraintSet);
    static const hkClass & staticClass();
    hclStandardLinkConstraintSet(hkFinishLoadedObjectFlag flag) : hclConstraintSet(flag), m_links(flag) {}
    hclStandardLinkConstraintSet() : hclConstraintSet(HCL_CONSTRAINTSET_STANDARD_LINK) {}
    virtual hkBool spuSupported(const hclSimClothInstance *) const;
    virtual unsigned int spuElfsSupported() const;
    virtual void apply(hclSimClothInstance *, const hclClothInstance *, int, float, bool) const;
    static const hkInternalClassMember Members[0];
    hkArray<hclStandardLinkConstraintSet::Link, hkContainerHeapAllocator> m_links;  // 0x20
};

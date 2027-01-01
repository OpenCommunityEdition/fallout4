#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/physics2012/dynamics/destruction/breakablematerial/hkpbreakablematerial.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkcdShape;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkpBreakableMultiMaterial : public hkpBreakableMaterial {
public:
    struct InverseMappingDescriptor {
        static const hkClass &staticClass();
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(InverseMappingDescriptor);
        InverseMappingDescriptor();
        static const hkInternalClassMember Members[];
        unsigned short m_offset;
        unsigned short m_numKeys;
    };
    struct InverseMapping : public hkReferencedObject {
        static const hkClass &staticClass();
        HK_DECLARE_CLASS_ALLOCATOR(InverseMapping);
        InverseMapping(hkFinishLoadedObjectFlag);
        InverseMapping();
        static const hkInternalClassMember Members[];
        hkArray<InverseMappingDescriptor, hkContainerHeapAllocator> m_descriptors;
        hkArray<unsigned int, hkContainerHeapAllocator> m_subShapeIds;
    };
    static const hkClass &staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkpBreakableMultiMaterial);
    hkpBreakableMultiMaterial(hkFinishLoadedObjectFlag);
protected:
    hkpBreakableMultiMaterial(const hkpBreakableMultiMaterial &);
    hkpBreakableMultiMaterial(const hkArray<hkpBreakableMaterial *, hkContainerHeapAllocator> &, float);
public:
    const hkpBreakableMaterial *getSubMaterial(short) const;
    virtual const hkClass *getClassType() const;
    virtual void createInverseMapping(const hkcdShape *);
    virtual int getNumSubMaterials() const;
    int findSubMaterial(const hkpBreakableMaterial *) const;
    void setSubMaterial(short, hkpBreakableMaterial *);
    const InverseMapping *getInverseMapping() const;
    void clearInverseMapping();
    static const hkInternalClassMember Members[];
protected:
    hkArray<hkRefPtr<hkpBreakableMaterial>, hkContainerHeapAllocator> m_subMaterials;
    hkRefPtr<InverseMapping> m_inverseMapping;
};

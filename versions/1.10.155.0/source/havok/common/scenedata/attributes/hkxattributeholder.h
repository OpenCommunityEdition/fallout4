#pragma once
#include "havok/common/scenedata/attributes/hkxattributegroup.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkRefVariant;
class hkxAttributeHolder;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkxAttributeGroup;

class hkxAttributeHolder : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkxAttributeHolder);
    static const hkClass &staticClass();
    hkxAttributeHolder(hkFinishLoadedObjectFlag f) : hkReferencedObject(f), m_attributeGroups(f) {}
    hkxAttributeHolder(const hkxAttributeHolder &);
    hkxAttributeHolder();
    virtual ~hkxAttributeHolder();
    const hkxAttributeGroup *findAttributeGroupByName(const char *) const;
    hkReferencedObject *findAttributeObjectByName(const char *, const hkClass *) const;
    hkRefVariant findAttributeVariantByName(const char *) const;
    static const hkInternalClassMember Members[];
    hkArray<hkxAttributeGroup, hkContainerHeapAllocator> m_attributeGroups;
};

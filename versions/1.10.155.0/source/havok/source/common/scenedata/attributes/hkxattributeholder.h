#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkRefVariant;
class hkxAttributeHolder;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkxAttributeGroup;

class hkxAttributeHolder : public hkReferencedObject {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkxAttributeHolder(hkFinishLoadedObjectFlag);
    hkxAttributeHolder(const hkxAttributeHolder &);
    hkxAttributeHolder();
    virtual ~hkxAttributeHolder();
    const hkxAttributeGroup * findAttributeGroupByName(const char *) const;
    hkReferencedObject * findAttributeObjectByName(const char *, const hkClass *) const;
    hkRefVariant findAttributeVariantByName(const char *) const;
    static const hkInternalClassMember Members[0];
    hkArray<hkxAttributeGroup, hkContainerHeapAllocator> m_attributeGroups;  // 0x10
};

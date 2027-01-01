#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/serialize/resource/hkresource.h"

class hkPackfileSectionHeader;
class hkTypeInfo;
class hkTypeInfoRegistry;
struct hkContainerHeapAllocator;
namespace LOCALNAMESPACE { struct TrackedObjectsArray_Element; }

namespace LOCALNAMESPACE {

struct TrackedObjectsArray_Element {
    hkTypeInfo *m_typeInfo;
    int m_offset;
};

struct InplaceDataHeader {
    int m_copy_loaded_flag;
    int m_contentsOffset;
    hkArray<LOCALNAMESPACE::TrackedObjectsArray_Element, hkContainerHeapAllocator> m_trackedObjects;
    hkArray<hkPackfileSectionHeader, hkContainerHeapAllocator> m_sections;
    hkTypeInfo *m_contentsType;
};

struct hkNativeResource : public hkResource {
    hkNativeResource(hkArray<char, hkContainerHeapAllocator> &, void *, const char *);
    virtual void callDestructors();
    virtual ~hkNativeResource();
    virtual const char *getName() const;
    virtual void *getContentsPointer(const char *, const hkTypeInfoRegistry *) const;
    virtual void getImportsExports(hkArray<hkResource::Import, hkContainerHeapAllocator> &, hkArray<hkResource::Export, hkContainerHeapAllocator> &) const;
    virtual const char *getContentsTypeName() const;
    hkArray<char, hkContainerHeapAllocator> m_data;
    void *m_contents;
    const char *m_contentsTypeName;
};

}  // namespace LOCALNAMESPACE

#pragma once
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/serialize/resource/hkresource.h"

class hkPackfileSectionHeader;
class hkTypeInfo;
class hkTypeInfoRegistry;
struct hkContainerHeapAllocator;
namespace LOCALNAMESPACE { struct TrackedObjectsArray_Element; }

namespace LOCALNAMESPACE {

struct TrackedObjectsArray_Element {
    hkTypeInfo * m_typeInfo;  // 0x0
    int m_offset;  // 0x8
};

struct InplaceDataHeader {
    int m_copy_loaded_flag;  // 0x0
    int m_contentsOffset;  // 0x4
    hkArray<LOCALNAMESPACE::TrackedObjectsArray_Element, hkContainerHeapAllocator> m_trackedObjects;  // 0x8
    hkArray<hkPackfileSectionHeader, hkContainerHeapAllocator> m_sections;  // 0x18
    hkTypeInfo * m_contentsType;  // 0x28
};

struct hkNativeResource : public hkResource {
    hkNativeResource(hkArray<char, hkContainerHeapAllocator> &, void *, const char *);
    virtual void callDestructors();
    virtual ~hkNativeResource();
    virtual const char * getName() const;
    virtual void * getContentsPointer(const char *, const hkTypeInfoRegistry *) const;
    virtual void getImportsExports(hkArray<hkResource::Import, hkContainerHeapAllocator> &, hkArray<hkResource::Export, hkContainerHeapAllocator> &) const;
    virtual const char * getContentsTypeName() const;
    hkArray<char, hkContainerHeapAllocator> m_data;  // 0x10
    void * m_contents;  // 0x20
    const char * m_contentsTypeName;  // 0x28
};

}  // namespace LOCALNAMESPACE

#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkxTextureInplace : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkxTextureInplace);
    static const hkClass &staticClass();
    hkxTextureInplace(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_data(flag), m_name(flag), m_originalFilename(flag) {}
    hkxTextureInplace();
    bool equals(const hkxTextureInplace *) const;
    static const hkInternalClassMember Members[];
    char m_fileType[4];
    hkArray<unsigned char, hkContainerHeapAllocator> m_data;
    hkStringPtr m_name;
    hkStringPtr m_originalFilename;
};

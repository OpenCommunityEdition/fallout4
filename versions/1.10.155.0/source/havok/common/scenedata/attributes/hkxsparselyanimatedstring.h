#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkxSparselyAnimatedString : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkxSparselyAnimatedString);
    static const hkClass &staticClass();
    hkxSparselyAnimatedString(hkFinishLoadedObjectFlag f) : hkReferencedObject(f), m_strings(f), m_times(f) {}
    hkxSparselyAnimatedString();
    static const hkInternalClassMember Members[];
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_strings;
    hkArray<float, hkContainerHeapAllocator> m_times;
};

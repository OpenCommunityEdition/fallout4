#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkxAnimatedQuaternion : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkxAnimatedQuaternion);
    static const hkClass &staticClass();
    hkxAnimatedQuaternion(hkFinishLoadedObjectFlag f) : hkReferencedObject(f), m_quaternions(f) {}
    hkxAnimatedQuaternion();
    static const hkInternalClassMember Members[];
    hkArray<float, hkContainerHeapAllocator> m_quaternions;
};

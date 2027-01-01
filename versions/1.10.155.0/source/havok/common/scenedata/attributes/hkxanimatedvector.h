#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/scenedata/attributes/hkxattribute.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkxAnimatedVector : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkxAnimatedVector);
    static const hkClass &staticClass();
    hkxAnimatedVector(hkFinishLoadedObjectFlag f) : hkReferencedObject(f), m_vectors(f) {}
    hkxAnimatedVector();
    static const hkInternalClassMember Members[];
    hkArray<float, hkContainerHeapAllocator> m_vectors;
    hkEnum<hkxAttribute::Hint, unsigned char> m_hint;
};

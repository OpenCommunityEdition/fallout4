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

class hkxAnimatedMatrix : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkxAnimatedMatrix);
    static const hkClass &staticClass();
    hkxAnimatedMatrix(hkFinishLoadedObjectFlag f) : hkReferencedObject(f), m_matrices(f) {}
    hkxAnimatedMatrix();
    static const hkInternalClassMember Members[];
    hkArray<float, hkContainerHeapAllocator> m_matrices;
    hkEnum<hkxAttribute::Hint, unsigned char> m_hint;
};

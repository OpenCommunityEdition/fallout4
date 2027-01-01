#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkxVertexFloatDataChannel : public hkReferencedObject {
public:
    enum VertexFloatDimensions {
        FLOAT,
        DISTANCE,
        ANGLE,
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkxVertexFloatDataChannel);
    static const hkClass &staticClass();
    hkxVertexFloatDataChannel(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_perVertexFloats(flag) {}
    hkxVertexFloatDataChannel();
    static const hkInternalClassMember Members[];
    hkArray<float, hkContainerHeapAllocator> m_perVertexFloats;
    hkEnum<VertexFloatDimensions, unsigned char> m_dimensions;
};

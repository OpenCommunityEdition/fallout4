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

class hkxAnimatedFloat : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkxAnimatedFloat);
    static const hkClass &staticClass();
    hkxAnimatedFloat(hkFinishLoadedObjectFlag f) : hkReferencedObject(f), m_floats(f) {}
    hkxAnimatedFloat();
    virtual const hkClass *getClassType() const;
    static const hkInternalClassMember Members[];
    hkArray<float, hkContainerHeapAllocator> m_floats;
    hkEnum<hkxAttribute::Hint, unsigned char> m_hint;
};

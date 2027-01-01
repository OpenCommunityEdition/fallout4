#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkbTransformVectorModifierInternalState : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkbTransformVectorModifierInternalState);
    hkbTransformVectorModifierInternalState(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    hkbTransformVectorModifierInternalState() {}
    static const hkInternalClassMember Members[0];
    hkVector4f m_vectorOut;  // 0x10
};

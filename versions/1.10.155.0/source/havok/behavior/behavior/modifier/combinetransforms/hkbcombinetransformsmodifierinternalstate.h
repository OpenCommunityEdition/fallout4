#pragma once
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkbCombineTransformsModifierInternalState : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkbCombineTransformsModifierInternalState);
    hkbCombineTransformsModifierInternalState(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    hkbCombineTransformsModifierInternalState() {}
    static const hkInternalClassMember Members[0];
    hkVector4f m_translationOut;  // 0x10
    hkQuaternionf m_rotationOut;  // 0x20
};

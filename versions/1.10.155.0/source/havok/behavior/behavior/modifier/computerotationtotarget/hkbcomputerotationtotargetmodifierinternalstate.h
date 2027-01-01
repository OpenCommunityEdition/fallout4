#pragma once
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkbComputeRotationToTargetModifierInternalState : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkbComputeRotationToTargetModifierInternalState);
    hkbComputeRotationToTargetModifierInternalState(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    hkbComputeRotationToTargetModifierInternalState() {}
    static const hkInternalClassMember Members[0];
    hkQuaternionf m_rotationOut;  // 0x10
};

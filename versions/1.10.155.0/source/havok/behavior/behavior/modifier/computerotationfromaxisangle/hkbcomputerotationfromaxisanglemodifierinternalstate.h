#pragma once
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkbComputeRotationFromAxisAngleModifierInternalState : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkbComputeRotationFromAxisAngleModifierInternalState);
    hkbComputeRotationFromAxisAngleModifierInternalState(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    hkbComputeRotationFromAxisAngleModifierInternalState() {}
    static const hkInternalClassMember Members[0];
    hkQuaternionf m_rotationOut;  // 0x10
};

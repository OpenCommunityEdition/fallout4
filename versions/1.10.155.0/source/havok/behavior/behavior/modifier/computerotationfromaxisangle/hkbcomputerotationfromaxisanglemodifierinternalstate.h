#pragma once
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkbComputeRotationFromAxisAngleModifierInternalState : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbComputeRotationFromAxisAngleModifierInternalState(hkFinishLoadedObjectFlag);
    hkbComputeRotationFromAxisAngleModifierInternalState();
    static const hkInternalClassMember Members[0];
    hkQuaternionf m_rotationOut;  // 0x10
};

#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkxCamera : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkxCamera);
    static const hkClass &staticClass();
    hkxCamera(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    hkxCamera();
    static const hkInternalClassMember Members[];
    hkVector4f m_from;
    hkVector4f m_focus;
    hkVector4f m_up;
    float m_fov;
    float m_far;
    float m_near;
    hkBool m_leftHanded;
};

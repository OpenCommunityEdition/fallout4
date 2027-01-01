#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkLocalFrame;
class hkQsTransformf;
class hkReferencedObject;
class hkVector4f;
class hkbContext;
class hkbRagdollInterface;
struct hkInternalClassMember;
struct hkbPoweredRagdollControlData;
struct hkbRigidBodyRagdollControlData;
namespace hkTrait { template <bool B> struct TraitBool; }

struct hkbConstraintSetup {
    enum Type {
        BALL_AND_SOCKET,
        RAGDOLL,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbConstraintSetup);
    static const hkClass & staticClass();
    char operator==(const hkTrait::TraitBool<1> &) const;
    hkbConstraintSetup(hkbConstraintSetup::Type type) : m_type(type) {}
    static const hkInternalClassMember Members[0];
    hkEnum<hkbConstraintSetup::Type, signed char> m_type;  // 0x0
};

struct hkbConstraintInstanceSetup {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbConstraintInstanceSetup);
    char operator==(const hkTrait::TraitBool<1> &) const;
    hkReferencedObject * m_rigidBodyA;  // 0x0
    hkReferencedObject * m_rigidBodyB;  // 0x8
    const hkLocalFrame * m_frame;  // 0x10
};

struct hkbRagdollControllerSetup {
    enum Type {
        POWERED = 1,
        RIGID_BODY,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbRagdollControllerSetup);
    static const hkClass & staticClass();
    char operator==(const hkTrait::TraitBool<1> &) const;
    hkbRagdollControllerSetup(hkbRagdollControllerSetup::Type type) : m_type(type) {}
    static const hkInternalClassMember Members[0];
    hkEnum<hkbRagdollControllerSetup::Type, signed char> m_type;  // 0x0
};

struct hkbRagdollControllerInstanceSetup {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbRagdollControllerInstanceSetup);
    char operator==(const hkTrait::TraitBool<1> &) const;
    const hkbContext * m_context;  // 0x0
    hkbRagdollInterface * m_ragdollInterface;  // 0x8
};

struct hkbRagdollControllerData {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbRagdollControllerData);
    char operator==(const hkTrait::TraitBool<1> &) const;
    union {
        const hkbPoweredRagdollControlData * m_poweredControlData;  // 0x0
        const hkbRigidBodyRagdollControlData * m_rigidBodyControlData;  // 0x0
    };
    signed char m_numControlDatas;  // 0x8
    const int * m_boneIndexToDataIndex;  // 0x10
    const float * m_boneWeights;  // 0x18
    const hkQsTransformf * m_poseLocalSpace;  // 0x20
    const hkQsTransformf * m_worldFromModel;  // 0x28
};

struct hkbShapeSetup {
    enum Type {
        CAPSULE,
        FILE,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbShapeSetup);
    static const hkClass & staticClass();
    char operator==(const hkTrait::TraitBool<1> &) const;
    hkbShapeSetup(hkFinishLoadedObjectFlag flag) : m_fileName(flag) {}
    hkbShapeSetup() : m_capsuleHeight(1.7f), m_capsuleRadius(0.4f), m_type(CAPSULE) {}
    static const hkInternalClassMember Members[0];
    float m_capsuleHeight;  // 0x0
    float m_capsuleRadius;  // 0x4
    hkStringPtr m_fileName;  // 0x8
    hkEnum<hkbShapeSetup::Type, signed char> m_type;  // 0x10
};

struct hkbRigidBodySetup {
    enum Type {
        INVALID = -1,
        KEYFRAMED,
        DYNAMIC,
        FIXED,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbRigidBodySetup);
    static const hkClass & staticClass();
    char operator==(const hkTrait::TraitBool<1> &) const;
    hkbRigidBodySetup(hkFinishLoadedObjectFlag flag) : m_shapeSetup(flag) {}
    hkbRigidBodySetup() : m_collisionFilterInfo(1), m_type(INVALID) {}
    static const hkInternalClassMember Members[0];
    unsigned int m_collisionFilterInfo;  // 0x0
    hkEnum<hkbRigidBodySetup::Type, signed char> m_type;  // 0x4
    hkbShapeSetup m_shapeSetup;  // 0x8
};

struct hkbCharacterControllerSetup {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbCharacterControllerSetup);
    static const hkClass & staticClass();
    char operator==(const hkTrait::TraitBool<1> &) const;
    hkbCharacterControllerSetup(hkFinishLoadedObjectFlag flag) : m_rigidBodySetup(flag), m_controllerCinfo(flag) {}
    hkbCharacterControllerSetup() {}
    static const hkInternalClassMember Members[0];
    hkbRigidBodySetup m_rigidBodySetup;  // 0x0
    hkRefPtr<hkReferencedObject> m_controllerCinfo;  // 0x20
};

struct hkbCharacterControllerInstanceSetup {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbCharacterControllerInstanceSetup);
    char operator==(const hkTrait::TraitBool<1> &) const;

    hkbCharacterControllerInstanceSetup(const hkQsTransformf &initialTransform, const hkVector4f &worldUp)
        : m_initialTransform(initialTransform), m_worldUp(worldUp) {}

    const hkbContext * m_context;  // 0x0
    const hkQsTransformf & m_initialTransform;  // 0x8
    const hkVector4f & m_worldUp;  // 0x10
};

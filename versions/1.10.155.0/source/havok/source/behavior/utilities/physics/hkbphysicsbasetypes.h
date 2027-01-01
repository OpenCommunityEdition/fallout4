#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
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
namespace hkTrait { template <int T> struct TraitBool; }

struct hkbConstraintSetup {
    enum Type {
        BALL_AND_SOCKET,
        RAGDOLL,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    char operator==(const hkTrait::TraitBool<1> &) const;
    hkbConstraintSetup(hkbConstraintSetup::Type);
    static const hkInternalClassMember Members[0];
    hkEnum<hkbConstraintSetup::Type, signed char> m_type;  // 0x0
};

struct hkbConstraintInstanceSetup {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    char operator==(const hkTrait::TraitBool<1> &) const;
    hkbRagdollControllerSetup(hkbRagdollControllerSetup::Type);
    static const hkInternalClassMember Members[0];
    hkEnum<hkbRagdollControllerSetup::Type, signed char> m_type;  // 0x0
};

struct hkbRagdollControllerInstanceSetup {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    char operator==(const hkTrait::TraitBool<1> &) const;
    const hkbContext * m_context;  // 0x0
    hkbRagdollInterface * m_ragdollInterface;  // 0x8
};

struct hkbRagdollControllerData {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    char operator==(const hkTrait::TraitBool<1> &) const;
    hkbShapeSetup(hkFinishLoadedObjectFlag);
    hkbShapeSetup();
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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    char operator==(const hkTrait::TraitBool<1> &) const;
    hkbRigidBodySetup(hkFinishLoadedObjectFlag);
    hkbRigidBodySetup();
    static const hkInternalClassMember Members[0];
    unsigned int m_collisionFilterInfo;  // 0x0
    hkEnum<hkbRigidBodySetup::Type, signed char> m_type;  // 0x4
    hkbShapeSetup m_shapeSetup;  // 0x8
};

struct hkbCharacterControllerSetup {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    char operator==(const hkTrait::TraitBool<1> &) const;
    hkbCharacterControllerSetup(hkFinishLoadedObjectFlag);
    hkbCharacterControllerSetup();
    static const hkInternalClassMember Members[0];
    hkbRigidBodySetup m_rigidBodySetup;  // 0x0
    hkRefPtr<hkReferencedObject> m_controllerCinfo;  // 0x20
};

struct hkbCharacterControllerInstanceSetup {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    char operator==(const hkTrait::TraitBool<1> &) const;
    hkbCharacterControllerInstanceSetup(const hkQsTransformf &, const hkVector4f &);
    const hkbContext * m_context;  // 0x0
    const hkQsTransformf & m_initialTransform;  // 0x8
    const hkVector4f & m_worldUp;  // 0x10
};

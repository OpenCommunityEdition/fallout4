#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/physics/contactpoint/hkcontactpoint.h"
#include "havok/physics/physics/dynamics/body/hknpbodyid.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
class hkVector4f;
class hknpFirstPersonGun;
class hknpFirstPersonGunBulletListener;
class hknpWorld;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkResult;
struct hknpBodyId;

class hknpFirstPersonGunBulletListener : public hkReferencedObject {
public:
    virtual void bulletCreatedCallback(hknpBodyId, hknpWorld *);
    virtual void bulletDeletedCallback(hknpBodyId, hknpWorld *);
    virtual void gunFiredCallback(const hkVector4f *, const hkVector4f *);
    virtual void gunStateChangedCallback(hknpFirstPersonGun *);
    HK_DECLARE_CLASS_ALLOCATOR(hknpFirstPersonGunBulletListener);
};

class hknpFirstPersonGun : public hkReferencedObject {
public:
    enum Type {
        WEAPON_TYPE_INVALID,
        WEAPON_TYPE_BALLGUN,
        WEAPON_TYPE_GRENADEGUN,
        WEAPON_TYPE_GRAVITYGUN,
        WEAPON_TYPE_MOUNTEDBALLGUN,
        WEAPON_TYPE_TWEAKERGUN,
        WEAPON_TYPE_MISSILEGUN,
        WEAPON_TYPE_RAYCASTGUN,
        WEAPON_TYPE_SPHEREGUN,
        WEAPON_TYPE_STICKYGUN,
        WEAPON_TYPE_NUM_TYPES,
    };
    enum KeyboardKey {
        KEY_F1 = 112,
        KEY_F2,
        KEY_F3,
        KEY_F4,
        KEY_F5,
        KEY_F6,
        KEY_F7,
        KEY_F8,
        KEY_F9,
        KEY_F10,
        KEY_F11,
        KEY_F12,
    };
    struct SweepSphereOut {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(SweepSphereOut);
        hkContactPoint m_contactPoint;
        unsigned int m_shapeKey;
        hknpBodyId m_body;
    };
    virtual void initGun(hknpWorld *) {}
    virtual void fireGun(hknpWorld *, const hkTransformf &) {}
    virtual void stepGun(float, hknpWorld *, hknpBodyId, const hkTransformf &, bool, bool) {}
    virtual void quitGun(hknpWorld *);
    virtual const char *getName() const;
    virtual void reset(hknpWorld *) {}
    HK_DECLARE_CLASS_ALLOCATOR(hknpFirstPersonGun);
    static const hkClass &staticClass();
    hknpFirstPersonGun(hkFinishLoadedObjectFlag);
    hknpFirstPersonGun();
    virtual ~hknpFirstPersonGun();
    static hkResult sweepSphere(const hknpWorld *, const hkVector4f &, float, const hkVector4f &, SweepSphereOut &, unsigned int);
    static void calcVelocityToTarget(const hkVector4f &, const hkVector4f &, const hkVector4f &, float, hkVector4f &);
    static const hkInternalClassMember Members[];
    hkEnum<Type, unsigned char> m_type;
    hkStringPtr m_name;
    hkEnum<KeyboardKey, unsigned char> m_keyboardKey;
    hkArray<hknpFirstPersonGunBulletListener *, hkContainerHeapAllocator> m_listeners;
    unsigned int m_collisionFilterInfo;
};

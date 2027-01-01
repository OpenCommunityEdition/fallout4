#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/physics/contactpoint/hkcontactpoint.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"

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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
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
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkContactPoint m_contactPoint;  // 0x0
        unsigned int m_shapeKey;  // 0x20
        hknpBodyId m_body;  // 0x24
    };
    virtual void initGun(hknpWorld *);
    virtual void fireGun(hknpWorld *, const hkTransformf &);
    virtual void stepGun(float, hknpWorld *, hknpBodyId, const hkTransformf &, bool, bool);
    virtual void quitGun(hknpWorld *);
    virtual const char * getName() const;
    virtual void reset(hknpWorld *);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpFirstPersonGun(hkFinishLoadedObjectFlag);
    hknpFirstPersonGun();
    virtual ~hknpFirstPersonGun();
    static hkResult sweepSphere(const hknpWorld *, const hkVector4f &, float, const hkVector4f &, hknpFirstPersonGun::SweepSphereOut &, unsigned int);
    static void calcVelocityToTarget(const hkVector4f &, const hkVector4f &, const hkVector4f &, float, hkVector4f &);
    static const hkInternalClassMember Members[0];
    hkEnum<hknpFirstPersonGun::Type, unsigned char> m_type;  // 0x10
    hkStringPtr m_name;  // 0x18
    hkEnum<hknpFirstPersonGun::KeyboardKey, unsigned char> m_keyboardKey;  // 0x20
    hkArray<hknpFirstPersonGunBulletListener *, hkContainerHeapAllocator> m_listeners;  // 0x28
    unsigned int m_collisionFilterInfo;  // 0x38
};

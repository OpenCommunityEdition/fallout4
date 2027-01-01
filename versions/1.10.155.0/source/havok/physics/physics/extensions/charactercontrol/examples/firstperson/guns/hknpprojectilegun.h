#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpfirstpersongun.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
class hknpGunProjectile;
class hknpProjectileGun;
class hknpWorld;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hknpBodyId;
struct hknpContactImpulseEvent;
struct hknpEvent;
struct hknpEventHandlerInput;

class hknpGunProjectile : public hkReferencedObject {
public:
    enum Flags {
        HIT_LISTENING = 4,
        HIT = 2,
        DESTROYED = 1,
    };
    virtual void onDestroy(hknpWorld *);
    virtual void onHit(hknpWorld *, const hknpContactImpulseEvent *);
    virtual void onUpdate(hknpWorld *, float);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpGunProjectile(hknpProjectileGun *, hknpBodyId);
    virtual ~hknpGunProjectile();
    bool isDestroyed() const;
    void destroy(hknpWorld *);
    bool wasHit() const;
    void clearHit();
    hknpBodyId getRigidBodyId() const;
    float getExistenceTime() const;
    bool isHitListening();
    void setHitListening(hknpWorld *, bool);
    void addToWorld(hknpWorld *);
    void removeFromWorld(hknpWorld *);
    void update(hknpWorld *, float);
    hknpProjectileGun * getGun() const;
    static void flyTrue(hknpWorld *, hknpBodyId, float, float);
private:
    void _destroyBody(hknpWorld *);
protected:
    hkFlags<hknpGunProjectile::Flags, unsigned char> m_flags;  // 0x10
    hknpBodyId m_bodyId;  // 0x14
    float m_existenceTime;  // 0x18
    hknpProjectileGun * m_gun;  // 0x20
};

class hknpProjectileGun : public hknpFirstPersonGun {
public:
    virtual void onGunFired(hknpWorld *, const hkTransformf &);
    virtual void onUpdate(float, hknpWorld *, hknpBodyId, const hkTransformf &, bool, bool);
protected:
    virtual void destroyAgedProjectiles(float);
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpProjectileGun(hkFinishLoadedObjectFlag);
    hknpProjectileGun(hknpWorld *);
    virtual ~hknpProjectileGun();
    virtual void stepGun(float, hknpWorld *, hknpBodyId, const hkTransformf &, bool, bool);
    virtual void fireGun(hknpWorld *, const hkTransformf &);
    virtual void reset(hknpWorld *);
    void onContactImpulseEvent(const hknpEventHandlerInput &, const hknpEvent &);
protected:
    void clearProjectiles();
    void removeDestroyedProjectiles();
    void updateProjectiles(float);
    void clearHitProjectiles();
    hknpGunProjectile * getFirstActiveProjectile() const;
    void addProjectile(hknpWorld *, hknpGunProjectile *);
public:
    static const hkInternalClassMember Members[0];
    int m_maxProjectiles;  // 0x40
    float m_reloadTime;  // 0x44
    float m_reload;  // 0x48
    hkArray<hknpGunProjectile *, hkContainerHeapAllocator> m_projectiles;  // 0x50
    hknpWorld * m_npWorld;  // 0x60
};

#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpfirstpersongun.h"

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
    virtual void onHit(hknpWorld *, const hknpContactImpulseEvent *) { m_flags.orWith(HIT); }
    virtual void onUpdate(hknpWorld *, float) {}
    HK_DECLARE_CLASS_ALLOCATOR(hknpGunProjectile);
    hknpGunProjectile(hknpProjectileGun *, hknpBodyId);
    virtual ~hknpGunProjectile();
    bool isDestroyed() const { return (m_flags.get() & 1) != 0; }
    void destroy(hknpWorld *);
    bool wasHit() const { return (m_flags.get() & HIT) != 0; }
    void clearHit() { m_flags.clear(HIT); }
    hknpBodyId getRigidBodyId() const { return m_bodyId; }
    float getExistenceTime() const { return m_existenceTime; }
    bool isHitListening() { return m_flags.anyIsSet(HIT_LISTENING) != 0; }
    void setHitListening(hknpWorld *, bool);
    void addToWorld(hknpWorld *);
    void removeFromWorld(hknpWorld *);
    void update(hknpWorld *, float);
    hknpProjectileGun *getGun() const;
    static void flyTrue(hknpWorld *, hknpBodyId, float, float);
private:
    void _destroyBody(hknpWorld *);
protected:
    hkFlags<Flags, unsigned char> m_flags;
    hknpBodyId m_bodyId;
    float m_existenceTime;
    hknpProjectileGun *m_gun;
};

class hknpProjectileGun : public hknpFirstPersonGun {
public:
    virtual void onGunFired(hknpWorld *, const hkTransformf &) {}
    virtual void onUpdate(float, hknpWorld *, hknpBodyId, const hkTransformf &, bool, bool);
protected:
    virtual void destroyAgedProjectiles(float);
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpProjectileGun);
    static const hkClass &staticClass();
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
    hknpGunProjectile *getFirstActiveProjectile() const;
    void addProjectile(hknpWorld *, hknpGunProjectile *);
public:
    static const hkInternalClassMember Members[];
    int m_maxProjectiles;
    float m_reloadTime;
    float m_reload;
    hkArray<hknpGunProjectile *, hkContainerHeapAllocator> m_projectiles;
    hknpWorld *m_npWorld;
};

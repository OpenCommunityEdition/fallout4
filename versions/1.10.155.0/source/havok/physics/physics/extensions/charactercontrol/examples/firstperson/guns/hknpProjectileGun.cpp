#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpfirstpersongun.h"
#include "havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpprojectilegun.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/hknptypes.h"

hknpGunProjectile::~hknpGunProjectile() {}

void hknpGunProjectile::destroy(hknpWorld *apHknpWorld) {
    if ((m_flags.get() & 1) == 0) {
        onDestroy(apHknpWorld);
        m_flags.orWith(DESTROYED);
    }
}

void hknpGunProjectile::removeFromWorld(hknpWorld *apHknpWorld) {
    if (m_bodyId.value() != 0x7FFFFFFF) {
        apHknpWorld->removeBodies(&m_bodyId, 1, hknpActivationMode::ACTIVATE);
        m_bodyId = 0x7FFFFFFF;
    }
}

void hknpGunProjectile::onDestroy(hknpWorld *apHknpWorld) {
    _destroyBody(apHknpWorld);
}

void hknpGunProjectile::_destroyBody(hknpWorld *apHknpWorld) {
    if (m_bodyId.value() != 0x7FFFFFFF) {
        removeFromWorld(apHknpWorld);
        m_bodyId = 0x7FFFFFFF;
    }
}

void hknpGunProjectile::update(hknpWorld *apHknpWorld, float afValue) {
    if ((m_flags.get() & 1) == 0) {
        m_existenceTime = afValue + m_existenceTime;
        onUpdate(apHknpWorld, afValue);
    }
}

hknpProjectileGun::hknpProjectileGun(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) : hknpFirstPersonGun(aFinishLoadedObjectFlag) {}

void hknpProjectileGun::destroyAgedProjectiles(float time) {
    int n = m_projectiles.getSize();
    for (int i = 0; i < n; ++i) {
        hknpGunProjectile *pGunProjectile = m_projectiles[i];
        if (time < pGunProjectile->getExistenceTime())
            pGunProjectile->destroy(m_npWorld);
    }
}

void hknpProjectileGun::updateProjectiles(float deltaTime) {
    int count = m_projectiles.getSize();
    for (int i = 0; i < count; ++i)
        m_projectiles[i]->update(m_npWorld, deltaTime);
}

void hknpProjectileGun::removeDestroyedProjectiles() {
    int numProjectiles = m_projectiles.getSize();
    for (int i = 0; i < numProjectiles; ++i) {
        hknpGunProjectile *projectile = m_projectiles[i];
        if (projectile->isDestroyed()) {
            projectile->removeReference();
            m_projectiles.removeAt(i);
            --numProjectiles;
            --i;
        }
    }
}

void hknpProjectileGun::addProjectile(hknpWorld *apHknpWorld, hknpGunProjectile *apHknpGunProjectile) {
    apHknpGunProjectile->addReference();
    m_projectiles.pushBack(apHknpGunProjectile);
    apHknpGunProjectile->addToWorld(apHknpWorld);
}

void hknpProjectileGun::fireGun(hknpWorld *apHknpWorld, const hkTransformf &arTransformf) {
    if (0.0f >= m_reload) {
        m_reload = m_reloadTime;
        onGunFired(apHknpWorld, arTransformf);
    }
}

void hknpProjectileGun::stepGun(float afValue, hknpWorld *apHknpWorld, hknpBodyId aHknpBodyId, const hkTransformf &arTransformf,
                                bool abValue, bool abValue2) {
    if (m_reload > 0.0f)
        m_reload -= afValue;
    onUpdate(afValue, apHknpWorld, aHknpBodyId, arTransformf, abValue, abValue2);
}

void hknpProjectileGun::onUpdate(float afValue, hknpWorld *apHknpWorld, hknpBodyId aHknpBodyId, const hkTransformf &arTransformf,
                                 bool abValue, bool abValue2) {
    updateProjectiles(afValue);
    clearHitProjectiles();
    removeDestroyedProjectiles();
}

void hknpProjectileGun::reset(hknpWorld *apHknpWorld) {
    clearProjectiles();
}

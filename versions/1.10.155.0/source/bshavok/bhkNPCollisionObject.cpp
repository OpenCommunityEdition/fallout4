#include "bshavok/bhknpcollisionobject.h"
#include "bshavok/bhkphysicssystem.h"
#include "bshavok/bhkworld.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertiesid.h"

bhkNPCollisionObject::bhkNPCollisionObject(unsigned int auiSystemBodyIdx, bhkPhysicsSystem &arSystem) : spSystem(&arSystem),
                                           uiSystemBodyIdx(auiSystemBodyIdx) {
    SetReset(false);
    SetSyncOnUpdate(true);
}

void bhkNPCollisionObject::hktoNiTransform() {}

void bhkNPCollisionObject::NitohkTransform() {}

void bhkNPCollisionObject::ClearVelocities() {}

namespace CreateNS_bhkNPCollisionObject {

NiObject *Create() {
    return bhkNPCollisionObject::CreateObject();
}

}  // namespace CreateNS_bhkNPCollisionObject

void bhkNPCollisionObject::CopyMembers(bhkNPCollisionObject *apDest, NiCloningProcess &arCloneData) {
    NiCollisionObject::CopyMembers(apDest, arCloneData);
    apDest->m_uFlags = m_uFlags;
    if (spSystem) {
        NiObject *pCreateClone = spSystem->CreateClone(arCloneData);
        apDest->spSystem = static_cast<bhkPhysicsSystem *>(pCreateClone);
        apDest->uiSystemBodyIdx = uiSystemBodyIdx;
    }
}

void bhkNPCollisionObject::RemoveFromWorld() {
    if (spSystem)
        spSystem->RemoveFromWorld();
}

bhkNPCollisionObject *bhkNPCollisionObject::Getbhk(const hknpBody &arBody) {
    return reinterpret_cast<bhkNPCollisionObject *>(arBody.m_userData);
}

bhkNPCollisionObject *bhkNPCollisionObject::GetbhkNPCollisionObject(NiAVObject *apObj) {
    if (apObj && apObj->GetCollisionObject())
        return apObj->GetCollisionObject()->IsbhkNPCollisionObject();
    return 0;
}

const hknpShape *bhkNPCollisionObject::GetShape() const {
    if (spSystem->getWorld())
        return GetBody()->m_shape;
    return spSystem->GetBodyCinfo(uiSystemBodyIdx).m_shape;
}

const hknpBSWorld *bhkNPCollisionObject::GetWorld() const {
    if (spSystem)
        return spSystem->getWorld();
    return 0;
}

hknpBSWorld *bhkNPCollisionObject::AccessWorld() const {
    if (spSystem)
        return spSystem->accessWorld();
    return 0;
}

bhkNPCollisionObject *bhkNPCollisionObject::IsbhkNPCollisionObject() {
    return this;
}

void bhkNPCollisionObjectUnlinked::ClearSceneGraphObject() {
    m_pkSceneObject = 0;
}

void bhkNPCollisionObject::ForceNoSync() {
    m_uFlags.SetBit(true, 192);
    NiUpdateData kUpdateData;
    UpdateWorldData(kUpdateData);
    m_uFlags.SetBit(false, 64);
    m_uFlags.SetBit((static_cast<unsigned __int64>(m_uFlags) & DISMEMBERED_LIMB) != 0, 128);
}

void bhkNPCollisionObject::LockMotionImpl() {
    SetMotionType(hknpMotionPropertiesId::PRESET_KEYFRAMED);
}

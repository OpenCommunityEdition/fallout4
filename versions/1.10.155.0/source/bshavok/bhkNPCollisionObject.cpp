#include "bscore/bsassert.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bshavok/bhkphysicssystem.h"
#include "bshavok/bhkworld.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotion.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionid.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertiesid.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#ifdef BETAVERSION
#include <ctype.h>
#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/collide/hknpcollisionflags.h"
#endif

#undef BS_FILE
#define BS_FILE "bhkNPCollisionObject.cpp"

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

namespace {

#ifdef BETAVERSION
void WriteBodyFlag(const hknpBody &arBody, hknpCollisionFlags::Enum aeFlag, const char *apStrCat, char *apStringOut,
                   unsigned __int64 auiStringOutLen) {
    if ((arBody.m_flags.get() & aeFlag) != 0) {
        if (strlen(apStringOut) != 0)
            strcat_s(apStringOut, auiStringOutLen, " | ");
        strcat_s(apStringOut, auiStringOutLen, apStrCat);
    }
}
#endif

}  // namespace

void bhkNPCollisionObject::RemoveFromWorld() {
    BSASSERT(525, spSystem != 0, "Bad (nullptr) system found in collision object.");
    if (spSystem)
        spSystem->RemoveFromWorld();
}

hknpBodyId bhkNPCollisionObject::GetBodyId() const {
    return spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId(hknpBodyId::INVALID);
}

bhkNPCollisionObject *bhkNPCollisionObject::Getbhk(const hknpBody &arBody) {
    return reinterpret_cast<bhkNPCollisionObject *>(arBody.m_userData);
}

bhkNPCollisionObject *bhkNPCollisionObject::Getbhk(const hknpBSWorld *apWorld, const hknpBodyId &aBodyId) {
    if (!apWorld || aBodyId.value() == 0x7FFFFFFF)
        return 0;
    return reinterpret_cast<bhkNPCollisionObject *>(const_cast<hknpBSWorld *>(apWorld)->getBody(aBodyId).m_userData);
}

bhkNPCollisionObject *bhkNPCollisionObject::GetbhkNPCollisionObject(NiAVObject *apObj) {
    if (apObj && apObj->GetCollisionObject())
        return apObj->GetCollisionObject()->IsbhkNPCollisionObject();
    return 0;
}

bool bhkNPCollisionObject::GetCenterOfMassInWorld(hkVector4f &arCenterOfMass) const {
    bool bResult = false;
    if (spSystem->getWorld()) {
        bhkPhysicsSystem *pSystem = spSystem;
        const hknpMotion &motion = const_cast<hknpBSWorld *>(pSystem->getWorld())->getMotion(GetBody()->m_motionId);
        arCenterOfMass = motion.getCenterOfMassInWorld();
        bResult = true;
    }
    return bResult;
}

bool bhkNPCollisionObject::IsCompoundBody() const {
    bool compoundBody = false;
    if (spSystem) {
        if (spSystem->getWorld() && GetBody()) {
            const hknpBody *pbody = GetBody();
            compoundBody = pbody->m_nextAttachedBodyId != pbody->m_id && pbody->m_nextAttachedBodyId.isValid();
        } else {
            hknpMotionId motionId = spSystem->GetBodyCinfo(uiSystemBodyIdx).m_motionId;
            if (motionId.isValid()) {
                unsigned int numBodies = spSystem->GetNumBodies();
                for (unsigned int ui = 0; ui < numBodies && !compoundBody; ++ui) {
                    if (ui != uiSystemBodyIdx)
                        compoundBody = spSystem->GetBodyCinfo(ui).m_motionId == motionId;
                }
            }
        }
    }
    return compoundBody;
}

const hknpShape *bhkNPCollisionObject::GetShape() const {
    if (spSystem->getWorld())
        return GetBody()->m_shape;
    return spSystem->GetBodyCinfo(uiSystemBodyIdx).m_shape;
}

const hknpBSWorld *bhkNPCollisionObject::GetWorld() const {
    BSASSERT(1004, spSystem != 0, "");
    if (spSystem)
        return spSystem->getWorld();
    return 0;
}

hknpBSWorld *bhkNPCollisionObject::AccessWorld() const {
    BSASSERT(1011, spSystem != 0, "");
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

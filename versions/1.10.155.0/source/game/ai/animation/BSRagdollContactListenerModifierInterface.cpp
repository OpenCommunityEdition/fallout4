#include "bscore/bsspinlock.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bsmain/bspointerhandle.h"
#include "bsshader/bsfadenode.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/animation/bsragdollcontactlistenermodifierinterface.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "shared/extradata/extradatalist.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace {

BSSpinLock QueueLock;

bool ShouldBodiesCollide(const hknpBody &arRagdollBody, const hknpBody &arOtherBody) {
    bhkNPCollisionObject *pragdollColObj = bhkNPCollisionObject::Getbhk(arRagdollBody);
    bhkNPCollisionObject *potherColObj = bhkNPCollisionObject::Getbhk(arOtherBody);
    NiAVObject *pAVObject = pragdollColObj ? BSFadeNode::FindParentFadeNode(pragdollColObj->GetSceneGraphObject()) : 0;
    NiAVObject *pOtherAVObject = potherColObj ? BSFadeNode::FindParentFadeNode(potherColObj->GetSceneGraphObject()) : 0;
    bool bodiesShouldCollide = true;
    if (pAVObject && pOtherAVObject && pAVObject == pOtherAVObject) {
        bodiesShouldCollide = false;
    } else if (potherColObj && potherColObj->IsTrigger()) {
        bodiesShouldCollide = false;
    } else {
        TESObjectREFR *potherRefr = TESObjectREFR::FindReferenceFor3D(pAVObject);
        TESObjectREFR *pragdollRefr = TESObjectREFR::FindReferenceFor3D(pOtherAVObject);
        if (!(!potherRefr || !pragdollRefr || pragdollRefr == potherRefr)) {
            if (pragdollRefr->QExtra().HasExtra(EXTRA_ITEMDROPPER))
                bodiesShouldCollide = pragdollRefr->QExtra().GetItemDropper() != potherRefr->GetHandle();
        }
    }
    return bodiesShouldCollide;
}

}  // namespace

BSRagdollContactListenerModifierInterface::~BSRagdollContactListenerModifierInterface() {}

void BSRagdollContactListenerModifierInterface::ProcessQueue() {}

bool BSRagdollContactListenerModifierInterface::ShouldBodiesCollideImpl(unsigned int uiCollisionFilterInfoA,
                                                                        unsigned int uiCollisionFilterInfoB) {
    return ((uiCollisionFilterInfoA ^ uiCollisionFilterInfoB) & ~0xFFFF) != 0;
}

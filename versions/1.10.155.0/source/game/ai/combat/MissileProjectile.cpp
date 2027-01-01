#include "game/ai/combat/missileprojectile.h"
#include "game/ai/combat/projectile.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "shared/tesforms/world/tesobjectrefr.h"

bool MissileProjectile::IsMissileProjectile() const {
    return true;
}

bool MissileProjectile::GetAllowMovement() const {
    bool r = Projectile::GetAllowMovement();
    if (!r) {
        if (eImpactResult != IR_IMPALE)
            return r;
    }
    return true;
}

void MissileProjectile::InitializeImpl() {
}

void MissileProjectile::Process3D() {
    NiAVObject *pav = Get3D();
    if (pav) {
        for (const NiRTTI *pkTmp = pav->GetRTTI(); pkTmp; pkTmp = pkTmp->GetBaseRTTI()) {
            if (pkTmp == &NiNode::ms_RTTI) {
                pav->SetAppCulled(false);
                return;
            }
        }
    }
}

void MissileProjectile::InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    Projectile::InitLoadGame(apLoadGameBuffer);
}

void MissileProjectile::FinishLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    Projectile::FinishLoadGame(apLoadGameBuffer);
    if (Get3D())
        Initialize3D();
    else
        bWaitingToInitialize3D = true;
}

bool MissileProjectile::DetachHavok(NiAVObject *ap3d) {
    return Projectile::DetachHavok(ap3d);
}

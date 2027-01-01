#include "bshavok/bhknpcollisionobject.h"
#include "bsmain/queuedfiles.h"
#include "game/ai/combat/coneprojectile.h"
#include "game/ai/combat/projectile.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/collide/shape/convex/sphere/hknpsphereshape.h"
#include "shared/ai/actorcause.h"
#include "shared/extradata/extradatalist.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/world/tesobjectrefr.h"

ConeProjectile::ConeProjectile(const ProjectileLaunchData &arLaunchData) : Projectile(arLaunchData), eImpactResult(IR_NONE),
    fEnvironmentTimer(0.0f), fConeAngleTangent(0.0f), fInitialCollisionSphereRadius(0.0f) {
    SetFormType(PCON_ID);
    Origin = arLaunchData.Origin;
}

bool ConeProjectile::GetKillOnCollision() const {
    return false;
}

void ConeProjectile::Process3D() {
    const NiRTTI *pkTmp;
    NiAVObject *pav = Get3D();
    if (pav && (pkTmp = pav->GetRTTI(), pkTmp != 0)) {
        do {
            if (pkTmp == &NiNode::ms_RTTI) {
                pav->SetAppCulled(false);
                return;
            }
            pkTmp = pkTmp->GetBaseRTTI();
        } while (pkTmp);
    }
}

void ConeProjectile::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    Projectile::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveDataEndian(&eImpactResult, sizeof(eImpactResult), sizeof(eImpactResult), 0);
    apSaveGameBuffer->SaveData(&fConeAngleTangent, sizeof(fConeAngleTangent), 0);
    apSaveGameBuffer->SaveData(&fInitialCollisionSphereRadius, sizeof(fInitialCollisionSphereRadius), 0);
    apSaveGameBuffer->SaveData(&fEnvironmentTimer, sizeof(fEnvironmentTimer), 0);
    apSaveGameBuffer->SaveData(&Origin, sizeof(Origin), 0);
}

void ConeProjectile::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    Projectile::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(&eImpactResult), 4);
    apLoadGameBuffer->LoadData(&fConeAngleTangent, 4);
    apLoadGameBuffer->LoadData(&fInitialCollisionSphereRadius, 4);
    apLoadGameBuffer->LoadData(&fEnvironmentTimer, 4);
    apLoadGameBuffer->LoadData(&Origin, 12);
}

void ConeProjectile::InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    Projectile::InitLoadGame(apLoadGameBuffer);
}

void ConeProjectile::FinishLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    Projectile::FinishLoadGame(apLoadGameBuffer);
}

#include "bscore/bstevent.h"
#include "bshavok/bhkcollisionquery.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bsmain/bsprocedurallightningcontroller.h"
#include "bsmain/queuedfiles.h"
#include "bsmain/xinisetting.h"
#include "game/ai/combat/beamprojectile.h"
#include "game/ai/combat/beamprojectile.local.h"
#include "game/ai/combat/projectile.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/gamebryoenums.h"
#include "shared/ai/actorcause.h"
#include "shared/extradata/extradatalist.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace ScaleBeamUtil { void ScaleYRotation(NiAVObject &arGeometry, float afScale); }
namespace ScaleBeamUtil { void UpdateBound(BSGeometry &, float); }

namespace {

RegisterProceduralGeomFunctor::RegisterProceduralGeomFunctor(BeamProjectile *apProj) : pProjectile(apProj) {}

SettingT<INISettingCollection> cBeamMaxRaycastResults("cBeamProjectileMaxRaycastResults:Combat", static_cast<char>(5));

}  // namespace

BeamProjectile::BeamProjectile() : fBaseModelLength(0.0f), bTransformSet(false), bQueueUncull(false), bDealtDamage(false) {
    SetFormType(PBEA_ID);
}

bool BeamProjectile::IsBeamProjectile() const {
    return true;
}

bool BeamProjectile::GetKillOnCollision() const {
    return false;
}

void BeamProjectile::PostLoad3D(NiAVObject *ap3D) {
    if (ap3D)
        ap3D->SetAppCulled(true);
}

namespace ScaleBeamUtil {

UpdateGeometryBoundFunc::UpdateGeometryBoundFunc(float afScale) : fScale(afScale) {}

BSVisit::BSVisitControl UpdateGeometryBoundFunc::operator()(BSGeometry *apGeometry) {
    if (!apGeometry->IsParticlesGeom())
        UpdateBound(*apGeometry, fScale);
    return BSVisit::Continue;
}

}  // namespace ScaleBeamUtil

void BeamProjectile::ScaleBeam3D(NiAVObject *ap3D) {
    float fbaseLength = FindBeamLength(ap3D);
    if (fbaseLength > 0.0f && ap3D) {
        float fValue = QRange();
        fValue /= fbaseLength;
        ScaleBeamUtil::ScaleYRotation(*ap3D, fValue);
    }
}

BSEventNotifyControl BeamProjectile::ProcessEvent(const BSProceduralGeomEvent &, BSTEventSource<BSProceduralGeomEvent> *) {
    BeamProjectile *obj = this;
    NiAVObject *pAVObject = obj->Get3D();
    float fbaseLength = obj->FindBeamLength(pAVObject);
    if (fbaseLength > 0.0f && pAVObject) {
        float fValue = obj->QRange() / fbaseLength;
        ScaleBeamUtil::ScaleYRotation(*pAVObject, fValue);
    }
    return Continue;
}

void BeamProjectile::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    Projectile::SaveGame(apSaveGameBuffer);
}

void BeamProjectile::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    Projectile::LoadGame(apLoadGameBuffer);
}

void BeamProjectile::InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    Projectile::InitLoadGame(apLoadGameBuffer);
}

void BeamProjectile::FinishLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    Projectile::FinishLoadGame(apLoadGameBuffer);
}

void BeamProjectile::Revert(BGSLoadFormBuffer *apLoadGameBuffer) {
    Projectile::Revert(apLoadGameBuffer);
}

bool BeamProjectile::GetCastResultValid() const {
    return hCastResult.IsValid();
}

void BeamProjectile::Relaunch() {
    Projectile::Relaunch();
    bDealtDamage = false;
}

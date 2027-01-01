#include "bsmain/xinisetting.h"
#include "game/ai/combat/beamprojectile.h"
#include "game/ai/combat/beamprojectile.local.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/gamebryoenums.h"

namespace ScaleBeamUtil { void UpdateBound(BSGeometry &, float); }

namespace {

RegisterProceduralGeomFunctor::RegisterProceduralGeomFunctor(BeamProjectile *apProj) : pProjectile(apProj) {}

SettingT<INISettingCollection> cBeamMaxRaycastResults("cBeamProjectileMaxRaycastResults:Combat", static_cast<char>(5));

}  // namespace

namespace ScaleBeamUtil {

UpdateGeometryBoundFunc::UpdateGeometryBoundFunc(float afScale) : fScale(afScale) {}

BSVisit::BSVisitControl UpdateGeometryBoundFunc::operator()(BSGeometry *apGeometry) {
    if (!apGeometry->IsParticlesGeom())
        UpdateBound(*apGeometry, fScale);
    return BSVisit::Continue;
}

}  // namespace ScaleBeamUtil

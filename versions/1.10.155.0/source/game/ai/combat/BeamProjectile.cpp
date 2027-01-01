#include "bsmain/xinisetting.h"
#include "game/ai/combat/beamprojectile.h"
#include "game/ai/combat/beamprojectile.local.h"

namespace {

RegisterProceduralGeomFunctor::RegisterProceduralGeomFunctor(BeamProjectile *apProj) : pProjectile(apProj) {}

SettingT<INISettingCollection> cBeamMaxRaycastResults("cBeamProjectileMaxRaycastResults:Combat", static_cast<char>(5));

}  // namespace

namespace ScaleBeamUtil {

UpdateGeometryBoundFunc::UpdateGeometryBoundFunc(float afScale) : fScale(afScale) {}

}  // namespace ScaleBeamUtil

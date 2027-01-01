#include "bsmenu/idebugtext.h"
#include "game/debug/debugtextpages/debugtextprojectile.h"
#include "game/debug/debugtextpages/debugtextprojectile.local.h"
#include "shared/tesforms/objects/bgsprojectile.h"
#include "shared/tesforms/world/tesobjectrefr.h"

int DebugTextProjectile::GetNumSubPages() {
    return 3;
}

IMPLEMENT_DEBUG_TEXT_PAGE(DebugTextProjectile, "Projectile")

DebugTextProjectile::DebugTextProjectile(TESObjectREFR *apSelectedReference) {
    if (apSelectedReference)
        hSelectedRefHandle = apSelectedReference->GetHandle();
}

const char *RenderProjectileFunctor::GetProjectileTypeName(BGSProjectile *apProjectileBase) {
    const char *pcresult = "<Unknown Type>";
    switch (apProjectileBase->GetMotionType()) {
    case BGSProjectile::MOTION_MISSILE:
        pcresult = "Missile";
        break;
    case BGSProjectile::MOTION_GRENADE:
        pcresult = "Grenade";
        break;
    case BGSProjectile::MOTION_BEAM:
        pcresult = "Beam";
        break;
    case BGSProjectile::MOTION_FLAMETHROWER:
        pcresult = "Flame";
        break;
    case BGSProjectile::MOTION_CONE:
        pcresult = "Cone";
        break;
    case BGSProjectile::MOTION_BARRIER:
        pcresult = "Barrier";
        break;
    case BGSProjectile::MOTION_ARROW:
        pcresult = "Arrow";
        break;
    }
    return pcresult;
}

RenderProjectileFunctor::RenderProjectileFunctor(IDebugText *apDebugText) : pDebugText(apDebugText) {
}

RenderHazardFunctor::RenderHazardFunctor(IDebugText *apDebugText) : pDebugText(apDebugText), uiDisabledCount(0) {
}

unsigned int RenderHazardFunctor::QDisabledCount() const {
    return uiDisabledCount;
}

RenderExplosionFunctor::RenderExplosionFunctor(IDebugText *apDebugText) : pDebugText(apDebugText) {
}

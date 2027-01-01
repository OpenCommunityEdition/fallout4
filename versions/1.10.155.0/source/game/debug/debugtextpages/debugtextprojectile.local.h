#pragma once
#include "bscore/bscoretypes.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "game/ai/combat/explosion.h"
#include "game/ai/combat/hazard.h"
#include "game/ai/combat/projectile.h"
#include "shared/misc/handlemanager.h"

class BGSProjectile;
class IDebugText;

enum SUB_PAGES_PROJECTILE {
    SUB_PAGE_PROJECTILES,
    SUB_PAGE_HAZARDS,
    SUB_PAGE_EXPLOSIONS,
    SUB_PAGE_PROJECTILE_COUNT,
};

class RenderProjectileFunctor {
public:
    static const char *GetProjectileTypeName(BGSProjectile *apProjectileBase);
    RenderProjectileFunctor(IDebugText *apDebugText);
    BSContainer::ForEachResult operator()(const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,
                                        HandleManager> > &aspProjectile) const;
private:
    IDebugText *pDebugText;
};

class RenderHazardFunctor {
public:
    RenderHazardFunctor(IDebugText *apDebugText);
    unsigned int QDisabledCount() const;
    BSContainer::ForEachResult operator()(BSPointerHandle<Hazard>);
private:
    IDebugText *pDebugText;
    unsigned int uiDisabledCount;
};

class RenderExplosionFunctor {
public:
    RenderExplosionFunctor(IDebugText *apDebugText);
    BSContainer::ForEachResult operator()(BSPointerHandle<Explosion>);
private:
    IDebugText *pDebugText;
};

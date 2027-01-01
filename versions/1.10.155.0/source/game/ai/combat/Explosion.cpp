#include "bscore/bsautolock.h"
#include "bscore/bscoremath.inl"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstimer.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/explosion.h"
#include "game/ai/combat/explosion.local.h"
#include "game/ai/playercharacter.h"
#include "game/magic/magiccaster.h"
#include "game/magic/nonactormagiccaster.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actorcause.h"
#include "shared/distantterrain/bgsterrainmanager.h"
#include "shared/fileio/tes.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/bgsexplosion.h"
#include "shared/tesforms/objects/teslight.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesworldspace.h"

static IExplosionFactory *pExplosionFactoriesA[2];
static bool bExplosionFactoriesInitialized = false;
extern bool bExplosionFactoriesInitialized;
extern IExplosionFactory *pExplosionFactoriesA[2];

SettingT<GameSettingCollection> iExplosionDebug("iExplosionDebug", 0);
SettingT<INISettingCollection> fDebrisDecalTimer("fDebrisDecalTimer:Decals", 2.0f);

namespace {

void InitializeFactories() {
    if (!bExplosionFactoriesInitialized) {
        bExplosionFactoriesInitialized = true;
        pExplosionFactoriesA[0] = 0;
        pExplosionFactoriesA[1] = 0;
    }
}

}  // namespace

IExplosionFactory *IExplosionFactory::GetFactory(unsigned char aucType) {
    if (!bExplosionFactoriesInitialized) {
        bExplosionFactoriesInitialized = true;
        pExplosionFactoriesA[0] = 0;
        pExplosionFactoriesA[1] = 0;
    }
    if (aucType < 2)
        return pExplosionFactoriesA[aucType];
    return 0;
}

void IExplosionFactory::RegisterFactory(unsigned char aucType, IExplosionFactory *apFactory) {
    if (!bExplosionFactoriesInitialized) {
        bExplosionFactoriesInitialized = true;
        pExplosionFactoriesA[0] = 0;
        pExplosionFactoriesA[1] = 0;
    }
    if (aucType < 2)
        pExplosionFactoriesA[aucType] = apFactory;
}

void Explosion::Manager::RemoveAll() {
    AutoMemContext tempMemContext(MC_GAME_EXPLOSION, false, __FILE__, __LINE__);
    BSAutoLock<BSSpinLock> lock(ManagerLock);
    while (listData.QSize())
        RemoveAtChecked(0);
}

void Explosion::Manager::AddTransientRef(TESObjectREFR &arRef, float afDelay) {
    BSAutoLock<BSSpinLock> lock(ManagerLock);
    TransientRefA.Add<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float>(arRef.GetHandle(), afDelay);
}

void Explosion::Manager::Update() {
    Update(appTimer.QDeltaSeconds());
}

Explosion *Explosion::IsExplosion() {
    return this;
}

const Explosion *Explosion::IsExplosion() const {
    return this;
}

void Explosion::AttachDistant() {
    NiAVObject *pav = Get3D();
    if (pav) {
        if (tes->GetWorldSpace()) {
            if (tes->GetWorldSpace()->GetTerrainManager(false)) {
                NiNode *pparent = BGSTerrainManager::GetLODRoot();
                if (pparent)
                    pparent->AttachChild(pav, true);
            }
        }
    }
}

namespace {

SettingT<INISettingCollection> fMaxLinearSpeedAfterExplosion("fMaxLinearSpeedAfterExplosion:Explosion", 2000.0f);

}  // namespace

void Explosion::PushActor(Actor *apTargetActor, float afExplosionPower) {
    if (apTargetActor) {
        AIProcess *pAIProcess = apTargetActor->GetCurrentAIProcess();
        if (pAIProcess) {
            if (afExplosionPower > 0.15f)
                pAIProcess->KnockExplosion(apTargetActor, GetLocationOnReference(), 0.0f);
        }
    }
}

void Explosion::UpdateLight() {
    if (spLight)
        spLight->SetDimmer(BSMAX(0.0f, (1.0f - fAge * 2.0f / f3dLifetime) * static_cast<BGSExplosion *>(GetObjectReference())->GetLight()->GetFade()));
}

void Explosion::InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    TESObjectREFR::InitLoadGame(apLoadGameBuffer);
    TESObjectCELL *pFlags = pParentCell;
    if (pFlags) {
        unsigned char uiBit = static_cast<unsigned char>(pFlags->GetFormFlags() >> 13) & 1;
        if (!uiBit)
            return;
    }
    Initialize();
}

void Explosion::FinishLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    TESObjectREFR::FinishLoadGame(apLoadGameBuffer);
    Explosion::Manager::QInstance().Add(this);
}

MagicCaster *Explosion::GetMagicCaster(MagicSystem::CastingSource) {
    return pCaster ? pCaster : 0;
}

BGSExplosion *Explosion::GetExplosionBase() {
    return static_cast<BGSExplosion *>(data.pObjectReference);
}

bool Explosion::GetAllowPromoteToPersistent() const {
    return false;
}

ActorCause *Explosion::GetActorCause() const {
    return spActorCause.GetPtr();
}

bool Explosion::OnAddCellPerformQueueReference(TESObjectCELL &) const {
    return false;
}

#include <float.h>
#include <math.h>
#include "bsaudio/bsaudiomanager.h"
#include "bsaudio/bssoundhandle.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/win32/bscoremath_win32.inl"
#include "bshavok/bhkcollisionfilterdefs.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bshavok/bhkworld.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/queuedfiles.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "game/ai/combat/projectile.h"
#include "game/ai/combat/projectile.local.h"
#include "game/magic/magiccaster.h"
#include "game/misc/main.h"
#include "game/misc/taskqueueinterface.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertiesid.h"
#include "shared/ai/actorcause.h"
#include "shared/fileio/tes.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/ikeywordformbase.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicitemtraversalfunctor.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/misc/bsmagicshaderparticles.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgsmaterialtype.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/objects/bgsprojectile.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern float fCellAppTime;
extern SettingT<GameSettingCollection> fArrowWobbleAmplitude;
extern SettingT<GameSettingCollection> fArrowWobbleCurve;
extern SettingT<GameSettingCollection> fArrowWobbleDuration;
extern SettingT<GameSettingCollection> fArrowWobblePeriod;
namespace DeferredDeleter { void Add(const BSPointerHandle<TESObjectREFR> &ahRef); }

SettingT<INISettingCollection> bProjectileDebug("bProjectileDebug:Combat", false);
SettingT<INISettingCollection> fProjectileDebugDuration("fProjectileDebugDuration:Combat", 5.0f);
SettingT<INISettingCollection> bVATSProjectileDebug("bVATSProjectileDebug:Combat", false);
SettingT<INISettingCollection> Projectile::fMostCommonRadius1S("fMostCommonProjectileCollisionRadius1:Combat", 2.0f);
SettingT<INISettingCollection> Projectile::fMostCommonRadius2S("fMostCommonProjectileCollisionRadius2:Combat", 5.0f);
SettingT<INISettingCollection> Projectile::fMostCommonRadius3S("fMostCommonProjectileCollisionRadius3:Combat", 10.0f);
SettingT<INISettingCollection> fProjectileNearMissDist("fProjectileNearMissDist:Combat", 400.0f);
SettingT<INISettingCollection> fProjectileMaxPenetration("fProjectileMaxPenetration:Combat", 120.0f);
SettingT<INISettingCollection> fProjectileDefaultWaterSplashSize("fProjectileDefaultWaterSplashSize:Combat", 10.0f);

namespace InventoryKill { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace InventoryKill

namespace InventoryKill {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

void NotifyOfInventoryKill(const Actor *apTarget, const Actor *apPlacer, const Projectile *apProjectile) {
    QEventSource().Notify(Event(apTarget, apPlacer, apProjectile));
}

}  // namespace InventoryKill

namespace {

void SetupActiveSound(BSSoundHandle &arHandle, const BGSSoundDescriptorForm &arSound, float afDistance) {
    if (!arHandle.IsValid())
        BSAudioManager::QInstance().GetSoundHandle(arHandle, arSound, afDistance, 16, 0);
}

SettingT<INISettingCollection> cImpactDecalMaxResults("cImpactDecalMaxResults:Combat", static_cast<char>(10));
const BSFixedString ProjectilePowerStr("iProjectilePower");
const BSFixedString ProjectilePowerStrFloat("fProjectilePower");

}  // namespace

bool Projectile::Manager::IsProjectileCellAttached(const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,
    HandleManager> > &aspProjectile) {
    Projectile *pProjectile = aspProjectile;
    if (pProjectile) {
        TESObjectCELL *pObjectCELL = pProjectile->pParentCell;
        if (pObjectCELL) {
            if (pObjectCELL->GetAttached())
                return true;
        }
    }
    return false;
}

void Projectile::Manager::DeleteProjectile(Projectile &arProjectile) {
    if (TESDataHandler::QInstance().IsFormIDCreated(arProjectile.GetFormID()) && !arProjectile.GetRefPersists()) {
        if (arProjectile.GetParentCell())
            arProjectile.GetParentCell()->RemoveReference(&arProjectile);
        TaskQueueInterface::GetInstance()->QueueSet3DNull(&arProjectile);
        DeferredDeleter::Add(arProjectile.GetHandle());
    }
}

void Projectile::Manager::Update(float aDelta) {
    RunAnimationsParams params;
    params.fDeltaTime = aDelta;
    params.fElapsedTime = 0.0f;
    params.pAnimJobList = 0;
    params.pPostRenderJobList = 0;
    Update(params);
}

void Projectile::Manager::RegisterForProjectileCreated(BSTEventSink<ProjectileBeginUpdateEvent> &arSink) {
    ProjectileCreatedSource.RegisterSink(&arSink);
}

void Projectile::Manager::UnregisterForProjectileCreated(BSTEventSink<ProjectileBeginUpdateEvent> &arSink) {
    ProjectileCreatedSource.UnregisterSink(&arSink);
}

void Projectile::Manager::AddWobbleControl(Projectile *apProjectile) {
    if (apProjectile)
        WobbleA.Add(apProjectile);
}

bool Projectile::WobbleControl::CalcWobble(float afPower, float &arfWobbleOut) const {
    static const float TWOPI = 6.2831855f;
    float fenvelope;
    if (afPower > 0.0f)
        fenvelope = fElapsedTime / (fArrowWobbleDuration.uValue.f * afPower);
    else
        fenvelope = 1.0f;
    float ftimepct = (1.0f - fenvelope) / (fArrowWobbleCurve.uValue.f + fenvelope) * (fArrowWobbleAmplitude.uValue.f * afPower) * fArrowWobbleCurve.uValue.f;
    bool bcontinue = ftimepct > 0.0f;
    arfWobbleOut = bcontinue ? BSSin(fElapsedTime / fArrowWobblePeriod.uValue.f * TWOPI) * ftimepct : 0.0f;
    return bcontinue;
}

bhkNPCollisionObject *Projectile::QCollisionController() const {
    return spCollisionObject;
}

bool Projectile::IsMissileProjectile() const {
    return false;
}

bool Projectile::IsGrenadeProjectile() const {
    return false;
}

bool Projectile::IsFlameProjectile() const {
    return false;
}

bool Projectile::IsBeamProjectile() const {
    return false;
}

bool Projectile::IsFogProjectile() const {
    return false;
}

bool Projectile::IsBarrierProjectile() const {
    return false;
}

void Projectile::Process3D() {
}

Projectile *Projectile::IsProjectile() {
    return this;
}

const Projectile *Projectile::IsProjectile() const {
    return this;
}

bool Projectile::IsMine() const {
    return false;
}

float Projectile::GetPowerSpeedMult() const {
    if (pSpell)
        return 1.0f;
    return fPower;
}

float Projectile::GetWeaponSpeedMult() const {
    return 1.0f;
}

ActorCause *Projectile::GetActorCause() const {
    return spActorCause;
}

void Projectile::ReportHavokDeactivation() {
}

MagicCaster *Projectile::GetMagicCaster(MagicSystem::CastingSource) {
    return DetermineMagicCaster();
}

bool Projectile::GetKillOnCollision() const {
    return true;
}

bool Projectile::ShouldBeLimited() const {
    return false;
}

bool Projectile::TargetsWholeBody() const {
    return false;
}

bool Projectile::GetAllowMovement() const {
    unsigned int uiValue = ImpactsA.QSize();
    if (uiValue) {
        if (!(static_cast<unsigned char>(uiFlags >> 38) & 1) || uiValue >= 3)
            return false;
    }
    return true;
}

float Projectile::GetSpeed() const {
    float sourceScale = static_cast<BGSProjectile *>(data.pObjectReference)->GetSpeed();
    float baseScale = const_cast<Projectile *>(this)->GetWeaponSpeedMult();
    return baseScale * sourceScale * fSpeedMult;
}

void Projectile::Kill() {
    bool b = (uiFlags >> 25 & 1) != 0;
    if (!b) {
        hSndHandle.ClearFollowedObject();
        NiAVObject *p3d = Get3D();
        if (p3d) {
            NiNode *pnode = p3d->IsNode();
            if (pnode && HasAddonFlags(pnode))
                RemoveMasterParticleAddonNodes(pnode);
        }
        SetDelete(true);
        if (!TESDataHandler::QInstance().IsFormIDCreated(GetFormID()))
            Disable();
        uiFlags |= 0x2000000;
        OnKill();
    }
}

void Projectile::OnKill() {
}

bool Projectile::HasKeyword(const BGSKeyword *apKeyword, const TBO_InstanceData *apData) const {
    MagicItem *node = pSpell;
    if (node && node->HasKeyword(apKeyword, 0))
        return true;
    return false;
}

bool Projectile::Load(TESFile *apFile) {
    return TESObjectREFR::Load(apFile);
}

void Projectile::AnimationsLoadedCallback(void *apProjectile) {
    if (apProjectile)
        static_cast<Projectile *>(apProjectile)->bAnimationsLoaded = true;
}

void Projectile::InitializeImpl() {
}

bool Projectile::GetProjectileArtReady() {
    bool bresult = (!spProjectileDBFiles && bArtRequested) || Get3D();
    if (!bresult) {
        if (!bArtRequested) {
            RequestArt();
        } else if (spProjectileDBFiles && bAnimationsLoaded && Load3D(false))
            bresult = true;
    }
    return bresult;
}

bool Projectile::Check3DLoaded() {
    unsigned char bit = static_cast<unsigned char>(uiFlags >> 8) & 1;
    if (bit)
        return true;
    unsigned char bit0b = static_cast<unsigned char>(GetFormFlags() >> 11) & 1;
    if (bit0b)
        return false;
    if (!data.pObjectReference)
        return false;
    if (!GetProjectileArtReady())
        return false;
    if (!GetMuzzleFlashReady())
        return false;
    if (pParticles && !pParticles->QReady())
        return false;
    if (!tes->IsCellLoaded(pParentCell, true))
        return false;
    unsigned char bit2a = static_cast<unsigned char>(uiFlags >> 42) & 1;
    if (bit2a)
        return false;
    TaskQueueInterface::GetInstance()->QueueProjectile3DLoaded(this);
    uiFlags |= 0x40000000000;
    return false;
}

bool Projectile::DetachHavok(NiAVObject *ap3d) {
    if (spCollisionObject) {
        if (spDroppedRefr)
            DropRef();
    }
    bhkNPCollisionObject *pNPCollisionObject = spCollisionObject;
    if (pNPCollisionObject)
        pNPCollisionObject->RemoveFromWorld();
    return TESObjectREFR::DetachHavok(ap3d);
}

void Projectile::UpdateInstant() {
    if (IsFlagSet(1))
        RunTargetPick();
}

void Projectile::Update3D(CELLJobs::AnimatedRefJobData &arData) {
    NiAVObject *p3d = Get3D();
    if (p3d) {
        if (arData.bAllowTransformUpdates) {
            NiUpdateData updatedata(fCellAppTime, 515);
            p3d->UpdateSelected(updatedata);
            arData.uiFlags = updatedata.QFlags() & 0x30000;
        } else {
            NiUpdateData kUpdateData(fCellAppTime, 513);
            kUpdateData.SetCamera(Main::WorldRootCamera());
            p3d->Update(kUpdateData);
        }
    }
}

void Projectile::Move(float afDeltaTime) {
    if (afDeltaTime > 0.0f) {
        bool noFlag = !(uiFlags >> 32 & 1);
        NiPoint3 velocity;
        GetLinearVelocity(velocity);
        NiPoint3 rdeltaMove(velocity.x * afDeltaTime, velocity.y * afDeltaTime, velocity.z * afDeltaTime);
        ApplyGravity(rdeltaMove, afDeltaTime);
        if (noFlag)
            uiFlags |= 0x100000000;
        Move(rdeltaMove);
    }
}

namespace {

ApplyTypedDamageFunctor::ApplyTypedDamageFunctor(TESObjectREFR *apTarget) : pTarget(apTarget) {}

}  // namespace

void Projectile::GetConeEndpoints(NiPoint3 *apPoints, int aiNumPoints, const NiPoint3 &arOrigin, float afHeading, float afLooking,
    float afSpread, float afRange, float afAngleOffset) {
    static const float TWOPI = 6.2831855f;
    for (int i = 0; i < aiNumPoints; ++i) {
        float fheading = 1.0f / aiNumPoints;
        float flooking = i * fheading * TWOPI + afAngleOffset;
        float fangle = sinf(flooking) * afSpread + afLooking;
        float fYaw = cosf(flooking) * afSpread + afHeading;
        float fCosPitch = cosf(fangle);
        NiPoint3 dir(sinf(fYaw) * fCosPitch, cosf(fYaw) * fCosPitch, -sinf(fangle));
        NiPoint3 kPoint = NiPoint3(dir.x * afRange, dir.y * afRange, dir.z * afRange) + arOrigin;
        apPoints[i] = kPoint;
    }
}

void Projectile::SetMovementDelta(const NiPoint3 &arDelta, bool abAddDistance) {
    MovementDirection = arDelta;
    float length = MovementDirection.UnitizeGetLength();
    fMovementDelta = length;
    if (abAddDistance) {
        length += fDistanceMoved;
        fDistanceMoved = length;
    }
}

void Projectile::StopCountdownSound() {
    hSndCountdown.Stop();
}

void Projectile::MoveHavok(bool) {
}

void Projectile::SetProjectileOrientation(const NiMatrix3 &aRot) {
    float fy;
    float fz;
    float fx;
    aRot.ToEulerAnglesZXY(fz, fx, fy);
    SetAngleOnReferenceZ(fz);
    float fmaxLookingDown = DEG_1 * 89.0f;
    if (fx < -fmaxLookingDown) {
        SetAngleOnReferenceX(-fmaxLookingDown);
    } else {
        if (fx <= fmaxLookingDown)
            fmaxLookingDown = fx;
        SetAngleOnReferenceX(fmaxLookingDown);
    }
}

void Projectile::HandleNew3D(NiAVObject *ap3D) {
    spCollisionObject->SetSceneGraphObject(ap3D);
    bhkWorld::EnableCollision(ap3D, false, true, false);
    unsigned __int64 uiValue = bhkWorld::SetMotion(ap3D, hknpMotionPropertiesId::PRESET_KEYFRAMED, true, false, true);
}

void Projectile::SetLooking(float afAngle) {
    float fmaxLookingDown = 89.0f * DEG_1;
    if (afAngle < -fmaxLookingDown) {
        SetAngleOnReferenceX(-fmaxLookingDown);
        return;
    }
    if (afAngle > fmaxLookingDown) {
        SetAngleOnReferenceX(fmaxLookingDown);
        return;
    }
    SetAngleOnReferenceX(afAngle);
}

void Projectile::SetHeading(float afAngle) {
    SetAngleOnReferenceZ(afAngle);
}

void Projectile::GetLinearVelocity(NiPoint3 &arVelocity) const {
    arVelocity = Velocity;
}

void Projectile::TurnOffTracer() {
    unsigned __int64 f = uiFlags;
    unsigned char c = f >> 4;
    if (c & 1) {
        uiFlags = f & 0xFFFFFFFFFFFFFFEF;
        Process3D();
    }
}

void Projectile::TurnOffParticles(bool abDetach) {
    NiAVObject *p3d = Get3D();
    if (p3d) {
        NiNode *pnode = p3d->IsNode();
        if (pnode && HasAddonFlags(pnode)) {
            if (abDetach)
                DetachAddonNodes(pnode);
            else
                RemoveMasterParticleAddonNodes(pnode);
        }
    }
}

unsigned int Projectile::ImpactData::GetMaterialID() const {
    if (pMaterialType)
        return pMaterialType->QMaterialID();
    return 0;
}

void Projectile::StopMainSound() {
    hSndHandle.Stop();
}

BSContainer::ForEachResult Projectile::KillAllFunctor::operator()(const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> > &aspProjectile) const {
    if (aspProjectile)
        aspProjectile->Kill();
    return BSContainer::Continue;
}

bool Projectile::IsEditorCreated() const {
    return !TESDataHandler::QInstance().IsFormIDCreated(GetFormID());
}

bool Projectile::IsPermanent() {
    return !TESDataHandler::QInstance().IsFormIDCreated(GetFormID());
}

bool Projectile::IsTriggerBoxCollisionLayer(COL_LAYER aeCollisionLayer) {
    bool bResult = false;
    if (aeCollisionLayer == L_TRIGGER || static_cast<unsigned int>(aeCollisionLayer - 23) <= 1)
        bResult = true;
    return bResult;
}

bool Projectile::GetAllowPromoteToPersistent() const {
    return false;
}

bool Projectile::OnAddCellPerformQueueReference(TESObjectCELL &) const {
    return false;
}

void Projectile::OnEnterTrigger() {
}

bool Projectile::GetStopMainSoundAfterImpact() const {
    return false;
}

bool Projectile::ShouldUseDesiredTarget() {
    return false;
}

BGSProjectile *Projectile::GetProjectileBase() const {
    return static_cast<BGSProjectile *>(data.pObjectReference);
}

COL_LAYER Projectile::GetCollisionLayer() const {
    return static_cast<BGSProjectile *>(data.pObjectReference)->GetCollisionLayer();
}

void Projectile::Relaunch() {
}

void Projectile::Reset() {
    uiFlags &= ~0x2000200;
    fExplosionTimer = FLT_MAX;
}

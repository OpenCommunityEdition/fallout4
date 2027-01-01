#pragma once
#include "bscore/bsstring.h"
#include "bshavok/bhkcollisionfilterdefs.h"
#include "bsmain/iomanagerdef.h"
#include "shared/formcomponents/bgsdestructibleobjectform.h"
#include "shared/formcomponents/bgspreloadable.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/tesforms/objects/tesobject.h"

class BGSCollisionLayer;
class BGSExplosion;
class BGSProjectile;
class BGSSoundDescriptorForm;
class BGSTextureSet;
class NiAVObject;
class QueuedFile;
class TBO_InstanceData;
class TESFile;
class TESObjectLIGH;
class TESObjectREFR;
class TESObjectWEAP;
struct BGSProjectileData;
template <class T> class BGSObjectInstanceT;
template <class T> class BSAutoQueuedResourceCollection;
template <class T> class NiPointer;
namespace AnimationSystemUtils { class TESModelAndAnimationHandles; }
namespace BSStreamer { class ScrapStreamer; }

struct BGSProjectileData {
    BGSProjectileData();
    void Initialize();
    void LoadFrom(const BSStreamer::ScrapStreamer &arStreamer);
    unsigned int iFlags;
    float fGravity;
    float fSpeed;
    float fRange;
    TESObjectLIGH *pLight;
    TESObjectLIGH *pMuzzleFlashLight;
    float fExplosionProximity;
    float fExplosionTimer;
    BGSExplosion *pExplosionType;
    BGSSoundDescriptorForm *pActiveSoundLoop;
    float fMuzzleFlashDuration;
    float fFadeOutTime;
    float fForce;
    BGSSoundDescriptorForm *pCountdownSound;
    BGSSoundDescriptorForm *pDeactivateSound;
    TESObjectWEAP *pDefaultWeaponSource;
    float fConeSpread;
    float fCollisionRadius;
    float fLifetime;
    float fRelaunchInterval;
    BGSTextureSet *pDecalData;
    BGSCollisionLayer *pCollisionLayer;
    BGSProjectile *pVATSProjectile;
    unsigned char ucTracerFrequency;
};

class BGSProjectile : public TESBoundObject, public TESFullName, public TESModel, public BGSPreloadable, public BGSDestructibleObjectForm {
public:
    enum BGSProjectileFlags {
        HITSCAN = 1,
        EXPLOSION,
        EXPLOSION_ALT_TRIGGER = 4,
        MUZZLE_FlASH = 8,
        BOUNCE_ON_IMPACT = 16,
        CAN_TURN_OFF = 32,
        CAN_PICKUP = 64,
        SUPERSONIC = 128,
        PINS_LIMBS = 256,
        PASS_SM_TRANSPARENT = 512,
        DISABLE_COMBAT_AIM_CORRECTION = 0x400,
        PENETRATES_GEOMETRY = 0x800,
        CONTINUOUS_UPDATE = 0x1000,
        SEEKS_TARGET = 0x2000,
        FIRST_MOTION_BIT = 16,
        MOTION_MISSILE = 0x10000,
        MOTION_GRENADE = 0x20000,
        MOTION_BEAM = 0x40000,
        MOTION_FLAMETHROWER = 0x80000,
        MOTION_CONE = 0x100000,
        MOTION_BARRIER = 0x200000,
        MOTION_ARROW = 0x400000,
        MOTIONTYPES = 0x7f0000,
    };
    BGSProjectile();
    virtual ~BGSProjectile();
    const BGSProjectileData *GetData() const { return &Data; }
    virtual void InitializeData();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    virtual void ClearData();
    virtual void Clone3D(TESObjectREFR *apRequester, NiPointer<NiAVObject> &arsp3d, bool aDeepCopy);
    virtual void UnClone3D(TESObjectREFR *apRequester);
    bool GetHitScan() const { return (Data.iFlags & HITSCAN) ? true : false; }
    bool GetHasExplosion() const { return (Data.iFlags & EXPLOSION) ? true : false; }
    bool GetHasExplosionAltTrigger() const { return (Data.iFlags & EXPLOSION_ALT_TRIGGER) ? true : false; }
    bool GetHasMuzzleFlash() const { return (Data.iFlags & MUZZLE_FlASH) ? true : false; }
    bool GetCanTurnOff() const { return (Data.iFlags & CAN_TURN_OFF) ? true : false; }
    bool GetCanPickup() const { return (Data.iFlags & CAN_PICKUP) ? true : false; }
    bool GetSupersonic() const;
    bool GetPinsLimbs() const { return (Data.iFlags & PINS_LIMBS) ? true : false; }
    bool GetPassThroughSmTransp() const { return (Data.iFlags & PASS_SM_TRANSPARENT) ? true : false; }
    bool GetDisableCombatAimCorrection() const { return (Data.iFlags & DISABLE_COMBAT_AIM_CORRECTION) ? true : false; }
    bool GetPenetratesGeometry() const { return (Data.iFlags & PENETRATES_GEOMETRY) ? true : false; }
    bool GetContinuousUpdate() const { return (Data.iFlags & CONTINUOUS_UPDATE) ? true : false; }
    bool GetSeeksTarget() const { return (Data.iFlags & SEEKS_TARGET) ? true : false; }
    float GetGravity() const { return ((Data.iFlags & MOTION_GRENADE) ? true : false) ? 1.0f : Data.fGravity; }
    float GetSpeed() const { return Data.fSpeed; }
    float QRange() const { return Data.fRange; }
    unsigned char GetTracerFrequency() const { return Data.ucTracerFrequency; }
    float GetExplosionProximity() const { return Data.fExplosionProximity; }
    float GetExplosionTimer() const { return Data.fExplosionTimer; }
    TESObjectLIGH *GetLight() const { return Data.pLight; }
    TESObjectLIGH *GetMuzzleFlashLight() const { return Data.pMuzzleFlashLight; }
    float GetMuzzleFlashDuration() const { return Data.fMuzzleFlashDuration; }
    BGSExplosion *GetExplosion() const { return Data.pExplosionType; }
    TESModel &GetMuzzleFlashModel() { return MuzzleFlashModel; }
    BGSProjectile::BGSProjectileFlags GetMotionType() const { return static_cast<BGSProjectileFlags>(Data.iFlags & MOTIONTYPES); }
    BGSSoundDescriptorForm *GetActiveSound() const { return Data.pActiveSoundLoop; }
    BGSSoundDescriptorForm *GetCountdownSound() const { return Data.pCountdownSound; }
    BGSSoundDescriptorForm *GetDeactivateSound() const { return Data.pDeactivateSound; }
    BGSSoundDescriptorForm *GetRicochetSound() const;
    SOUND_LEVEL GetSoundLevel() const { return eSoundLevel; }
    float GetFadeOutTime() const { return Data.fFadeOutTime; }
    float GetForce() const { return Data.fForce; }
    TESObjectWEAP *GetDefaultWeaponSource() const { return Data.pDefaultWeaponSource; }
    float QConeSpread() const { return Data.fConeSpread; }
    float QCollisionRadius() const { return Data.fCollisionRadius; }
    float QLifetime() const { return Data.fLifetime; }
    float QRelaunchInterval() const { return Data.fRelaunchInterval; }
    BGSTextureSet *QDecalData() const { return Data.pDecalData; }
    BGSCollisionLayer *QCollisionLayer() const { return Data.pCollisionLayer; }
    BGSProjectile *QVATSProjectile() const { return Data.pVATSProjectile; }
    void SetHitScan(bool);
    void SetHasExplosion(bool);
    void SetHasExplosionAltTrigger(bool);
    void SetHasMuzzleFlash(bool);
    void SetCanTurnOff(bool);
    void SetCanPickup(bool);
    void SetSupersonic(bool);
    void SetPinsLimbs(bool);
    void SetPassThroughSmTransp(bool);
    void SetDisableCombatAimCorrection(bool);
    void SetPenetratesGeometry(bool);
    void SetContinuousUpdate(bool);
    void SetSeeksTarget(bool);
    void SetGravity(float afValue) { Data.fGravity = afValue; }
    void SetSpeed(float afValue) { Data.fSpeed = afValue; }
    void SetRange(float afValue) { Data.fRange = afValue; }
    void SetTracerFrequency(unsigned char);
    void SetExplosionProximity(float afValue) { Data.fExplosionProximity = afValue; }
    void SetExplosionTimer(float afValue) { Data.fExplosionTimer = afValue; }
    void SetLight(TESObjectLIGH *apObject) { Data.pLight = apObject; }
    void SetMuzzleFlashLight(TESObjectLIGH *apObject) { Data.pMuzzleFlashLight = apObject; }
    void SetMuzzleFlashDuration(float afVal) { Data.fMuzzleFlashDuration = afVal; }
    void SetExplosion(BGSExplosion *apObject) { Data.pExplosionType = apObject; }
    void SetMotionType(BGSProjectile::BGSProjectileFlags);
    void SetActiveSound(BGSSoundDescriptorForm *);
    void SetCountdownSound(BGSSoundDescriptorForm *apObject) { Data.pCountdownSound = apObject; }
    void SetDeactivateSound(BGSSoundDescriptorForm *apObject) { Data.pDeactivateSound = apObject; }
    void SetSoundLevel(SOUND_LEVEL);
    void SetFadeOutTime(float);
    void SetForce(float afValue) { Data.fForce = afValue; }
    void SetDefaultWeaponSource(TESObjectWEAP *);
    void SetConeSpread(float afValue) { Data.fConeSpread = afValue; }
    void SetCollisionRadius(float afValue) { Data.fCollisionRadius = afValue; }
    void SetLifetime(float afValue) { Data.fLifetime = afValue; }
    void SetRelaunchInterval(float afValue) { Data.fRelaunchInterval = afValue; }
    void SetDecalData(BGSTextureSet *apTexSet) { Data.pDecalData = apTexSet; }
    void SetCollisionLayer(BGSCollisionLayer *);
    void SetVATSProjectile(BGSProjectile *);
    static float GetRelaunchInterval(const BGSProjectile *apProjectile);
    COL_LAYER GetCollisionLayer() const;
    COL_LAYER GetDefaultCollisionLayer() const;
    bool CollidesWithSmallTransparentLayer() const;
    void ClearMotionType();
    bool IsFlagSet(BGSProjectile::BGSProjectileFlags aeFlag) const { return (Data.iFlags & aeFlag) != 0; }
    void SetFlag(BGSProjectile::BGSProjectileFlags aeFlag, bool abValue);
    ENUM_FORM_ID GetProjectileRefFormType();
    bool IsMine() const { return ((Data.iFlags & EXPLOSION_ALT_TRIGGER) ? true : false) && Data.fExplosionProximity > 0.0f; }
    bool IsGrenade() const { return ((Data.iFlags & EXPLOSION_ALT_TRIGGER) ? true : false) && Data.fExplosionTimer > 0.0f; }
    static bool UsesCollisionRadius(BGSProjectile::BGSProjectileFlags aeMotionFlag);
    int GetSoundLevelValue() const;
    virtual bool Activate(TESObjectREFR *apItemActivated, TESObjectREFR *apActionRef, TESBoundObject *apObjecttoGet, int aiCount);
    virtual bool GetActivateText(TESObjectREFR *apItemActivated, BSString &arstrResultString);
    unsigned int GetPreCloneCount(const BGSObjectInstanceT<TESObjectWEAP> &arSourceWeapon);
private:
    virtual void QueueModelsImpl(BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> &, IO_TASK_PRIORITY,
                                 QueuedFile *, const TBO_InstanceData *);
public:
    static const unsigned int uiTypeID = PROJ_ID;
private:
    BGSProjectileData Data;
    TESModel MuzzleFlashModel;
    SOUND_LEVEL eSoundLevel;
};

#pragma once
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
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;
template <class T> class BGSObjectInstanceT;
template <class T> class BSAutoQueuedResourceCollection;
template <class T> class NiPointer;
namespace AnimationSystemUtils { class TESModelAndAnimationHandles; }
namespace BSStreamer { class ScrapStreamer; }

struct BGSProjectileData {
    BGSProjectileData();
    void Initialize();
    void LoadFrom(const BSStreamer::ScrapStreamer & arStreamer);
    unsigned int iFlags;  // 0x0
    float fGravity;  // 0x4
    float fSpeed;  // 0x8
    float fRange;  // 0xc
    TESObjectLIGH * pLight;  // 0x10
    TESObjectLIGH * pMuzzleFlashLight;  // 0x18
    float fExplosionProximity;  // 0x20
    float fExplosionTimer;  // 0x24
    BGSExplosion * pExplosionType;  // 0x28
    BGSSoundDescriptorForm * pActiveSoundLoop;  // 0x30
    float fMuzzleFlashDuration;  // 0x38
    float fFadeOutTime;  // 0x3c
    float fForce;  // 0x40
    BGSSoundDescriptorForm * pCountdownSound;  // 0x48
    BGSSoundDescriptorForm * pDeactivateSound;  // 0x50
    TESObjectWEAP * pDefaultWeaponSource;  // 0x58
    float fConeSpread;  // 0x60
    float fCollisionRadius;  // 0x64
    float fLifetime;  // 0x68
    float fRelaunchInterval;  // 0x6c
    BGSTextureSet * pDecalData;  // 0x70
    BGSCollisionLayer * pCollisionLayer;  // 0x78
    BGSProjectile * pVATSProjectile;  // 0x80
    unsigned char ucTracerFrequency;  // 0x88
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
    const BGSProjectileData * GetData() const;
    virtual void InitializeData();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    virtual void ClearData();
    virtual void Clone3D(TESObjectREFR * apRequester, NiPointer<NiAVObject> & arsp3d, bool aDeepCopy);
    virtual void UnClone3D(TESObjectREFR * apRequester);
    bool GetHitScan() const;
    bool GetHasExplosion() const;
    bool GetHasExplosionAltTrigger() const;
    bool GetHasMuzzleFlash() const;
    bool GetCanTurnOff() const;
    bool GetCanPickup() const;
    bool GetSupersonic() const;
    bool GetPinsLimbs() const;
    bool GetPassThroughSmTransp() const;
    bool GetDisableCombatAimCorrection() const;
    bool GetPenetratesGeometry() const;
    bool GetContinuousUpdate() const;
    bool GetSeeksTarget() const;
    float GetGravity() const;
    float GetSpeed() const;
    float QRange() const;
    unsigned char GetTracerFrequency() const;
    float GetExplosionProximity() const;
    float GetExplosionTimer() const;
    TESObjectLIGH * GetLight() const;
    TESObjectLIGH * GetMuzzleFlashLight() const;
    float GetMuzzleFlashDuration() const;
    BGSExplosion * GetExplosion() const;
    TESModel & GetMuzzleFlashModel();
    BGSProjectile::BGSProjectileFlags GetMotionType() const;
    BGSSoundDescriptorForm * GetActiveSound() const;
    BGSSoundDescriptorForm * GetCountdownSound() const;
    BGSSoundDescriptorForm * GetDeactivateSound() const;
    BGSSoundDescriptorForm * GetRicochetSound() const;
    SOUND_LEVEL GetSoundLevel() const;
    float GetFadeOutTime() const;
    float GetForce() const;
    TESObjectWEAP * GetDefaultWeaponSource() const;
    float QConeSpread() const;
    float QCollisionRadius() const;
    float QLifetime() const;
    float QRelaunchInterval() const;
    BGSTextureSet * QDecalData() const;
    BGSCollisionLayer * QCollisionLayer() const;
    BGSProjectile * QVATSProjectile() const;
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
    void SetGravity(float afValue);
    void SetSpeed(float afValue);
    void SetRange(float afValue);
    void SetTracerFrequency(unsigned char);
    void SetExplosionProximity(float afValue);
    void SetExplosionTimer(float afValue);
    void SetLight(TESObjectLIGH * apObject);
    void SetMuzzleFlashLight(TESObjectLIGH * apObject);
    void SetMuzzleFlashDuration(float afVal);
    void SetExplosion(BGSExplosion * apObject);
    void SetMotionType(BGSProjectile::BGSProjectileFlags);
    void SetActiveSound(BGSSoundDescriptorForm *);
    void SetCountdownSound(BGSSoundDescriptorForm * apObject);
    void SetDeactivateSound(BGSSoundDescriptorForm * apObject);
    void SetSoundLevel(SOUND_LEVEL);
    void SetFadeOutTime(float);
    void SetForce(float afValue);
    void SetDefaultWeaponSource(TESObjectWEAP *);
    void SetConeSpread(float afValue);
    void SetCollisionRadius(float afValue);
    void SetLifetime(float afValue);
    void SetRelaunchInterval(float afValue);
    void SetDecalData(BGSTextureSet * apTexSet);
    void SetCollisionLayer(BGSCollisionLayer *);
    void SetVATSProjectile(BGSProjectile *);
    static float GetRelaunchInterval(const BGSProjectile * apProjectile);
    COL_LAYER GetCollisionLayer() const;
    COL_LAYER GetDefaultCollisionLayer() const;
    bool CollidesWithSmallTransparentLayer() const;
    void ClearMotionType();
    bool IsFlagSet(BGSProjectile::BGSProjectileFlags aeFlag) const;
    void SetFlag(BGSProjectile::BGSProjectileFlags aeFlag, bool abValue);
    ENUM_FORM_ID GetProjectileRefFormType();
    bool IsMine() const;
    bool IsGrenade() const;
    static bool UsesCollisionRadius(BGSProjectile::BGSProjectileFlags aeMotionFlag);
    int GetSoundLevelValue() const;
    virtual bool Activate(TESObjectREFR * apItemActivated, TESObjectREFR * apActionRef, TESBoundObject * apObjecttoGet, int aiCount);
    virtual bool GetActivateText(TESObjectREFR * apItemActivated, BSStringT<char, -1, DynamicMemoryManagementPol> & arstrResultString);
    unsigned int GetPreCloneCount(const BGSObjectInstanceT<TESObjectWEAP> & arSourceWeapon);
private:
    virtual void QueueModelsImpl(BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> &, IO_TASK_PRIORITY, QueuedFile *, const TBO_InstanceData *);
public:
    static const unsigned int uiTypeID;
private:
    BGSProjectileData Data;  // 0xc0
    TESModel MuzzleFlashModel;  // 0x150
    SOUND_LEVEL eSoundLevel;  // 0x180
};

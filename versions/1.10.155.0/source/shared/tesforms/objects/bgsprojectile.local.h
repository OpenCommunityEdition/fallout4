#pragma once

class BGSCollisionLayer;
class BGSExplosion;
class BGSSoundDescriptorForm;
class BGSTextureSet;
class TESObjectLIGH;
class TESObjectWEAP;
struct BGSProjectileData;

namespace {

struct OldLoadData {
    void CopyTo(BGSProjectileData &);
    unsigned int uiFlags;
    float fGravity;
    float fSpeed;
    float fRange;
    TESObjectLIGH *pLight;
    TESObjectLIGH *pMuzzleFlashLight;
    float fTracerChance;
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
};

}

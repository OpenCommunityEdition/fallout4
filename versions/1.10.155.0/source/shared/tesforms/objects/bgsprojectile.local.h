#pragma once

class BGSCollisionLayer;
class BGSExplosion;
class BGSSoundDescriptorForm;
class BGSTextureSet;
class TESObjectLIGH;
class TESObjectWEAP;
struct BGSProjectileData;

namespace `anonymous-namespace' {

struct OldLoadData {
    void CopyTo(BGSProjectileData &);
    unsigned int uiFlags;  // 0x0
    float fGravity;  // 0x4
    float fSpeed;  // 0x8
    float fRange;  // 0xc
    TESObjectLIGH * pLight;  // 0x10
    TESObjectLIGH * pMuzzleFlashLight;  // 0x18
    float fTracerChance;  // 0x20
    float fExplosionProximity;  // 0x24
    float fExplosionTimer;  // 0x28
    BGSExplosion * pExplosionType;  // 0x30
    BGSSoundDescriptorForm * pActiveSoundLoop;  // 0x38
    float fMuzzleFlashDuration;  // 0x40
    float fFadeOutTime;  // 0x44
    float fForce;  // 0x48
    BGSSoundDescriptorForm * pCountdownSound;  // 0x50
    BGSSoundDescriptorForm * pDeactivateSound;  // 0x58
    TESObjectWEAP * pDefaultWeaponSource;  // 0x60
    float fConeSpread;  // 0x68
    float fCollisionRadius;  // 0x6c
    float fLifetime;  // 0x70
    float fRelaunchInterval;  // 0x74
    BGSTextureSet * pDecalData;  // 0x78
    BGSCollisionLayer * pCollisionLayer;  // 0x80
};

}  // namespace `anonymous-namespace'

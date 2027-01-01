#pragma once
#include "bsmain/bspointerhandle.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BGSProjectile;
class NiAVObject;
class NiLight;
class Projectile;
class TESModel;
class TESObjectLIGH;
class TESObjectREFR;
class TESObjectWEAP;
template <int T, int U> class BSUntypedPointerHandle;

class MuzzleFlash {
public:
    MuzzleFlash(Projectile * apProjectile, TESObjectREFR * apParentRef);
    MuzzleFlash();
    ~MuzzleFlash();
    void Init(TESObjectREFR * apParentRef);
    void Update(float afDelta, TESObjectREFR * apParentRef);
    void Position3D(TESObjectREFR * apParentRef, bool abUpdateWorld);
    void Enable();
    void AttachLight();
    void UpdateLight(bool abPlayerAdjust);
    void DetachLight();
    const NiPointer<NiLight> & QNiLight() const { return spLight; }
    bool GetEnabled() const { return bEnabled; }
    NiAVObject * GetAVObject() const;
    BGSProjectile * GetProjectile() const { return pProjectile; }
    TESObjectWEAP * GetWeaponSource() const { return pWeaponSource; }
    const TESModel * GetMuzzleFlashModel() const;
    TESObjectLIGH * GetMuzzleFlashLight() const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetParentRefHandle() const { return hParentReference; }
    void SetDurationTimer(float);
    float QEnableTimer() const { return fEnableTimer; }
    static void SpawnMuzzleFlash(TESObjectREFR * apParentRef, Projectile * apProjectile);
protected:
    bool bEnabled;  // 0x0
    bool bMPSEnabled;  // 0x1
    bool bUpdateLight;  // 0x2
    float fEnableTimer;  // 0x4
    float fDurationTimer;  // 0x8
    NiPointer<NiAVObject> spAVObject;  // 0x10
    NiPointer<NiAVObject> spFireNode;  // 0x18
    NiPointer<NiLight> spLight;  // 0x20
    BGSProjectile * pProjectile;  // 0x28
    TESObjectWEAP * pWeaponSource;  // 0x30
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hParentReference;  // 0x38
};

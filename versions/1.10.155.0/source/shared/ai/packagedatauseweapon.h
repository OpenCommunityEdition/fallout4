#pragma once
#include "bsmain/bspointerhandle.h"
#include "game/ai/actorpackagedata.h"
#include "shared/ai/packagedata.h"
#include "shared/ai/packagedefs.h"

class ActorPackageLoadFormBuffer;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class PackageLocation;
class PackageTarget;
class TESForm;
class TESObjectREFR;
class TESObjectWEAP;
struct PACK_USE_WEAPON_DATA_PKW2;
struct PACK_USE_WEAPON_DATA_PKW3;
template <int T, int U> class BSUntypedPointerHandle;

struct PACK_USE_WEAPON_DATA_PKW3 {
    bool bAlwaysHit;  // 0x0
    bool bDoNoDamage;  // 0x1
    bool bCrouch;  // 0x2
    bool bHoldFire;  // 0x3
    bool bVolleyFire;  // 0x4
    bool bRepeatFire;  // 0x5
    unsigned short sBurstCount;  // 0x6
    unsigned short sVolleyShotsMin;  // 0x8
    unsigned short sVolleyShotsMax;  // 0xa
    float fVolleyWaitMin;  // 0xc
    float fVolleyWaitMax;  // 0x10
    unsigned int iWeapon;  // 0x14
};

struct PACK_USE_WEAPON_DATA_PKW2 {
    bool bAlwaysHit;  // 0x0
    bool bDoNoDamage;  // 0x1
    bool bCrouch;  // 0x2
    bool bHoldFire;  // 0x3
    bool bVolleyFire;  // 0x4
    unsigned short sBurstCount;  // 0x6
    unsigned short sVolleyShotsMin;  // 0x8
    unsigned short sVolleyShotsMax;  // 0xa
    float fVolleyWaitMin;  // 0xc
    float fVolleyWaitMax;  // 0x10
};

class TESUseWeaponPackageData : public TESPackageData {
public:
    TESUseWeaponPackageData(PACK_USE_WEAPON_DATA_PKW2 eDialData);
    TESUseWeaponPackageData(PACK_USE_WEAPON_DATA_PKW3 eDialData);
    TESUseWeaponPackageData();
    virtual ~TESUseWeaponPackageData();
    virtual void Copy(TESPackageData *, TESForm *);
    virtual bool Compare(TESPackageData * apCompare);
    virtual void InitItem(TESForm * apOwner);
    bool GetCrouch() const;
    bool GetHoldFire() const;
    bool GetVolleyFire() const;
    bool GetRepeatFire() const { return bRepeatFire; }
    unsigned short GetBurstCount() const;
    unsigned short GetVolleyShotsMin() const;
    unsigned short GetVolleyShotsMax() const;
    float GetVolleyWaitMin() const;
    float GetVolleyWaitMax() const;
    PackageTarget * GetAttackTarget() const;
    void SetAttackTarget(PackageTarget * apTarg);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
private:
    PackageTarget * pAttackTarget;  // 0x8
    PackageLocation * pTargetLocation;  // 0x10
    bool bAlwaysHit;  // 0x18
    bool bDoNoDamage;  // 0x19
    bool bCrouch;  // 0x1a
    bool bHoldFire;  // 0x1b
    bool bVolleyFire;  // 0x1c
    bool bRepeatFire;  // 0x1d
    unsigned short sBurstCount;  // 0x1e
    unsigned short sVolleyShotsMin;  // 0x20
    unsigned short sVolleyShotsMax;  // 0x22
    float fVolleyWaitMin;  // 0x24
    float fVolleyWaitMax;  // 0x28
    TESObjectWEAP * pWeapon;  // 0x30
};

class UseWeaponActorPackageData : public ActorPackageData {
public:
    virtual void HandleDeletedReference(TESObjectREFR * pDeletedObj);
    UseWeaponActorPackageData();
    virtual ~UseWeaponActorPackageData();
    virtual PTYPE GetPackageType() { return PTYPE_USEWEAPON; }
    virtual void SaveGame(BGSSaveFormBuffer *);
    virtual void LoadGame(ActorPackageLoadFormBuffer *);
    virtual void InitLoadGame(ActorPackageLoadFormBuffer *);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetAttackTarget();
    void SetAttackTarget(TESObjectREFR *);
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hAttackTarget;  // 0x8
};

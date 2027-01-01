#pragma once
#include "bscore/bsprecisiontimer.h"
#include "bshavok/bhkworld.h"
#include "bsmain/bspointerhandle.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "shared/havok/bgszonetargetlistener.h"

class TESObjectREFR;
class TESTrapListener;
class ZoneEntry;
class bhkWorld;
class hkVector4f;
class hknpBSWorld;
struct hknpBodyId;
struct hknpCollisionResult;
template <class T, class U> class BSPointerHandle;
template <int T, int U> class BSUntypedPointerHandle;

class TriggerContext {
public:
    TriggerContext(float, const bhkWorld &, bool);
    float fDelta;
    const bhkWorld *pWorld;
    bool bShouldDelete;
    bool bUpdateAll;
};

class TrapData {
public:
    TrapData(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTrap, float afDamage, float afPushBack, const hkVector4f &akPushbackVector, const hkVector4f &akHitLocation, unsigned int aeMaterial, float afStagger) :
        hTrap(ahTrap),
        fDamage(afDamage),
        fLeveledDamage(0.0f),
        fMinVelocity(0.0f),
        fPushBack(afPushBack),
        fDeathPushback(0.0f),
        fStagger(afStagger),
        bContinuous(false),
        kPushbackVector(akPushbackVector),
        kHitLocation(akHitLocation),
        eMaterial(aeMaterial) {
    }
    TrapData(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, float, float, const hkVector4f &, const hkVector4f &, unsigned int);
    TrapData(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTrap, bool abContinuous, float afDamage, float afLeveledDamage, float afMinVelocity, float afPushBack, float afDeathPushback, float afStagger) :
        hTrap(ahTrap),
        fDamage(afDamage),
        fLeveledDamage(afLeveledDamage),
        fMinVelocity(afMinVelocity),
        fPushBack(afPushBack),
        fDeathPushback(afDeathPushback),
        fStagger(afStagger),
        bContinuous(abContinuous),
        eMaterial(0) {
    }
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QTrap() { return hTrap; }
    bool QContinuous() const;
    float QDamage() const { return fDamage; }
    float QLeveledDamage() const { return fLeveledDamage; }
    float QMinVelocity() const;
    float QPushBack() const { return fPushBack; }
    float QDeathPushBack() const;
    float QStagger() const { return fStagger; }
    const hkVector4f &QPushbackVector() const { return kPushbackVector; }
    const hkVector4f &QHitLocation() const { return kHitLocation; }
    unsigned int QMaterialType() const { return eMaterial; }
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTrap;
    float fDamage;
    float fLeveledDamage;
    float fMinVelocity;
    float fPushBack;
    float fDeathPushback;
    float fStagger;
    bool bContinuous;
    hkVector4f kPushbackVector;
    hkVector4f kHitLocation;
    unsigned int eMaterial;
};

class TrapEntry : public ZoneEntry {
public:
    TrapEntry(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, hknpBodyId aBodyId) : ZoneEntry(ahRef, aBodyId) {}
    virtual void Run(const bhkWorld &arWorld, bool &abShouldDelete);
};

class TrapTargetEntry : public TargetEntry {
public:
    TrapTargetEntry(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, hknpBodyId aBodyId);
    virtual void Run(const bhkWorld &, ZoneEntry *, bool &);
    virtual void DataSetupFinished(ZoneEntry *apZone, bool abIsNewlyAdded);
private:
    void CalculateTrapPositionAndVelocity(ZoneEntry *, hkVector4f &, hkVector4f &) const;
    BSPrecisionTimeStamp kTrapEventTimer;
};

class TESTrapListener : public BGSZoneTargetListener, public bhkTrapListener {
public:
    TESTrapListener();
    virtual ~TESTrapListener();
    ZoneEntry *QZoneEntryList();
    static TESTrapListener *GetListener(TESObjectREFR *ahTrap);
    static TESTrapListener *GetListener(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTrap);
    static bool CheckTargetValid(TESObjectREFR *apTrigger, TESObjectREFR *apTarget);
    void ForceUpdateAll() { bForceUpdateAll = true; }
    virtual void Update(float);
    virtual ZoneEntry *CreateZoneEntry(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, hknpBodyId aBodyId);
    static void Revert();
protected:
    void EmptyTriggerList();
    virtual bool contactPointAddedCallback(const hknpCollisionResult &arCollision);
    virtual bool contactPointRemovedCallback(const hknpCollisionResult &arCollision);
    virtual void onBodyRemovedSignalImpl(hknpBSWorld *apWorld, hknpBodyId aBodyID);
    virtual void onBodyAddedSignalImpl(hknpBSWorld *apWorld, hknpBodyId aBodyID);
    bool bForceUpdateAll;
};

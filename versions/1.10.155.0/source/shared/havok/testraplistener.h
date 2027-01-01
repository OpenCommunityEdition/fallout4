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
    float fDelta;  // 0x0
    const bhkWorld * pWorld;  // 0x8
    bool bShouldDelete;  // 0x10
    bool bUpdateAll;  // 0x11
};

class TrapData {
public:
    TrapData(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTrap, float afDamage, float afPushBack, const hkVector4f & akPushbackVector, const hkVector4f & akHitLocation, unsigned int aeMaterial, float afStagger);
    TrapData(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, float, float, const hkVector4f &, const hkVector4f &, unsigned int);
    TrapData(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTrap, bool abContinuous, float afDamage, float afLeveledDamage, float afMinVelocity, float afPushBack, float afDeathPushback, float afStagger);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QTrap();
    bool QContinuous() const;
    float QDamage() const;
    float QLeveledDamage() const;
    float QMinVelocity() const;
    float QPushBack() const;
    float QDeathPushBack() const;
    float QStagger() const;
    const hkVector4f & QPushbackVector() const;
    const hkVector4f & QHitLocation() const;
    unsigned int QMaterialType() const;
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTrap;  // 0x0
    float fDamage;  // 0x4
    float fLeveledDamage;  // 0x8
    float fMinVelocity;  // 0xc
    float fPushBack;  // 0x10
    float fDeathPushback;  // 0x14
    float fStagger;  // 0x18
    bool bContinuous;  // 0x1c
    hkVector4f kPushbackVector;  // 0x20
    hkVector4f kHitLocation;  // 0x30
    unsigned int eMaterial;  // 0x40
};

class TrapEntry : public ZoneEntry {
public:
    TrapEntry(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, hknpBodyId aBodyId);
    virtual void Run(const bhkWorld & arWorld, bool & abShouldDelete);
};

class TrapTargetEntry : public TargetEntry {
public:
    TrapTargetEntry(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, hknpBodyId aBodyId);
    virtual void Run(const bhkWorld &, ZoneEntry *, bool &);
    virtual void DataSetupFinished(ZoneEntry * apZone, bool abIsNewlyAdded);
private:
    void CalculateTrapPositionAndVelocity(ZoneEntry *, hkVector4f &, hkVector4f &) const;
    BSPrecisionTimeStamp kTrapEventTimer;  // 0x50
};

class TESTrapListener : public BGSZoneTargetListener, public bhkTrapListener {
public:
    TESTrapListener();
    virtual ~TESTrapListener();
    ZoneEntry * QZoneEntryList();
    static TESTrapListener * GetListener(TESObjectREFR * ahTrap);
    static TESTrapListener * GetListener(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTrap);
    static bool CheckTargetValid(TESObjectREFR * apTrigger, TESObjectREFR * apTarget);
    void ForceUpdateAll();
    virtual void Update(float);
    virtual ZoneEntry * CreateZoneEntry(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, hknpBodyId aBodyId);
    static void Revert();
protected:
    void EmptyTriggerList();
    virtual bool contactPointAddedCallback(const hknpCollisionResult & arCollision);
    virtual bool contactPointRemovedCallback(const hknpCollisionResult & arCollision);
    virtual void onBodyRemovedSignalImpl(hknpBSWorld * apWorld, hknpBodyId aBodyID);
    virtual void onBodyAddedSignalImpl(hknpBSWorld * apWorld, hknpBodyId aBodyID);
    bool bForceUpdateAll;  // 0x20
};

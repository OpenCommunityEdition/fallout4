#pragma once
#include "bscore/bsautolock.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bspointerhandle.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/tesforms/objects/tesobjectweap.h"

class Actor;
class BGSAttackData;
class BGSExplosion;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSGeometryConstructor;
class CombatPathingRequest;
class CombatThreat;
class CombatThreatData;
class CombatThreatMap;
class NiPoint3;
class Projectile;
class TESForm;
class TESObjectREFR;
template <class T, class U> class BSPointerHandle;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BGSObjectInstanceT;
template <class T> class BSScrapArray;
template <class T> class NiPointer;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <int T, int U> class BSUntypedPointerHandle;
namespace CombatMathUtilities { class GenericShape; class Shape; }

class CombatThreat : public CombatObject {
public:
    enum FLAGS {
        CONTINUOUS = 1,
        EXPIRING,
        PROJECTILE = 4,
    };
protected:
    virtual void Initialize(const CombatThreatData & arThreatData);
    virtual bool CheckValid(TESObjectREFR * apThreat) const;
    virtual bool CheckExpired();
    virtual bool CheckDetection(const NiPoint3 & arActorLocation, float afActorHeading) const;
    virtual void CalculateLocationData(const TESObjectREFR * apThreat);
    virtual void CalculateCachedLinearVelocity(TESObjectREFR * apThreat) const;
public:
    CombatThreat() : Flags(0) {}
    bool QFlag(int aFlags) const { return Flags.Check(aFlags); }
    bool QFlags(int aFlags) const { return Flags.CheckAll(aFlags); }
    void SetFlag(int aFlags, bool abValue) { Flags.Set(aFlags, abValue); }
    void SetInvalid() { iThreatID = 0; }
    bool IsValid() const { return iThreatID != 0; }
    bool Update();

    bool CheckDangerous(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) const {
        return hOwner != ahActor && (!hTarget || hTarget == ahActor);
    }

    bool CheckVelocityDirection(const NiPoint3 & arLocation) const;
    bool CheckCollision(Actor * apActor, const NiPoint3 & arLocation, float afStartTime, float afEndTime) const;
    bool CheckCollision(const CombatMathUtilities::Shape & arShape, float afStartTime, float afEndTime) const;
    const NiPoint3 & QThreatLocation() const { return ThreatLocation; }
    const NiPoint3 & QThreatLinearVelocity() const { return CachedLinearVelocity; }

    float GetThreatSpeed() const {
        float fspeedSquared = CachedLinearVelocity.SqrLength();
        return fspeedSquared > 0.0001f ? sqrtf(fspeedSquared) : 0.0f;
    }

    unsigned int QThreatID() const { return iThreatID; }
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QThreatRef() const { return hThreatRef; }
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QOwner() const { return hOwner; }
    float QRadius() const { return fRadius; }
    float QDamage() const { return fDamage; }
    float QLength() const;
    float QHeight() const;
    float QGravity() const { return fGravity; }
    AITimeStamp QStartTime() const { return fStartTimeStamp; }
    AITimeStamp QEndTime() const;

    bool CheckActive(float afStartTime, float afEndTime) const {
        return fStartTimeStamp.RemainingTime() <= afEndTime && fEndTimeStamp.RemainingTime() >= afStartTime;
    }

    void GetThreatHeading(NiPoint3 & arThreatHeading) const;
    float GetThreatHeading() const;
    void CreateDebugGeometry(BSGeometryConstructor & arConstructor, bool abAnticipated) const;
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
protected:
    bool CreateCollisionShape(float afStartTime, float afEndTime, CombatMathUtilities::GenericShape & arShape) const;
    void UpdateCachedLinearVelocity(TESObjectREFR * apThreat) const;
    unsigned int iThreatID;  // 0x10
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hThreatRef;  // 0x14
    NiPoint3 ThreatLocation;  // 0x18
    NiPoint3 ThreatAngle;  // 0x24
    float fRadius;  // 0x30
    float fDamage;  // 0x34
    float fLength;  // 0x38
    float fHeight;  // 0x3c
    float fAngle;  // 0x40
    float fGravity;  // 0x44
    AITimeStamp fStartTimeStamp;  // 0x48
    AITimeStamp fEndTimeStamp;  // 0x4c
    CombatFlagsT<int> Flags;  // 0x50
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOwner;  // 0x54
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;  // 0x58
    NiPoint3 CachedLinearVelocity;  // 0x5c
    AITimer CachedLinearVelocityTimer;  // 0x68
};

class CombatThreatExplosion : public CombatThreat {
public:
    virtual bool CheckExpired();
    virtual bool CheckDetection(const NiPoint3 & arActorLocation, float afActorHeading) const;
    virtual unsigned int GetObjectType() const { return GetClassType(); }
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatThreatExplosion");
        return uiclassType;
    }
};

class CombatThreatProjectile : public CombatThreat {
public:
    virtual void Initialize(const CombatThreatData & arThreatData);
    virtual void CalculateCachedLinearVelocity(TESObjectREFR * apThreat) const;
    virtual unsigned int GetObjectType() const { return GetClassType(); }
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatThreatProjectile");
        return uiclassType;
    }
};

class CombatThreatLOF : public CombatThreat {
public:
    virtual void Initialize(const CombatThreatData & arThreatData);
    virtual void CalculateLocationData(const TESObjectREFR * apThreat);
    virtual unsigned int GetObjectType() const { return GetClassType(); }
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatThreatLOF");
        return uiclassType;
    }
};

class CombatThreatMelee : public CombatThreat {
public:
    virtual void Initialize(const CombatThreatData & arThreatData);
    virtual bool CheckValid(TESObjectREFR * apThreat) const;
    virtual unsigned int GetObjectType() const { return GetClassType(); }
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatThreatMelee");
        return uiclassType;
    }
};

class CombatThreatMap : public BSTSingletonSDM<CombatThreatMap, BSTSingletonSDMOpStaticBuffer> {
public:
    typedef BSTHashMap<unsigned int, NiPointer<CombatThreat>, BSTDefaultScatterTable> MapType;
    CombatThreatMap();
    ~CombatThreatMap();
    void UpdateThreats();
    void RemoveThreat(TESForm * apForm);
    void RemoveAllThreats();
protected:
    void AddThreat(const CombatThreatData & apProjectile);
public:
    void AddThreat(Actor * apRef, const BGSObjectInstanceT<TESObjectWEAP> & apExplosion, const NiPointer<BGSAttackData> & afTime);
    void AddThreat(TESObjectREFR * apRef, float afRadius, float afDamage, float afTime);
    void AddThreat(TESObjectREFR * apRef, BGSExplosion * apExplosion, float afTime);
    void AddThreat(Projectile * apProjectile);
    CombatThreat * GetThreat(unsigned int aiThreatID);
    unsigned int QThreatCount() const { return ThreatMap.QSize(); }

    template <class Functor>
    void ForEachThreat(const Functor &arFunctor) const {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(Lock);
        ThreatMap.ForEach(arFunctor);
    }

    float FindAnticipatedThreats(Actor * apActor, float afStartTime, float afEndTime, BSScrapArray<NiPointer<CombatThreat> > & arThreatArray, const CombatThreat * apIgnoreThreat) const;
    float FindThreats(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, const CombatMathUtilities::Shape & arShape, float afHealth, float afStartTime, float afEndTime, BSScrapArray<NiPointer<CombatThreat> > & arThreatArray, const CombatThreat * apIgnoreThreat) const;
    float FindThreats(Actor * apActor, const CombatMathUtilities::Shape & arLocation, float afStartTime, float afEndTime, BSScrapArray<NiPointer<CombatThreat> > & arThreatArray, const CombatThreat * apIgnoreThreat) const;
    float FindThreats(Actor * apActor, const NiPoint3 & arLocation, float afStartTime, float afEndTime, BSScrapArray<NiPointer<CombatThreat> > & arThreatArray, const CombatThreat * apIgnoreThreat) const;
    float CalculateThreatScore(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, const NiPoint3 & arLocation, float afRadius, float afHealth, float afStartTime, float afEndTime) const;
    float CalculateThreatScore(Actor * apActor, const CombatMathUtilities::Shape & arLocation, float afStartTime, float afEndTime, const CombatThreat * apIgnoreThreat) const;
    float CalculateThreatScore(Actor * apActor, const NiPoint3 & arLocation, float afStartTime, float afEndTime, const CombatThreat * apIgnoreThreat) const;
    bool CheckLocationForThreats(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, const NiPoint3 & arLocation, float afRadius, float afStartTime) const;
    void SetupPathingRequest(CombatPathingRequest * apRequest) const;
    const AITimeStamp QLastThreatAddedTimeStamp() const { return fLastThreatAddedTimeStamp; }
    void CreateDebugGeometry(BSGeometryConstructor & arConstructor) const;
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
protected:
    float CalculateExplosionThreatRadius(BGSExplosion * apExplosion) const;
    BSTHashMap<unsigned int, NiPointer<CombatThreat>, BSTDefaultScatterTable> ThreatMap;  // 0x8
    mutable BSReadWriteLock Lock;  // 0x38
    AITimeStamp fLastThreatAddedTimeStamp;  // 0x40
};

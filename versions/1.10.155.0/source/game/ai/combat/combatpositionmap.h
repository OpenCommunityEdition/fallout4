#pragma once
#include "bscore/bsreadwritelock.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "bscore/bsttuple.h"
#include "bsmain/bspointerhandle.h"
#include "game/ai/combat/combatobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSGeometryConstructor;
class CombatController;
class CombatMovementEvent;
class CombatPathStateChangeEvent;
class CombatPosition;
class CombatPositionMap;
class NiPoint3;
template <class T, class U> class BSPointerHandle;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <int T, int U> class BSUntypedPointerHandle;
namespace CombatMathUtilities { class Capsule; }

class CombatPosition {
public:
    CombatPosition(const NiPoint3 & arLocation, float afRadius) {
        Location.x = arLocation.x;
        Location.y = arLocation.y;
        Location.z = arLocation.z;
        fRadius = afRadius;
    }
    CombatPosition() {}
    const NiPoint3 & QLocation() const { return Location; }
    float QRadius() const { return fRadius; }
    bool CheckOverlap(const CombatPosition & arPosition) const;
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
protected:
    NiPoint3 Location;  // 0x0
    float fRadius;  // 0xc
};

class CombatPositionMap : public BSTSingletonSDM<CombatPositionMap, BSTSingletonSDMOpStaticBuffer> {
public:
    enum POSITION {
        PRIMARY,
        SECONDARY,
        POSITION_COUNT,
    };
    class Key : public BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, CombatPositionMap::POSITION> {
    public:
        Key(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, unsigned int auiPosition)
            : BSTTuple<BSPointerHandle<Actor>, CombatPositionMap::POSITION>(ahActor, static_cast<CombatPositionMap::POSITION>(auiPosition)) {}
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QActor() const { return First; }
        CombatPositionMap::POSITION QPosition() const { return Second; }
    };
    typedef BSTHashMap<CombatPositionMap::Key, CombatPosition, BSTDefaultScatterTable> PositionMap;
    CombatPositionMap();
    ~CombatPositionMap();
    bool CheckPosition(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, float afActorRadius, const NiPoint3 & arLocation) const;
    bool CheckPosition(Actor * apActor, const NiPoint3 & arLocation) const;
    bool CheckLOF(Actor * apActor, const NiPoint3 & arLocation) const;
    bool CheckAllyLOF(Actor * apActor, const NiPoint3 & arLocation) const;
    bool HasReservedPosition(Actor * apActor, CombatPositionMap::POSITION aePosition) const;
    bool GetReservedPosition(Actor * apActor, NiPoint3 & arLocation, CombatPositionMap::POSITION aePosition) const;
    void ReservePosition(Actor * apActor, const NiPoint3 & arLocation, CombatPositionMap::POSITION aePosition);
    void UnreservePosition(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > apActor, CombatPositionMap::POSITION aePosition);
    void UnreservePosition(Actor * apActor, CombatPositionMap::POSITION aePosition);
    void CalculateUnreservedArc(Actor * apActor, const NiPoint3 & arTargetLocation, float afDistance, float & arfLeftAngle, float & arfRightAngle) const;
    void CreateDebugGeometry(BSGeometryConstructor & arConstructor) const;
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
protected:
    bool CalculateLOFLocation(Actor * apActor, NiPoint3 & arLOFLocation) const;
    float CalculateLOFRadius(Actor * apActor) const;
    bool CreateLOF(Actor * apActor, const NiPoint3 & arLocation, CombatMathUtilities::Capsule & arLOF) const;
    float CalculatePositionRadius(float apActor) const;
    float CalculatePositionRadius(Actor * apActor) const;
    bool CheckReservedActorValid(Actor * apActor, Actor * apReservedActor) const;
    BSTHashMap<CombatPositionMap::Key, CombatPosition, BSTDefaultScatterTable> Map;  // 0x8
    BSReadWriteLock Lock;  // 0x38
};

class CombatPositionTracker : public CombatObject {
public:
    CombatPositionTracker(CombatController * apCombatController);
    CombatPositionTracker() {}
    virtual ~CombatPositionTracker();
    void ProcessEvent(const CombatMovementEvent & arEvent);
    void ProcessEvent(const CombatPathStateChangeEvent & arEvent);
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatPositionTracker");
        return uiclassType;
    }
protected:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;  // 0x10
};

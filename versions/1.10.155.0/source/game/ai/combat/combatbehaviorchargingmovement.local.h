#pragma once
#include "bscore/bsthashmap.h"
#include "game/ai/combat/combatbehaviorchargingmovement.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpathingpolicy.h"
#include "game/ai/combat/combattargetmap.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatChargingSearchData;
class CombatNavmeshSearch;
class CombatNavmeshSearchNode;
class CombatPathingGoalPolicyCharge;
class CombatPathingGoalPolicyWithdraw;
class CombatPathingSearchPolicyCharge;
class CombatPathingSearchPolicyWithdraw;
class CombatTargetLocationSearch;
class NiPoint3;
struct BSFastNavmeshEdgeHandle;
template <class T, class U> class AStarNode;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, class U> struct BSTTuple;
template <class T> class BSScrapArray;

class CombatBehaviorTreeChargingMovement : public CombatBehaviorTree {
public:
    CombatBehaviorTreeChargingMovement();
    virtual void Initialize();
};

class CombatBehaviorTreeChargingCloseMovement : public CombatBehaviorTree {
public:
    CombatBehaviorTreeChargingCloseMovement();
    virtual void Initialize();
};

class CombatChargingSearchData : public CombatObject {
public:
    CombatChargingSearchData(float afChargeDistance, float afRange, bool abConsiderDirectPath, bool abIsSideChosen, bool abSidePreference);
    CombatChargingSearchData();
    void Setup(const NiPoint3 & arStartLocation, const NiPoint3 & arGoalLocation);
    const NiPoint3 & QStartLocation() const;
    const NiPoint3 & QGoalLocation() const;
    const NiPoint3 & QStartDirection() const;
    float QStartAngle() const;
    float QGoalAngle() const;
    float QStartDistance() const;
    float QChargeDistance() const;
    float QRange() const;
    unsigned int QDirection() const;
    void SetDirection(unsigned int auiDirection);
    float QCurrentAngle() const;
    void SetCurrentAngle(float afValue);
    bool QConsiderDirectPath() const;
    const NiPoint3 & QChosenLocation() const;
    void SetChosenLocation(const NiPoint3 & arLocation);
    bool QIsSideChosen() const;
    bool QSidePreference() const;
    void SetSidePreference(bool abSide);
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatChargingSearchData");
        return uiclassType;
    }
protected:
    NiPoint3 StartLocation;  // 0x10
    NiPoint3 GoalLocation;  // 0x1c
    NiPoint3 StartDirection;  // 0x28
    NiPoint3 ChosenLocation;  // 0x34
    float fStartAngle;  // 0x40
    float fGoalAngle;  // 0x44
    float fCurrentAngle;  // 0x48
    float fStartDistance;  // 0x4c
    float fChargeDistance;  // 0x50
    float fRange;  // 0x54
    unsigned int uiDirection;  // 0x58
    bool bConsiderDirectPath;  // 0x5c
    bool bIsSideChosen;  // 0x5d
    bool bSidePreference;  // 0x5e
};

class CombatPathingGoalPolicyCharge : public CombatPathingGoalPolicyFindTargetLocation {
public:
    typedef CombatPathingGoalPolicyCharge RepathPolicy;
    CombatPathingGoalPolicyCharge(CombatChargingSearchData * apSearchData, CombatTargetLocationSearch * apTargetLocationSearch);
    CombatPathingGoalPolicyCharge() {}
    CombatPathingGoalPolicy::RESULT IsGoal(const CombatNavmeshSearchNode & arNode);
    bool GetGoalLocation(NiPoint3 & arGoalLocation);
    void Setup(CombatNavmeshSearch * apSearch);
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    static unsigned int GetClassType() {
        static unsigned int uiclassType = GenerateClassType("CombatPathingGoalPolicyCharge");
        return uiclassType;
    }
protected:
    NiPointer<CombatChargingSearchData> spSearchData;  // 0x30
};

class CombatPathingSearchPolicyCharge : public CombatPathingSearchPolicyStandard {
public:
    typedef BSTTuple<unsigned char, bool> NodeData;
    CombatPathingSearchPolicyCharge(CombatChargingSearchData * apSearchData, CombatTargetLocationSearch * apTargetLocationSearch);
    CombatPathingSearchPolicyCharge() {}
    unsigned int GetNodeKey(const CombatNavmeshSearchNode & arNode);
    bool GetNodeConnections(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * apNode, BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> > & arConnectionArray);
    float CalculateCost(const CombatNavmeshSearchNode & arStartLocation, const CombatNavmeshSearchNode & arEndLocation, const BSFastNavmeshEdgeHandle & arConnection, float afDistance);
    void Setup(CombatNavmeshSearch * apSearch);
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    void operator=(const CombatPathingSearchPolicyCharge & arPolicy);
    static unsigned int GetClassType() {
        static unsigned int uiclassType = GenerateClassType("CombatPathingSearchPolicyCharge");
        return uiclassType;
    }
protected:
    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;  // 0x18
    NiPointer<CombatChargingSearchData> spSearchData;  // 0x20
    BSTHashMap<unsigned int, BSTTuple<unsigned char, bool>, BSTDefaultScatterTable> NodeMap;  // 0x28
};

class CombatPathingSearchPolicyWithdraw : public CombatPathingSearchPolicyStandard {
public:
    CombatPathingSearchPolicyWithdraw(float afDirection);
    CombatPathingSearchPolicyWithdraw() : fGoalDirection(0.0f) {}
    float CalculateCost(const CombatNavmeshSearchNode & arStartLocation, const CombatNavmeshSearchNode & arEndLocation, const BSFastNavmeshEdgeHandle & arConnection, float afDistance);
    void operator=(const CombatPathingSearchPolicyWithdraw & arPolicy);
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    static unsigned int GetClassType() {
        static unsigned int uiclassType = GenerateClassType("CombatPathingSearchPolicyWithdraw");
        return uiclassType;
    }
protected:
    float fGoalDirection;  // 0x18
};

class CombatPathingGoalPolicyWithdraw : public CombatPathingGoalPolicy {
public:
    typedef CombatPathingGoalPolicyWithdraw RepathPolicy;
    CombatPathingGoalPolicyWithdraw(float afChargeDistance);
    CombatPathingGoalPolicyWithdraw() {}
    bool IsGoal(const CombatNavmeshSearchNode & arNode);
    bool GetGoalLocation(NiPoint3 &);
    void Setup(CombatNavmeshSearch * apSearch);
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    static unsigned int GetClassType() {
        static unsigned int uiclassType = GenerateClassType("CombatPathingGoalPolicyWithdraw");
        return uiclassType;
    }
protected:
    NiPoint3 StartLocation;  // 0x8
    NiPoint3 GoalLocation;  // 0x14
    float fChargeDistance;  // 0x20
};

inline CombatBehaviorSideswipe::CombatBehaviorSideswipe() : uiConsecutiveSideswipePathFailures(0) {}

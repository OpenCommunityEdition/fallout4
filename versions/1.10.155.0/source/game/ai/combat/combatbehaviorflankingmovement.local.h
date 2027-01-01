#pragma once
#include "bscore/bsthashmap.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpathingpolicy.h"
#include "game/ai/combat/combattargetmap.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatFlankingSearchData;
class CombatNavmeshSearch;
class CombatNavmeshSearchNode;
class CombatPathingGoalPolicyDistract;
class CombatPathingGoalPolicyFlank;
class CombatPathingGoalPolicyFlankDistant;
class CombatPathingSearchPolicyFlank;
class CombatTargetLocationSearch;
class NiPoint3;
struct BSFastNavmeshEdgeHandle;
template <class T, class U> class AStarNode;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, class U> struct BSTTuple;
template <class T> class BSScrapArray;

enum DIRECTION {
    LEFT,
    RIGHT,
    DIRECTION_COUNT,
    LEFT_DIRECTION = 1,
    RIGHT_DIRECTION,
};

class CombatBehaviorTreeFlankingMovement : public CombatBehaviorTree {
public:
    CombatBehaviorTreeFlankingMovement();
    virtual void Initialize();
};

class CombatFlankingSearchData : public CombatObject {
public:
    CombatFlankingSearchData(float afFlankDistance, float afRange);
    CombatFlankingSearchData();
    void Setup(const NiPoint3 & arStartLocation, const NiPoint3 & arGoalLocation);
    const NiPoint3 & QStartLocation() const;
    const NiPoint3 & QGoalLocation() const;
    const NiPoint3 & QStartDirection() const;
    float QStartAngle() const;
    float QGoalAngle() const;
    float QStartDistance() const;
    float QFlankDistance() const;
    float QRange() const;
    unsigned int QDirection() const;
    void SetDirection(unsigned int auiDirection);
    float QCurrentAngle() const;
    void SetCurrentAngle(float afValue);
    void SetGoalAngle(float afValue);
    const NiPoint3 & QChosenLocation() const;
    void SetChosenLocation(const NiPoint3 & arLocation);
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatFlankingSearchData");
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
    float fFlankDistance;  // 0x50
    float fRange;  // 0x54
    unsigned int uiDirection;  // 0x58
};

class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicyFindTargetLocation {
public:
    typedef CombatPathingGoalPolicyFlank RepathPolicy;
    CombatPathingGoalPolicyFlank(CombatFlankingSearchData * apSearchData, CombatTargetLocationSearch * apTargetLocationSearch);
    CombatPathingGoalPolicyFlank() {}
    CombatPathingGoalPolicy::RESULT IsGoal(const CombatNavmeshSearchNode & arNode);
    bool GetGoalLocation(NiPoint3 & arGoalLocation);
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    static unsigned int GetClassType() {
        static unsigned int uiclassType = GenerateClassType("CombatPathingGoalPolicyFlank");
        return uiclassType;
    }
protected:
    NiPointer<CombatFlankingSearchData> spSearchData;  // 0x30
};

class CombatPathingSearchPolicyFlank : public CombatPathingSearchPolicyStandard {
public:
    typedef BSTTuple<unsigned char, bool> NodeData;
    CombatPathingSearchPolicyFlank(CombatFlankingSearchData * apSearchData, CombatTargetLocationSearch * apTargetLocationSearch);
    CombatPathingSearchPolicyFlank() {}
    unsigned int GetNodeKey(const CombatNavmeshSearchNode & arNode);
    bool GetNodeConnections(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * apNode, BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> > & arConnectionArray);
    float CalculateCost(const CombatNavmeshSearchNode & arStartLocation, const CombatNavmeshSearchNode & arEndLocation, const BSFastNavmeshEdgeHandle & arConnection, float afDistance);
    void Setup(CombatNavmeshSearch * apSearch);
    void SetupSearchData();
    void FinishSearch(CombatNavmeshSearch *);
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    void operator=(const CombatPathingSearchPolicyFlank & arPolicy);
    static unsigned int GetClassType() {
        static unsigned int uiclassType = GenerateClassType("CombatPathingSearchPolicyFlank");
        return uiclassType;
    }
protected:
    NiPointer<CombatFlankingSearchData> spSearchData;  // 0x18
    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;  // 0x20
    BSTHashMap<unsigned int, BSTTuple<unsigned char, bool>, BSTDefaultScatterTable> NodeMap;  // 0x28
};

class CombatPathingGoalPolicyFlankDistant : public CombatPathingGoalPolicy {
public:
    typedef CombatPathingGoalPolicyFlankDistant RepathPolicy;
    CombatPathingGoalPolicyFlankDistant(float afFlankDistance);
    CombatPathingGoalPolicyFlankDistant() {}
    bool IsGoal(const CombatNavmeshSearchNode & arNode);
    bool GetGoalLocation(NiPoint3 &);
    void Setup(CombatNavmeshSearch * apSearch);
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    static unsigned int GetClassType() {
        static unsigned int uiclassType = GenerateClassType("CombatPathingGoalPolicyFlankDistant");
        return uiclassType;
    }
protected:
    NiPoint3 StartLocation;  // 0x8
    NiPoint3 GoalLocation;  // 0x14
    float fFlankDistance;  // 0x20
};

class CombatPathingGoalPolicyDistract : public CombatPathingGoalPolicyLocation {
public:
    typedef CombatPathingGoalPolicyDistract RepathPolicy;
    CombatPathingGoalPolicyDistract(CombatFlankingSearchData * apSearchData);
    CombatPathingGoalPolicyDistract() {}
    void Setup(CombatNavmeshSearch * apSearch);
    CombatPathingGoalPolicy::RESULT IsGoal(const CombatNavmeshSearchNode & arNode);
    bool GetGoalLocation(NiPoint3 & arGoalLocation) const;
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    static unsigned int GetClassType() {
        static unsigned int uiclassType = GenerateClassType("CombatPathingGoalPolicyDistract");
        return uiclassType;
    }
protected:
    NiPointer<CombatFlankingSearchData> spSearchData;  // 0x28
};

class CombatPathingSearchPolicyDistract : public CombatPathingSearchPolicyFlank {
public:
    CombatPathingSearchPolicyDistract(CombatFlankingSearchData * apSearchData);
    CombatPathingSearchPolicyDistract() {}
    bool GetNodeConnections(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * apNode, BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> > & arConnectionArray);
    void Setup(CombatNavmeshSearch * apSearch);
    static unsigned int GetClassType() {
        static unsigned int uiclassType = GenerateClassType("CombatPathingSearchPolicyDistract");
        return uiclassType;
    }
};

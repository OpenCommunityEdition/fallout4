#pragma once
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatcoverutilities.h"
#include "game/ai/combat/combatpath.h"
#include "game/ai/combat/combatpathingpolicy.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatCoverSearch;
class CombatNavmeshSearchNode;
class CombatPath;
class NiPoint3;

class CombatBehaviorTreeUseCover : public CombatBehaviorTree {
public:
    CombatBehaviorTreeUseCover();
    virtual void Initialize();
};

class CombatBehaviorMoveInCover : public CombatBehaviorTree {
public:
    CombatBehaviorMoveInCover();
    virtual void Initialize();
};

class CombatFindCoverPathSpeedController : public CombatPathController {
public:
    virtual void Update(CombatPath * apPath);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatFindCoverPathSpeedController");
        return uiclassType;
    }
};

class CombatPathingGoalPolicyFindFlankCover : public CombatPathingGoalPolicyFindCover {
public:
    CombatPathingGoalPolicyFindFlankCover(CombatCoverSearch * apCoverSearch, float afThreatHeading);
    CombatPathingGoalPolicyFindFlankCover() {}
    bool CheckAngle(const NiPoint3 & arLocation) const;
    CombatPathingGoalPolicy::RESULT IsGoal(const CombatNavmeshSearchNode & arNode) const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = GenerateClassType("CombatPathingGoalPolicyFindFlankCover");
        return uiclassType;
    }
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
protected:
    float fThreatHeading;  // 0x10
};

class CombatChangePositionPathController : public CombatPathController {
public:
    CombatChangePositionPathController(unsigned int auiDirection = 0);
    virtual void Update(CombatPath * apPath);
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatChangePositionPathController");
        return uiclassType;
    }
protected:
    unsigned int uiDirection;  // 0x18
};

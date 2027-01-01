#pragma once
#include "bsanimation/bsanimationgraphvisitation.h"
#include "bsmain/setting.h"
#include "game/ai/combat/combatpathingpolicy.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class Actor;
class BSDirectAtModifier;
class CombatCoverSearch;
class CombatDebugManager;
class CombatNavmeshSearch;
class CombatNavmeshSearchNode;
class CombatPathBuilder;
class INISettingCollection;
class NiPoint3;
class TESObjectREFR;
class hkbNode;
struct VisualDetectionRange3DSupportFunctor;
struct VisualDetectionRangeSupportFunctor;

struct CombatToggleDebugCommand {
    const char *pCommand;
    const char *pAltCommand;
    SettingT<INISettingCollection> *pIniSetting;
    const char *pDescription;
    void (*pEnableFunction)();
    void (*pDisableFunction)();
};

struct CombatDebugCommand {
    const char *pCommand;
    bool (CombatDebugManager::*pFunction)(char *, TESObjectREFR *);
};

struct VisualDetectionRangeSupportFunctor {
    VisualDetectionRangeSupportFunctor(Actor &arActor, Actor &arTarget);
    void operator()(NiPoint3 &arVertex) const;
    void operator=(const VisualDetectionRangeSupportFunctor &);
    Actor &rActor;
    Actor &rTarget;
    float fViewAngle;
};

struct VisualDetectionRange3DSupportFunctor {
    VisualDetectionRange3DSupportFunctor(Actor &arActor, Actor &arTarget);
    void operator()(NiPoint3 &arVertex) const;
    void operator=(const VisualDetectionRange3DSupportFunctor &);
    Actor &rActor;
    Actor &rTarget;
    float fViewAngle;
    float fVerticalViewAngle;
};

class FindDirectAtModifierVisitor : public BSAnimGraphVisit::BShkbVisitor {
public:
    FindDirectAtModifierVisitor();
    virtual BSAnimGraphVisit::BSVisitControl Visit(hkbNode *apNode);
    BSDirectAtModifier *pModifier;
};

class CombatPathingGoalPolicyFindPotentialCoverLocations : public CombatPathingGoalPolicy {
public:
    CombatPathingGoalPolicyFindPotentialCoverLocations(CombatCoverSearch *apCoverSearch = nullptr);
    void Setup(CombatNavmeshSearch *apSearch);
    bool IsGoal(const CombatNavmeshSearchNode &arNode);
    void FinishSearch(CombatNavmeshSearch *);
    void FinishPath(CombatPathBuilder *);
    static unsigned int GetClassType();
protected:
    NiPointer<CombatCoverSearch> spCoverSearch;
};

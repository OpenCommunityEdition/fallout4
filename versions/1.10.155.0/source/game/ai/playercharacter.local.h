#pragma once
#include "bsanimation/bshkbgraphinspection.h"
#include "bscore/bscoretypes.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/ai/tescondition.h"

class Actor;
class ActorMagicCaster;
class BGSInventoryItem;
class BShkbAnimationGraph;
class CheckGetMatchesPCLevelVisitor;
class CombatGroup;
class Projectile;
class QuestTargetArray;
class StatInventoryVisitor;
class TESObjectREFR;
class TESQuest;
class hkbContext;
class hkbModifier;
template <class T, class U> class BSPointerHandle;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;
template <int T, int U> class BSUntypedPointerHandle;
namespace BShkbUtils { struct RecursionParameters; }

namespace `anonymous-namespace' {

class ResetJigglerWSModifiersFunctor : public BShkbUtils::GraphInspectionFunctor {
protected:
    ResetJigglerWSModifiersFunctor(const `anonymous-namespace'::ResetJigglerWSModifiersFunctor &);
public:
    ResetJigglerWSModifiersFunctor();
    virtual bool operator()(const hkbContext &, hkbModifier &, BShkbUtils::RecursionParameters &);
protected:
    `anonymous-namespace'::ResetJigglerWSModifiersFunctor & operator=(const `anonymous-namespace'::ResetJigglerWSModifiersFunctor &);
};

struct ResetGraphJigglerModifiersFunctor {
private:
    ResetGraphJigglerModifiersFunctor(const `anonymous-namespace'::ResetGraphJigglerModifiersFunctor &);
public:
    ResetGraphJigglerModifiersFunctor();
    BSContainer::ForEachResult operator()(BShkbAnimationGraph &);
private:
    `anonymous-namespace'::ResetGraphJigglerModifiersFunctor & operator=(const `anonymous-namespace'::ResetGraphJigglerModifiersFunctor &);
    BShkbUtils::GraphInspectionConfiguration JigglerInspectionConfig;  // 0x0
};

struct SetIsFirstPersonActiveVarFunctor {
private:
    SetIsFirstPersonActiveVarFunctor(const `anonymous-namespace'::SetIsFirstPersonActiveVarFunctor &);
public:
    SetIsFirstPersonActiveVarFunctor(bool);
    BSContainer::ForEachResult operator()(BShkbAnimationGraph &);
private:
    `anonymous-namespace'::SetIsFirstPersonActiveVarFunctor & operator=(const `anonymous-namespace'::SetIsFirstPersonActiveVarFunctor &);
    bool bFirstPersonActive;  // 0x0
};

class GatherProgressDataFunctor {
    GatherProgressDataFunctor(const `anonymous-namespace'::GatherProgressDataFunctor &);
public:
    GatherProgressDataFunctor(BSStringT<char, -1, DynamicMemoryManagementPol> &, bool, bool);
    BSContainer::ForEachResult operator()(const BGSInventoryItem &);
    void BuildInvString(const BGSInventoryItem &);
    void AccumulateItemValue(const BGSInventoryItem &);
    unsigned int QTotalValue() const;
private:
    `anonymous-namespace'::GatherProgressDataFunctor & operator=(const `anonymous-namespace'::GatherProgressDataFunctor &);
    BSStringT<char, -1, DynamicMemoryManagementPol> & rInvString;  // 0x0
    unsigned int uiTotalValue;  // 0x8
    bool bCountQuest;  // 0xc
    bool bCountGold;  // 0xd
};

}  // namespace `anonymous-namespace'

class CheckGetMatchesPCLevelVisitor {
    CheckGetMatchesPCLevelVisitor(const CheckGetMatchesPCLevelVisitor &);
public:
    CheckGetMatchesPCLevelVisitor();
    BSContainer::ForEachResult operator()(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > & arHandle) const;
private:
    CheckGetMatchesPCLevelVisitor & operator=(const CheckGetMatchesPCLevelVisitor &);
};

class Show1stPersonMagicCasterVisitor {
public:
    Show1stPersonMagicCasterVisitor(bool abFirstPerson);
    bool operator()(ActorMagicCaster * apCaster);
private:
    bool bFirstPerson;  // 0x0
};

namespace `anonymous-namespace' {

class CheckForQuestTargetsUpdateFunctor {
public:
    CheckForQuestTargetsUpdateFunctor(TESObjectREFR *);
    BSContainer::ForEachResult operator()(TESQuest *, QuestTargetArray *);
private:
    TESObjectREFR * pMovingRef;  // 0x0
    BSContainer::ForEachResult eResult;  // 0x8
    ConditionCheckParams ParamData;  // 0x10
};

struct CombatingAGuardFunctor {
    CombatingAGuardFunctor();
    BSContainer::ForEachResult operator()(CombatGroup *);
    bool bCombatingAGuard;  // 0x0
};

}  // namespace `anonymous-namespace'

enum PICK_DIRECTIONS {
    PD_FRONT,
    PD_FRONT_RIGHT,
    PD_RIGHT,
    PD_BACK_RIGHT,
    PD_BACK,
    PD_BACK_LEFT,
    PD_LEFT,
    PD_FRONT_LEFT,
    PD_COUNT,
};

enum PICK_COLLISION {
    PC_FRONT = 1,
    PC_FRONT_RIGHT,
    PC_RIGHT = 4,
    PC_BACK_RIGHT = 8,
    PC_BACK = 16,
    PC_BACK_LEFT = 32,
    PC_LEFT = 64,
    PC_FRONT_LEFT = 128,
};

class AdjustFirstPersonLightMagicCasterVisitor {
public:
    AdjustFirstPersonLightMagicCasterVisitor(const NiPoint3 & arAdjustPos);
    bool operator()(ActorMagicCaster * apCaster);
private:
    NiPoint3 AdjustPos;  // 0x0
};

class FindReplacementSlotFunctor {
public:
    FindReplacementSlotFunctor();
    unsigned int QReplacementIndex() const;
    BSContainer::ForEachResult operator()(const BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5> > & arhRune, unsigned int auiArrayIndex);
private:
    unsigned int uiReplacementIndex;  // 0x0
    float fMaxAge;  // 0x4
};

class StatInventoryVisitor {
    StatInventoryVisitor(const StatInventoryVisitor &);
public:
    StatInventoryVisitor();
    BSContainer::ForEachResult operator()(const BGSInventoryItem & arItem);
private:
    StatInventoryVisitor & operator=(const StatInventoryVisitor &);
};

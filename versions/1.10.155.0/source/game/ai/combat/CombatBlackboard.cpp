#include "bscore/bsreadwritelock.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatblackboard.h"

#undef BS_FILE
#define BS_FILE "AI\\Combat\\CombatBlackboard.cpp"

CombatBlackboardMemberBase::CombatBlackboardMemberBase(const char *apName) : Name(apName) {}

CombatBlackboardMemberBase::~CombatBlackboardMemberBase() {}

CombatBlackboardFlag::CombatBlackboardFlag(const char *apName, unsigned int auiIndex) : Name(apName), uiFlag(1 << auiIndex) {
    AutoMemContext memContext(MC_AI_COMBAT, true, BS_FILE, 34);
    BSTSingletonImplicit<CombatBlackboardManager>::QInstance().AddFlag(this);
}

CombatBlackboard::CombatBlackboard() : uiFlags(0) {}

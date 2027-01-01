#include "bscore/bsreadwritelock.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatblackboard.h"

extern MEM_CONTEXT etMemContextS;

CombatBlackboardMemberBase::CombatBlackboardMemberBase(const char *apName) : Name(apName) {}

CombatBlackboardMemberBase::~CombatBlackboardMemberBase() {}

CombatBlackboardFlag::CombatBlackboardFlag(const char *apName, unsigned int auiIndex) : Name(apName), uiFlag(1 << auiIndex) {
    AutoMemContext memContext(MC_AI_COMBAT, true, __FILE__, __LINE__);
    BSTSingletonImplicit<CombatBlackboardManager>::QInstance().AddFlag(this);
}

CombatBlackboard::CombatBlackboard() : uiFlags(0) {}

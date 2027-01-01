#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bstpathingfactory.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpathingrequest.h"
#include "game/ai/combat/combatpathingrequest.local.h"

namespace {

AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestStandard, BSPathingRequest, 64> autoRegisterCombatPathingRequestStandard(CombatPathingRequestStandard::GetClassType());
AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestAdapter, BSPathingRequest, 64> autoRegisterCombatPathingRequestAdapter(CombatPathingRequestAdapter::GetClassType());
AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestMultiGoal, BSPathingRequest, 64> autoRegisterCombatPathingRequestMultiGoal(CombatPathingRequestMultiGoal::GetClassType());
AutoRegisterPathBuilderFactory<CombatPathingRequestStandard, CombatPathingRequestBuilder> autoRegisterCombatPathingRequestStandardBuilder(CombatPathingRequestStandard::GetClassType());
AutoRegisterPathBuilderFactory<CombatPathingRequestMultiGoal, CombatPathingRequestBuilder> autoRegisterCombatPathingRequestMultiGoalBuilder(CombatPathingRequestMultiGoal::GetClassType());
AutoRegisterCombatObject<CombatPathingSearchArea> registerCombatPathingSearchArea;
AutoRegisterCombatObject<CombatPathingDebugData> registerCombatPathingDebugData;

}  // namespace

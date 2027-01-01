#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bspathingstart.h"
#include "bspathfinding/bstpathingfactory.h"
#include "bspathfinding/imovementparameters.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpathbuilder.h"
#include "game/ai/combat/combatpathingrequest.h"
#include "game/ai/combat/combatpathingrequest.local.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

bool CombatPathingRequest::StartSearch(CombatNavmeshSearch *) {
    return true;
}

bool CombatPathingRequest::FinishSearch(CombatNavmeshSearch *) {
    return true;
}

unsigned int CombatPathingRequest::GetBuilderType() const {
    return 0;
}

CombatPathBuilder * CombatPathingRequest::CreateBuilder(const BSTSmartPointer<BSPathingSolution> &) {
    return 0;
}

namespace {

AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestStandard, BSPathingRequest, 64> autoRegisterCombatPathingRequestStandard(CombatPathingRequestStandard::GetClassType());
AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestAdapter, BSPathingRequest, 64> autoRegisterCombatPathingRequestAdapter(CombatPathingRequestAdapter::GetClassType());
AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestMultiGoal, BSPathingRequest, 64> autoRegisterCombatPathingRequestMultiGoal(CombatPathingRequestMultiGoal::GetClassType());
AutoRegisterPathBuilderFactory<CombatPathingRequestStandard, CombatPathingRequestBuilder> autoRegisterCombatPathingRequestStandardBuilder(CombatPathingRequestStandard::GetClassType());
AutoRegisterPathBuilderFactory<CombatPathingRequestMultiGoal, CombatPathingRequestBuilder> autoRegisterCombatPathingRequestMultiGoalBuilder(CombatPathingRequestMultiGoal::GetClassType());
AutoRegisterCombatObject<CombatPathingSearchArea> registerCombatPathingSearchArea;
AutoRegisterCombatObject<CombatPathingDebugData> registerCombatPathingDebugData;

}  // namespace

float CombatPathingRequest::GetSpeed() const {
    IMovementParameters *source = spDefaultParameters.GetPtr();
    if (source)
        return source->GetMaxSpeed();
    return 1.0f;
}

bool CombatPathingRequest::SetupSearch(CombatNavmeshSearch *) {
    return true;
}

void CombatPathingRequest::FinishedSearch(CombatNavmeshSearch *apSearch) {
}

void CombatPathingRequest::AddAlternatePathStart(const BSPathingStart &arPathStart) {
    AddOptionalStart(arPathStart.QLocation(), arPathStart.QLocation().QClientByteMasked(3) == 1, arPathStart.QTangent(),
        arPathStart.QLocation().QClientByteMasked(8) != 0);
}

void CombatPathingRequest::RemoveSearchAreas(unsigned short ausSearchAreaID) {
    if (spSearchArea)
        spSearchArea->RemoveShapes(ausSearchAreaID);
}

void CombatPathingRequest::SetUpdatingPath(const BSTSmartPointer<BSPathingSolution> &arspPath) {
    spUpdatingPath = arspPath;
}

#include "bscore/bscoretypes.h"
#include "bscore/bsttuple.h"
#include "bsmain/bspointerhandle.h"
#include "game/ai/combat/combatmathutilities.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/misc/bgsobjectvisibilitymanager.h"
#include "shared/tesforms/world/tesobjectrefr.h"

BGSObjectVisibilityManager::~BGSObjectVisibilityManager() {
    BGSObjectVisibilityManager::ClearData();
}

unsigned int BGSObjectVisibilityManager::CalculateVisibilityCount(const NiPoint3 &arStart, const NiPoint3 &arEnd, unsigned int auiMaxCount) {
    unsigned int uiresult = 0;

    CombatMathUtilities::LineSegment segment(arStart, arEnd);

    ReferenceVisibilityMap.ForEach([&](BSPointerHandle<TESObjectREFR>, const BSTTuple<CombatMathUtilities::Box, float> &arVisibilityData) -> BSContainer::ForEachResult {
        if (CombatMathUtilities::CheckIntersection(segment, CombatMathUtilities::Sphere(arVisibilityData.First.QCenter(), arVisibilityData.Second))) {
            if (CombatMathUtilities::CheckIntersection(segment, arVisibilityData.First))
                ++uiresult;
        }

        return uiresult < auiMaxCount ? BSContainer::Continue : BSContainer::Stop;
    });
    return uiresult;
}

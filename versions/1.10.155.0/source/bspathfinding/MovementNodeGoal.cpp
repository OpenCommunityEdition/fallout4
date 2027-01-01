#include <float.h>
#include "bscore/bscrc32.h"
#include "bspathfinding/movementnodegoal.h"

extern unsigned int icrc;
namespace BSCRC32 { unsigned int GenerateCRC(unsigned int &, const char *, ForceCaseMode, unsigned int); }

MovementNodeGoal::MovementNodeGoal() : fPathingDistanceToStoppingPoint(FLT_MAX), fSpeedAtGoal(0.0f), bSoftGoalRadius(true) {}

MovementNodeGoal::~MovementNodeGoal() {}

unsigned int MovementNodeGoal::QNodeType() const {
    if (icrc == 0)
        BSCRC32::GenerateCRC(icrc, "MovementNodeGoal", BSCRC32::FORCE_CASE_NONE, 0);
    return icrc;
}

unsigned int MovementNodeGoal::QClassNodeType() {
    if (icrc == 0)
        BSCRC32::GenerateCRC(icrc, "MovementNodeGoal", BSCRC32::FORCE_CASE_NONE, 0);
    return icrc;
}

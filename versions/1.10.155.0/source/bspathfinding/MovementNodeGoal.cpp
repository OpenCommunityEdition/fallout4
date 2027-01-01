#include <float.h>
#include "bspathfinding/movementnodegoal.h"

MovementNodeGoal::MovementNodeGoal() : fPathingDistanceToStoppingPoint(FLT_MAX), fSpeedAtGoal(0.0f), bSoftGoalRadius(true) {}

MovementNodeGoal::~MovementNodeGoal() {}

#include "havok/physics/physics/dynamics/simulation/multithreaded/hknpmultithreadedsimulation.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"

void hknpMultithreadedSimulation::checkConsistency(hknpWorld *apHknpWorld, int aiValue) {
    checkConsistencyOfCollisionCaches(apHknpWorld, aiValue, false);
}

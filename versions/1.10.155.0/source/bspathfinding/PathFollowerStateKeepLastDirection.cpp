#include "bspathfinding/ipathfollowerstate.h"
#include "bspathfinding/pathfollowerstatekeeplastdirection.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

PathFollowerStateKeepLastDirection::~PathFollowerStateKeepLastDirection() {}

void PathFollowerStateKeepLastDirection::Init(const NiPoint3A &arLastDirectionEuler, float afLastSpeed,
                                              const ICheckEndReachedFunctor &arCheckEndReachedFunctor) {
    LastDirectionEuler = arLastDirectionEuler;
    fLastSpeed = afLastSpeed;
    pCheckEndReachedFunctor = &arCheckEndReachedFunctor;
}

void PathFollowerStateKeepLastDirection::Init(const NiPoint3A &arLastDirectionEuler) {
    LastDirectionEuler = arLastDirectionEuler;
}

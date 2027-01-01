#include "bscore/bscrc32.h"
#include "bspathfinding/movementnodeavoidance.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

extern unsigned int icrc;
namespace BSCRC32 { unsigned int GenerateCRC(unsigned int &, const char *, ForceCaseMode, unsigned int); }

MovementNodeAvoidance::MovementNodeAvoidance() : Location(NiPoint3::INFINITY_POINT3), fRadius(0.0f) {}

MovementNodeAvoidance::MovementNodeAvoidance(const NiPoint3 &arLocation, float afRadius) : Location(arLocation), fRadius(afRadius) {}

MovementNodeAvoidance::~MovementNodeAvoidance() {}

unsigned int MovementNodeAvoidance::QNodeType() const {
    if (icrc == 0)
        BSCRC32::GenerateCRC(icrc, "MovementNodeAvoidance", BSCRC32::FORCE_CASE_NONE, 0);
    return icrc;
}

unsigned int MovementNodeAvoidance::QClassNodeType() {
    if (icrc == 0)
        BSCRC32::GenerateCRC(icrc, "MovementNodeAvoidance", BSCRC32::FORCE_CASE_NONE, 0);
    return icrc;
}

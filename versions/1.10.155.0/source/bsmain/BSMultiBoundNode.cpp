#include "bsmain/bsmultibound.h"
#include "bsmain/bsmultiboundnode.h"
#include "bsmain/bsmultiboundshape.h"
#include "bsmain/bsocclusionshape.h"
#include "gamebryo/corelibs/nimain/nicullingprocess.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

bool BSMultiBoundNode::VisibleAgainstActiveOccluders(NiPoint3 &akViewPoint, NiCullingProcess &akCuller, BSOcclusionShape *apOccluder) {
    return spMultiBound->QShape()->VisibleAgainstActiveOccluders(akViewPoint, akCuller, apOccluder);
}

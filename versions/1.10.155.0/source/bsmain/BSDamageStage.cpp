#include "bsmain/bsdamagestage.h"
#include "bsmain/bsrangenode.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"

void BSDamageStage::CopyMembers(BSDamageStage *pDest, NiCloningProcess &arCloneData) {
    BSRangeNode::CopyMembers(pDest, arCloneData);
}

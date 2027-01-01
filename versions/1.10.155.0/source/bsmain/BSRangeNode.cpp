#include "bsmain/bsninode.h"
#include "bsmain/bsrangenode.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

BSRangeNode::BSRangeNode() : bEnabled(true), cCurrent(0), cMin(0), cMax(255) {}

BSRangeNode::BSRangeNode(NiNode *apNode) : BSNiNode(apNode, true), bEnabled(true), cCurrent(0), cMin(0), cMax(255) {}

void BSRangeNode::CopyMembers(BSRangeNode *pDest, NiCloningProcess &arCloneData) {
    BSNiNode::CopyMembers(pDest, arCloneData);
    pDest->cMin = cMin;
    pDest->cMax = cMax;
    pDest->SetCurrent(cCurrent);
}

void BSRangeNode::LinkObject(NiStream &arStream) {
    NiNode::LinkObject(arStream);
}

void BSRangeNode::SaveBinary(NiStream &arStream) {
    NiNode::SaveBinary(arStream);
    unsigned char ucMin = cMin;
    NiStreamSaveBinary(arStream, ucMin);
    ucMin = cMax;
    NiStreamSaveBinary(arStream, ucMin);
    ucMin = cCurrent;
    NiStreamSaveBinary(arStream, ucMin);
}

#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/world/tesobjectcell_reference.local.h"

namespace {

BSChildLockExtra::~BSChildLockExtra() {}

bool QueuedAttachData::VerifyChildHasNotMoved() const {
    return true;
}

void QueuedNodeAttaches::QParent(NiPointer<NiNode> &arspParent) const {
    arspParent = spParentNode;
}

FindUserControlledClipGenerator::FindUserControlledClipGenerator() : bHasUserControlledGenerator(false) {}

}  // namespace

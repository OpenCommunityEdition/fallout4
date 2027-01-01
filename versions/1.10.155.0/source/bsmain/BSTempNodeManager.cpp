#include "bsmain/bstempnodemanager.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"

BSTempNode::~BSTempNode() {}

BSTempNodeManager::~BSTempNodeManager() {}

void BSTempNodeManager::UpdateDownwardPass(NiUpdateData &UpdateData, unsigned int uFlags) {
    RemoveExpired(UpdateData.fTime);
    NiNode::UpdateDownwardPass(UpdateData, uFlags);
}

void BSTempNodeManager::UpdateTransformAndBounds(NiUpdateData &UpdateData) {
    RemoveExpired(UpdateData.fTime);
    NiNode::UpdateTransformAndBounds(UpdateData);
}

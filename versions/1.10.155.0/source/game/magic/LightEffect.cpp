#include "game/magic/lighteffect.local.h"
#include "gamebryo/corelibs/nimain/niavobject.h"

namespace {

AttachLightHitEffectVisitor::AttachLightHitEffectVisitor(NiAVObject *apRoot) : pRoot(apRoot), pNode(0), bAllAttached(true) {}

NiAVObject *AttachLightHitEffectVisitor::QNode() {
    return pNode;
}

bool AttachLightHitEffectVisitor::QAllAttached() const {
    return bAllAttached;
}

}  // namespace

#include "bscore/bstarray.h"
#include "bshavok/bhkcharacterproxy.h"
#include "bshavok/bhknpcollisionobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

void bhkCharacterProxy::GatherCollectorCollisionObjects(BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> &arColObjA) const {
    m_ignoredCollisionStartCollector.GatherCollisionObjects(arColObjA);
}

void bhkCharacterProxy::ClearCollectorCollisionData() {
    m_ignoredCollisionStartCollector.ClearCollisionData();
}

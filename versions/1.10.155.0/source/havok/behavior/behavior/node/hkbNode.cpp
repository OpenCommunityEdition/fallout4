#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/node/hkbbindable.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkbasetypes.h"

bool hkbNode::isValid(const hkbCharacter *apHkbCharacter, hkStringPtr &arStringPtr) const {
    return m_type.val() != 0;
}

hkReferencedObject *hkbNode::createInternalState() {
    return 0;
}

void hkbNode::getActiveVariables(hkPointerMap<int, bool, hkContainerHeapAllocator> &target) const {
    BoundVariablesCollector context;
    context.m_variablesMap = &target;
    const_cast<hkbNode *>(this)->collectBindables(context);
    const_cast<hkbNode *>(this)->getActiveVariablesSpecial(target);
}

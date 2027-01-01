#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/common/base/types/hkbasetypes.h"

bool hkbNode::isValid(const hkbCharacter *apHkbCharacter, hkStringPtr &arStringPtr) const {
    return m_type.val() != 0;
}

hkReferencedObject *hkbNode::createInternalState() {
    return 0;
}

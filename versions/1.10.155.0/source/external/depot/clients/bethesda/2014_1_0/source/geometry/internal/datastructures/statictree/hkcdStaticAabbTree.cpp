#include "external/depot/clients/bethesda/2014_1_0/source/geometry/internal/datastructures/statictree/hkcdstaticaabbtree.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

hkcdStaticAabbTree::hkcdStaticAabbTree() : m_treePtr(0) {
    m_shouldDeleteTree = true;
}

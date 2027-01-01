#include "external/depot/clients/bethesda/2014_1_0/source/geometry/internal/datastructures/dynamictree/hkcddynamicaabbtree.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h"

void hkcdDynamicAabbTree::optimizeIncremental(int passes, int lookahead) {
    static_cast<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> *>(m_treePtr)->optimizeIncremental(passes, lookahead);
}

#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h"
#include "havok/physics/internal/collide/shape/composite/compound/hknpcompoundshapeinternals.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/dynamic/hknpdynamiccompoundshape.h"

void hknpDynamicCompoundShape::optimize() {
    hknpDynamicCompoundShapeData *holder = m_boundingVolumeData;
    int count = 1;
    holder->m_aabbTree.optimizeIncremental(count, count + 1);
}

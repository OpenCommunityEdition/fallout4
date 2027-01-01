#include "external/depot/clients/bethesda/2014_1_0/source/geometry/internal/datastructures/simdtree/hkcdsimdtree.local.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/geometry/internal/datastructures/simdtree/hkcdsimdtree.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"

namespace hkcdSimdTreeUtils { int getMaxDepth(const hkcdSimdTree::Node *, int, int); }

namespace hkcdSimdTreeUtils {

Build::Range::Range() {}

Build::Range::Range(int origin, int size, int root) : m_origin(origin), m_size(size), m_root(root) {}

void Build::EmptyRunnable::run() {}

Build::GetLeafAabbFromAabbs::GetLeafAabbFromAabbs(const hkAabb *aabbs) : m_aabbs(aabbs) {}

Build::GetLeafAabbFromSpheres::GetLeafAabbFromSpheres(const hkVector4f *spheres) : m_spheres(spheres) {}

Build::GetLeafAabbFromICustomRefit::GetLeafAabbFromICustomRefit(const hkcdSimdTree::ICustomRefit *customRefit) :
                                                                m_customRefit(customRefit) {}

Build::IRefit::~IRefit() {}

}  // namespace hkcdSimdTreeUtils

int hkcdSimdTree::getDepth(unsigned int root) const {
    return hkcdSimdTreeUtils::getMaxDepth(&m_nodes[0], root, 0);
}

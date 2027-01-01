// The inline functions and templates of headers that the original's compiler wrote out for hkcdSimdTreeOutOfLine.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "external/depot/clients/bethesda/2014_1_0/source/geometry/internal/datastructures/simdtree/hkcdsimdtree.inl"
#include "external/depot/clients/bethesda/2014_1_0/source/geometry/internal/datastructures/simdtree/hkcdsimdtreeoutofline.local.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/geometry/internal/datastructures/simdtree/hkcdsimdtree.h"
#include "havok/geometry/internal/datastructures/simdtree/hkcdsimdtree.inl"

template void hkcdSimdTree::aabbOverlaps<hkcdSimdTreeUtils::LeafCollectorQuery>(hkcdSimdTree::TransposedAabb const &, hkcdSimdTreeUtils::LeafCollectorQuery &, unsigned int) const;
template void hkcdSimdTreeUtils::queryHasNoFlush::flushIfNeeded<hkcdSimdTreeUtils::LeafCollectorQuery>(hkcdSimdTreeUtils::LeafCollectorQuery &);
template void hkIntVector::setBroadcast<2>(hkIntVector const &);

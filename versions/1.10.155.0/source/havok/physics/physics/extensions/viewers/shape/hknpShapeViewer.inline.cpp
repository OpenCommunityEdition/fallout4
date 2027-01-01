// The inline functions and templates of headers that the original's compiler wrote out for hknpShapeViewer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#endif

#ifdef BETAVERSION
template void hkAlgorithm::explicitStackQuickSort<hknpBodyId>(hknpBodyId *, int);
template hkInplaceArray<hknpBodyId, 1, hkContainerHeapAllocator>::~hkInplaceArray<hknpBodyId, 1, hkContainerHeapAllocator>();
template unsigned int hkAlgorithm::less<hknpBodyId>::operator()(hknpBodyId const &, hknpBodyId const &);
template hknpBodyId & hkArrayBase<hknpBodyId>::back();
#endif

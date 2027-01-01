// The inline functions and templates of headers that the original's compiler wrote out for hknpCharacterProxy_Manifold.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hknpClosestPointsQueryResult;

#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/internal/simplexsolver/hksimplexsolver.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionresult.h"
#include "havok/source/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxy.h"

template hknpCharacterProxy::Contact * hkAllocateStack<hknpCharacterProxy::Contact>(int, char const *);
template void hkDeallocateStack<hknpCharacterProxy::Contact>(hknpCharacterProxy::Contact *, int);
template hkLocalArray<hknpCharacterProxy::Contact>::hkLocalArray(int);
template hkLocalArray<hknpCharacterProxy::Contact>::~hkLocalArray();
template hknpCharacterProxy::Contact const & hkArrayBase<hknpCharacterProxy::Contact>::operator[](int) const;
template hkResult hkArrayBase<hknpCharacterProxy::Contact>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hknpCharacterProxy::Contact>::removeAt(int);
template hkResult hkArray<hkSurfaceConstraintInfo, hkContainerHeapAllocator>::reserve(int);
template void hkArrayBase<hkSurfaceConstraintInfo>::setSizeUnchecked(int);
template hkBool hkLocalArray<hknpCharacterProxy::Contact>::wasReallocated() const;

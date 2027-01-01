// The inline functions and templates of headers that the original's compiler wrote out for hclSimulationSetupMesh.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#endif

#ifdef BETAVERSION
template hkArray<hkBool, hkContainerHeapAllocator>::hkArray(int, hkBool const &);
template hkArray<int, hkContainerHeapAllocator> const & hkArrayBase<hkArray<int, hkContainerHeapAllocator>>::operator[](int) const;
#endif

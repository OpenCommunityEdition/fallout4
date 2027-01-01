// The inline functions and templates of headers that the original's compiler wrote out for hkbBindable.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbBindableCollector;
class __declspec(dllexport) hkbVariableBindingSet;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/node/hkbbindable.h"
#include "havok/source/behavior/behavior/variables/hkbvariablebindingset.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

template void hkArrayUtil::constructWithCopy<hkbBindable *>(hkbBindable **, int, hkbBindable *const &, hkTrait::TraitBool<1>);
template void hkRefPtr<hkbVariableBindingSet>::operator=(hkbVariableBindingSet *);
template hkbBindable *& hkArrayBase<hkbBindable *>::operator[](int);
template hkbVariableBindingSet::Binding & hkArrayBase<hkbVariableBindingSet::Binding>::operator[](int);
template void hkArrayBase<hkbBindable *>::_optimizeCapacity(hkMemoryAllocator &, int, unsigned int);
template void hkArrayBase<hkbBindable *>::_pushBack(hkMemoryAllocator &, hkbBindable *const &);
template int hkArrayBase<hkbBindable *>::getSize() const;
template int hkArrayBase<hkbVariableBindingSet::Binding>::getSize() const;
template void hkArray<hkbBindable *, hkContainerHeapAllocator>::optimizeCapacity(int, unsigned int);
template void hkArray<hkbBindable *, hkContainerHeapAllocator>::pushBack(hkbBindable *const &);

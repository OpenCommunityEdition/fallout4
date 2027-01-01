// The inline functions and templates of headers that the original's compiler wrote out for bhkConstraintChain.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hkpConstraintChainInstance;
class __declspec(dllexport) bhkConstraintChain;
#endif

#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#endif

#ifdef BETAVERSION
// template void hkArrayUtil::construct<bhkEntity *>(bhkEntity **, int, hkTrait::TraitBool<1>);
#ifndef BETAVERSION
template void hkArrayUtil::destruct<bhkEntity *>(bhkEntity **, int, hkTrait::TraitBool<1>);
#endif
#ifndef BETAVERSION
template hkArray<bhkEntity *, hkContainerHeapAllocator>::hkArray();
#endif
#ifndef BETAVERSION
template hkArrayBase<bhkEntity *>::hkArrayBase();
#endif
#ifndef BETAVERSION
template hkArray<bhkEntity *, hkContainerHeapAllocator>::~hkArray();
#endif
#ifndef BETAVERSION
template hkArrayBase<bhkEntity *>::~hkArrayBase();
#endif
#ifndef BETAVERSION
template bhkEntity *& hkArrayBase<bhkEntity *>::operator[](int);
#endif
#ifndef BETAVERSION
template void hkArrayBase<bhkEntity *>::_clearAndDeallocate(hkMemoryAllocator &);
#endif
#ifndef BETAVERSION
template hkResult hkArrayBase<bhkEntity *>::_reserve(hkMemoryAllocator &, int);
#endif
#ifndef BETAVERSION
template void hkArrayBase<bhkEntity *>::_setSize(hkMemoryAllocator &, int);
#endif
#ifndef BETAVERSION
template void hkArrayBase<bhkEntity *>::clear();
#endif
#ifndef BETAVERSION
template void hkArray<bhkEntity *, hkContainerHeapAllocator>::clearAndDeallocate();
#endif
#ifndef BETAVERSION
template int hkArrayBase<bhkEntity *>::getCapacity() const;
#endif
#ifndef BETAVERSION
template int hkArrayBase<bhkEntity *>::getSize() const;
#endif
#ifndef BETAVERSION
template void hkArray<bhkEntity *, hkContainerHeapAllocator>::setSize(int);
#endif
#endif

// The inline functions and templates of headers that the original's compiler wrote out for hkpWorldObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/properties/hksimpleproperty.h"
#endif

#ifdef BETAVERSION
template hkArray<hkSimpleProperty, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkSimpleProperty, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkSimpleProperty>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkSimpleProperty>::hkArrayBase();
template hkSimpleProperty & hkArrayBase<hkSimpleProperty>::operator[](int);
template void hkArrayBase<hkSimpleProperty>::removeAtAndCopy(int);
#endif

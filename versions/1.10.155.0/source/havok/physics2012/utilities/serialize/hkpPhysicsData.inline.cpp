// The inline functions and templates of headers that the original's compiler wrote out for hkpPhysicsData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpPhysicsSystemWithContacts;
class __declspec(dllexport) hkpWorld;
class __declspec(dllexport) hkpWorldCinfo;
class __declspec(dllexport) hkpPhysicsSystem;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"



template hkArray<hkpPhysicsSystem *, hkContainerHeapAllocator>::hkArray();

template hkArrayBase<hkpPhysicsSystem *>::hkArrayBase();


template hkpPhysicsSystem *& hkArrayBase<hkpPhysicsSystem *>::operator[](int);





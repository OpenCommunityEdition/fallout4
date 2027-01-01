// The inline functions and templates of headers that the original's compiler wrote out for hkxAttributeGroupReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkxAttributeGroup;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/scenedata/attributes/hkxattributegroup.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/scenedata/attributes/hkxattribute.h"
#include "havok/source/common/scenedata/attributes/hkxattributegroup.h"

template hkArray<hkxAttribute, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkxAttribute>::hkArrayBase(hkFinishLoadedObjectFlag);

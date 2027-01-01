// The inline functions and templates of headers that the original's compiler wrote out for hkxVertexDescription.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/scenedata/mesh/hkxvertexdescription.h"

template hkArray<hkxVertexDescription::ElementDecl, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkxVertexDescription::ElementDecl>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkBool hkEnum<hkxVertexDescription::DataType, unsigned short>::operator!=(hkxVertexDescription::DataType) const;
template hkBool hkEnum<hkxVertexDescription::DataUsage, unsigned short>::operator!=(hkxVertexDescription::DataUsage) const;

// The inline functions and templates of headers that the original's compiler wrote out for hkxVertexBuffer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkxVertexBuffer;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/scenedata/mesh/hkxvertexbuffer.h"
#include "havok/common/scenedata/mesh/hkxvertexdescription.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/scenedata/mesh/hkxvertexbuffer.h"
#include "havok/source/common/scenedata/mesh/hkxvertexdescription.h"

template hkEnum<hkxVertexDescription::DataType, unsigned short>::hkEnum(hkxVertexDescription::DataType);
template hkEnum<hkxVertexDescription::DataUsage, unsigned short>::hkEnum(hkxVertexDescription::DataUsage);
template hkBool hkEnum<hkxVertexDescription::DataType, unsigned short>::operator==(hkxVertexDescription::DataType) const;
template hkxVertexDescription::ElementDecl const & hkArrayBase<hkxVertexDescription::ElementDecl>::operator[](int) const;
template unsigned short * hkArrayBase<unsigned short>::_expandBy(hkMemoryAllocator &, int);
template unsigned short * hkArray<unsigned short, hkContainerHeapAllocator>::expandBy(int);

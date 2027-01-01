// The inline functions and templates of headers that the original's compiler wrote out for hkMemoryMeshSystem.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkDefaultCompoundMeshBody;
class __declspec(dllexport) hkDefaultCompoundMeshShape;
class __declspec(dllexport) hkMemoryMeshBody;
class __declspec(dllexport) hkMemoryMeshShape;
class __declspec(dllexport) hkMemoryMeshTexture;
class __declspec(dllexport) hkMemoryMeshSystem;
class __declspec(dllexport) hkMeshSystem;

#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/geometryutilities/mesh/hkmeshbody.h"
#include "havok/common/geometryutilities/mesh/hkmeshsystem.h"
#include "havok/common/geometryutilities/mesh/hkmeshvertexbuffer.h"
#include "havok/common/geometryutilities/mesh/memory/hkmemorymeshbody.h"
#include "havok/common/geometryutilities/mesh/memory/hkmemorymeshshape.h"
#include "havok/common/geometryutilities/mesh/memory/hkmemorymeshtexture.h"
#include "havok/common/geometryutilities/mesh/skin/hkskinnedmeshshape.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template int hkPointerMap<hkMeshBody *, int, hkContainerHeapAllocator>::LoadCast<int>(unsigned __int64);
template hkMeshBody * hkPointerMap<hkMeshBody *, int, hkContainerHeapAllocator>::LoadCast<hkMeshBody *>(unsigned __int64);
template unsigned __int64 hkPointerMap<hkMeshBody *, int, hkContainerHeapAllocator>::StoreCast<int>(int);
template unsigned __int64 hkPointerMap<hkMeshBody *, int, hkContainerHeapAllocator>::StoreCast<hkMeshBody *>(hkMeshBody *);
template hkPointerMap<hkMeshBody *, int, hkContainerHeapAllocator>::hkPointerMap();
template hkRefPtr<hkMeshMaterialRegistry>::hkRefPtr();
template hkPointerMap<hkMeshBody *, int, hkContainerHeapAllocator>::~hkPointerMap();
template hkRefPtr<hkMeshMaterialRegistry>::~hkRefPtr();
template void hkRefPtr<hkMeshMaterialRegistry>::operator=(hkMeshMaterialRegistry *);
template struct EmitConversion<hkRefPtr<hkMeshMaterialRegistry>, hkMeshMaterialRegistry *>;
template hkMeshMaterialRegistry * hkRefPtr<hkMeshMaterialRegistry>::operator->() const;
template hkMeshBody * hkPointerMapCast<hkMeshBody *, unsigned __int64>::LoadCast(unsigned __int64);
template unsigned __int64 hkPointerMapCast<hkMeshBody *, unsigned __int64>::StoreCast(hkMeshBody *);
template Dummy * hkPointerMap<hkMeshBody *, int, hkContainerHeapAllocator>::findKey(hkMeshBody *) const;
template unsigned char hkFlags<hkVertexFormat::HintFlags, unsigned char>::get() const;
template Dummy * hkPointerMap<hkMeshBody *, int, hkContainerHeapAllocator>::getIterator() const;
template hkMeshBody * hkPointerMap<hkMeshBody *, int, hkContainerHeapAllocator>::getKey(Dummy *) const;
template int hkPointerMap<hkMeshBody *, int, hkContainerHeapAllocator>::getSize() const;
template int hkPointerMap<hkMeshBody *, int, hkContainerHeapAllocator>::getValue(Dummy *) const;
template unsigned int hkPointerMap<hkMeshBody *, int, hkContainerHeapAllocator>::insert(hkMeshBody *, int);
template hkBool hkPointerMap<hkMeshBody *, int, hkContainerHeapAllocator>::isValid(Dummy *) const;
template hkResult hkPointerMap<hkMeshBody *, int, hkContainerHeapAllocator>::remove(hkMeshBody *);
template void hkPointerMap<hkMeshBody *, int, hkContainerHeapAllocator>::setValue(Dummy *, int);
template hkMeshMaterialRegistry * hkRefPtr<hkMeshMaterialRegistry>::val() const;

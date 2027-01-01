// The inline functions and templates of headers that the original's compiler wrote out for hkBuiltinTypeRegistry.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkDynamicClassNameRegistry;
class __declspec(dllexport) hkVtableClassRegistry;
class __declspec(dllexport) hkBuiltinTypeRegistry;
class __declspec(dllexport) hkDefaultClassNameRegistry;
class __declspec(dllexport) hkTypeInfoRegistry;
class __declspec(dllexport) hkClassNameRegistry;
class __declspec(dllexport) hkTypeInfo;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/object/hksingleton.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/base/reflection/registry/hkclassnameregistry.h"
#include "havok/common/base/reflection/registry/hkdefaultclassnameregistry.h"
#include "havok/common/base/reflection/registry/hkdynamicclassnameregistry.h"
#include "havok/common/base/reflection/registry/hktypeinforegistry.h"
#include "havok/common/base/reflection/registry/hkvtableclassregistry.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/serialize/util/hkbuiltintyperegistry.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/object/hksingleton.h"
#include "havok/source/common/base/reflection/registry/hkclassnameregistry.h"
#include "havok/source/common/base/reflection/registry/hktypeinforegistry.h"
#include "havok/source/common/base/reflection/registry/hkvtableclassregistry.h"
#include "havok/source/common/serialize/util/hkbuiltintyperegistry.h"

template hkClass const * hkPointerMap<void const *, hkClass const *, hkContainerHeapAllocator>::LoadCast<hkClass const *>(unsigned __int64);
template unsigned __int64 hkPointerMap<void const *, hkClass const *, hkContainerHeapAllocator>::StoreCast<hkClass const *>(hkClass const *);
template unsigned __int64 hkPointerMap<void const *, hkClass const *, hkContainerHeapAllocator>::StoreCast<void const *>(void const *);
template void hkArrayUtil::construct<hkClass const *>(hkClass const **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkClass const *>(hkClass const **, int, hkClass const *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkClass const *>(hkClass const **, int, hkTrait::TraitBool<1>);
template hkArray<hkClass const *, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkClass const *>::hkArrayBase();
template hkPointerMap<void const *, hkClass const *, hkContainerHeapAllocator>::hkPointerMap();
template hkSingleton<hkBuiltinTypeRegistry>::hkSingleton();
template hkSingleton<hkDefaultClassNameRegistry>::hkSingleton();
template hkSingleton<hkVtableClassRegistry>::hkSingleton();
template hkStringMap<hkClass const *, hkContainerHeapAllocator>::hkStringMap();
template hkArray<hkClass const *, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkClass const *>::~hkArrayBase();
template hkPointerMap<void const *, hkClass const *, hkContainerHeapAllocator>::~hkPointerMap();
template hkStringMap<hkClass const *, hkContainerHeapAllocator>::~hkStringMap();
template hkClass const *& hkArrayBase<hkClass const *>::operator[](int);
template hkClass const * hkPointerMapCast<hkClass const *, unsigned __int64>::LoadCast(unsigned __int64);
template unsigned __int64 hkPointerMapCast<hkClass const *, unsigned __int64>::StoreCast(hkClass const *);
template unsigned __int64 hkPointerMapCast<void const *, unsigned __int64>::StoreCast(void const *);
template void hkArrayBase<hkClass const *>::_clearAndDeallocate(hkMemoryAllocator &);
template hkClass const *& hkArrayBase<hkClass const *>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hkClass const *>::_pushBack(hkMemoryAllocator &, hkClass const *const &);
template void hkArrayBase<hkClass const *>::clear();
template void hkArray<hkClass const *, hkContainerHeapAllocator>::clearAndDeallocate();
template hkClass const *& hkArray<hkClass const *, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hkClass const *>::getCapacity() const;
template hkDefaultClassNameRegistry & hkSingleton<hkDefaultClassNameRegistry>::getInstance();
template hkTypeInfoRegistry & hkSingleton<hkTypeInfoRegistry>::getInstance();
template hkVtableClassRegistry & hkSingleton<hkVtableClassRegistry>::getInstance();
template Dummy * hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>>::getIterator() const;
template Dummy * hkPointerMap<void const *, hkClass const *, hkContainerHeapAllocator>::getIterator() const;
template Dummy * hkStringMap<hkClass const *, hkContainerHeapAllocator>::getIterator() const;
template Dummy * hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>>::getNext(Dummy *) const;
template Dummy * hkPointerMap<void const *, hkClass const *, hkContainerHeapAllocator>::getNext(Dummy *) const;
template Dummy * hkStringMap<hkClass const *, hkContainerHeapAllocator>::getNext(Dummy *) const;
template int hkArrayBase<hkClass const *>::getSize() const;
template unsigned __int64 hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>>::getValue(Dummy *) const;
template hkClass const * hkPointerMap<void const *, hkClass const *, hkContainerHeapAllocator>::getValue(Dummy *) const;
template hkClass const * hkStringMap<hkClass const *, hkContainerHeapAllocator>::getValue(Dummy *) const;
template hkClass const * hkPointerMap<void const *, hkClass const *, hkContainerHeapAllocator>::getWithDefault(void const *, hkClass const *) const;
template hkClass const * hkStringMap<hkClass const *, hkContainerHeapAllocator>::getWithDefault(char const *, hkClass const *) const;
template void hkStringMap<hkClass const *, hkContainerHeapAllocator>::insert(char const *, hkClass const *);
template hkBool hkSingleton<hkDefaultClassNameRegistry>::isInitialised();
template hkBool hkSingleton<hkTypeInfoRegistry>::isInitialised();
template hkBool hkSingleton<hkVtableClassRegistry>::isInitialised();
template hkBool hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>>::isValid(Dummy *) const;
template unsigned int hkMapOperations<unsigned __int64>::isValid(unsigned __int64);
template hkBool hkPointerMap<void const *, hkClass const *, hkContainerHeapAllocator>::isValid(Dummy *) const;
template hkBool hkStringMap<hkClass const *, hkContainerHeapAllocator>::isValid(Dummy *) const;
template void hkArray<hkClass const *, hkContainerHeapAllocator>::pushBack(hkClass const *const &);
template void hkSingleton<hkDefaultClassNameRegistry>::replaceInstance(hkDefaultClassNameRegistry *);
template void hkSingleton<hkTypeInfoRegistry>::replaceInstance(hkTypeInfoRegistry *);
template void hkSingleton<hkVtableClassRegistry>::replaceInstance(hkVtableClassRegistry *);

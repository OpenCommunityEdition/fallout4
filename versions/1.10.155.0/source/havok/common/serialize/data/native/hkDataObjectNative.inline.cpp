// The inline functions and templates of headers that the original's compiler wrote out for hkDataObjectNative.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkDataWorldNative;
class __declspec(dllexport) hkClassAccessor;
class __declspec(dllexport) hkClassMember;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/relarray/hkrelarray.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkclassmemberaccessor.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/serialize/data/hkdataobjectimpl.h"
#include "havok/common/serialize/data/native/hkdataobjectnative.h"
#include "havok/common/serialize/data/native/hkdataobjectnative.local.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/relarray/hkrelarray.h"
#include "havok/source/common/base/reflection/registry/hkclassnameregistry.h"
#include "havok/source/common/base/reflection/registry/hktypeinforegistry.h"
#include "havok/source/common/base/reflection/registry/hkvtableclassregistry.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template hkRefPtr<hkClassNameRegistry const>::hkRefPtr();
template hkRefPtr<hkTypeInfoRegistry const>::hkRefPtr();
template hkRefPtr<hkVtableClassRegistry const>::hkRefPtr();
template hkStringMap<hkDataClassNative *, hkContainerHeapAllocator>::hkStringMap();
template hkRefPtr<hkTypeInfoRegistry const>::~hkRefPtr();
template hkRefPtr<hkVtableClassRegistry const>::~hkRefPtr();
template void hkRefPtr<hkClassNameRegistry const>::operator=(hkClassNameRegistry const *);
template void hkRefPtr<hkTypeInfoRegistry const>::operator=(hkTypeInfoRegistry const *);
template void hkRefPtr<hkVtableClassRegistry const>::operator=(hkVtableClassRegistry const *);
template struct EmitConversion<hkRefPtr<hkClassNameRegistry const>, hkClassNameRegistry const *>;
template struct EmitConversion<hkRefPtr<hkTypeInfoRegistry const>, hkTypeInfoRegistry const *>;
template struct EmitConversion<hkRefPtr<hkVtableClassRegistry const>, hkVtableClassRegistry const *>;
template hkClassNameRegistry const * hkRefPtr<hkClassNameRegistry const>::operator->() const;
template hkVtableClassRegistry const * hkRefPtr<hkVtableClassRegistry const>::operator->() const;
template void hkArrayBase<hkDataClassImpl *>::_pushBack(hkMemoryAllocator &, hkDataClassImpl *const &);
template bool hkFlags<hkClass::FlagValues, unsigned int>::allAreSet(unsigned int) const;
template char * hkRelArray<char>::begin();
template Dummy * hkStringMap<hkDataClassNative *, hkContainerHeapAllocator>::getIterator() const;
template Dummy * hkStringMap<hkDataClassNative *, hkContainerHeapAllocator>::getNext(Dummy *) const;
template unsigned short hkRelArray<char>::getSize() const;
template hkDataClassNative * hkStringMap<hkDataClassNative *, hkContainerHeapAllocator>::getValue(Dummy *) const;
template hkDataClassNative * hkStringMap<hkDataClassNative *, hkContainerHeapAllocator>::getWithDefault(char const *, hkDataClassNative *) const;
template void hkStringMap<hkDataClassNative *, hkContainerHeapAllocator>::insert(char const *, hkDataClassNative *);
template hkBool hkStringMap<hkDataClassNative *, hkContainerHeapAllocator>::isValid(Dummy *) const;
template void hkArray<hkDataClassImpl *, hkContainerTempAllocator>::pushBack(hkDataClassImpl *const &);
template hkClassNameRegistry const * hkRefPtr<hkClassNameRegistry const>::val() const;
template hkTypeInfoRegistry const * hkRefPtr<hkTypeInfoRegistry const>::val() const;
template hkVtableClassRegistry const * hkRefPtr<hkVtableClassRegistry const>::val() const;

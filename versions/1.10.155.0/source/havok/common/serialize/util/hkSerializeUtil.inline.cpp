// The inline functions and templates of headers that the original's compiler wrote out for hkSerializeUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkDataClass;
class __declspec(dllexport) hkDataObject;
class __declspec(dllexport) hkPackfileHeader;
class __declspec(dllexport) hkTypeInfoRegistry;
class __declspec(dllexport) hkBinaryTagfileWriter;
class __declspec(dllexport) hkTagfileReader;
class __declspec(dllexport) hkTagfileWriter;
class __declspec(dllexport) hkXmlTagfileReader;
class __declspec(dllexport) hkXmlTagfileWriter;
class __declspec(dllexport) hkDataRefCounted;
class __declspec(dllexport) hkPackfileSectionHeader;
class __declspec(dllexport) hkContentPredicate;
class __declspec(dllexport) hkVersionPatchManager;
class __declspec(dllexport) hkIstream;
class __declspec(dllexport) hkTypeInfo;
namespace hkSerializeUtil { struct __declspec(dllexport) ErrorDetails; }
namespace hkSerializeUtil { struct __declspec(dllexport) FormatDetails; }
namespace hkBinaryTagfile { struct __declspec(dllexport) Header; }
namespace hkXmlTagfile { struct __declspec(dllexport) Header; }

#include <new>
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hksingleton.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/base/reflection/registry/hktypeinforegistry.h"
#include "havok/common/base/system/io/istream/hkistream.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/serialize/data/hkdataobject.h"
#include "havok/common/serialize/data/hkdataobjectimpl.h"
#include "havok/common/serialize/packfile/binary/hkpackfileheader.h"
#include "havok/common/serialize/packfile/binary/hkpackfilesectionheader.h"
#include "havok/common/serialize/packfile/hkpackfilewriter.h"
#include "havok/common/serialize/serialize/hkcontentpredicate.h"
#include "havok/common/serialize/tagfile/binary/hkbinarytagfilecommon.h"
#include "havok/common/serialize/tagfile/binary/hkbinarytagfilewriter.h"
#include "havok/common/serialize/tagfile/hktagfilereader.h"
#include "havok/common/serialize/tagfile/hktagfilewriter.h"
#include "havok/common/serialize/tagfile/xml/hkxmltagfilecommon.h"
#include "havok/common/serialize/tagfile/xml/hkxmltagfilereader.h"
#include "havok/common/serialize/tagfile/xml/hkxmltagfilewriter.h"
#include "havok/common/serialize/util/hkserializedeprecated.h"
#include "havok/common/serialize/util/hkserializeutil.h"
#include "havok/common/serialize/util/hkstructurelayout.h"
#include "havok/common/serialize/version/hkversionpatchmanager.h"
#include "havok/havokenums.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/object/hksingleton.h"
#include "havok/source/common/base/reflection/registry/hkclassnameregistry.h"
#include "havok/source/common/base/reflection/registry/hktypeinforegistry.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/serialize/packfile/binary/hkpackfileheader.h"
#include "havok/source/common/serialize/resource/hkresource.h"
#include "havok/source/common/serialize/serialize/hkcontentpredicate.h"
#include "havok/source/common/serialize/tagfile/hktagfilewriter.h"
#include "havok/source/common/serialize/util/hkserializeutil.h"
#include "havok/source/common/serialize/util/hkstructurelayout.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
int (*phkMath_max2_int_double)(int, double) = &hkMath::max2<int, double>;
template int hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>::LoadCast<int>(unsigned __int64);
template unsigned __int64 hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>::StoreCast<int>(int);
template unsigned __int64 hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>::StoreCast<unsigned __int64>(unsigned __int64);
template void hkArray<unsigned short, hkContainerHeapAllocator>::append<unsigned short>(hkArrayBase<unsigned short> const &);
template void hkArrayUtil::constructWithArray<unsigned short>(unsigned short *, int, unsigned short const *, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkDataClassImpl *>(hkDataClassImpl **, int, hkTrait::TraitBool<1>);
template void const * hkAddByteOffsetConst<void>(void const *, __int64);
template char * hkAllocateStack<char>(int, char const *);
template void hkDeallocateStack<char>(char *, int);
template void hkAlgorithm::swap<unsigned char>(unsigned char &, unsigned char &);
template hkArray<char, hkContainerTempAllocator>::hkArray();
template hkArray<hkDataClassImpl *, hkContainerTempAllocator>::hkArray();
template hkArrayBase<char>::hkArrayBase();
template hkArrayBase<hkDataClassImpl *>::hkArrayBase();
template hkEnum<hkSerializeUtil::FormatType, int>::hkEnum();
template hkEnum<hkContentPredicate::PredicateIdEnum, unsigned short>::hkEnum();
template hkFixedArray<char>::hkFixedArray();
template hkHandle<int, -1, hkSerializeUtil::FormatDetails>::hkHandle(int);
template hkLocalBuffer<char>::hkLocalBuffer(int, char const *);
template hkPadSpu<int>::hkPadSpu();
template hkPadSpu<char *>::hkPadSpu();
template hkRefPtr<hkResource>::hkRefPtr();
template hkSingleton<hkTypeInfoRegistry>::hkSingleton();
template hkStringMap<hkTypeInfo const *, hkContainerHeapAllocator>::hkStringMap();
template hkArray<hkDataClassImpl *, hkContainerTempAllocator>::~hkArray();
template hkArrayBase<hkDataClassImpl *>::~hkArrayBase();
template hkLocalBuffer<char>::~hkLocalBuffer();
template hkRefPtr<hkClassNameRegistry const>::~hkRefPtr();
template hkRefPtr<hkResource>::~hkRefPtr();
template hkStringMap<hkTypeInfo const *, hkContainerHeapAllocator>::~hkStringMap();
template void hkEnum<hkSerializeUtil::ErrorDetails::ErrorID, int>::operator=(hkSerializeUtil::ErrorDetails::ErrorID);
template void hkEnum<hkSerializeUtil::FormatType, int>::operator=(hkSerializeUtil::FormatType);
template void hkEnum<hkContentPredicate::PredicateIdEnum, unsigned short>::operator=(hkContentPredicate::PredicateIdEnum);
template void hkPadSpu<int>::operator=(int);
template hkBool hkEnum<hkSerializeUtil::ErrorDetails::ErrorID, int>::operator==(hkSerializeUtil::ErrorDetails::ErrorID) const;
template hkBool hkEnum<hkSerializeUtil::FormatType, int>::operator==(hkSerializeUtil::FormatType) const;
template struct Emit<hkBool (hkStructureLayout::LayoutRules::*)(const hkStructureLayout::LayoutRules &) const, &hkStructureLayout::LayoutRules::operator==>;
template hkDataClassImpl *& hkArrayBase<hkDataClassImpl *>::operator[](int);
template struct EmitConversion<hkEnum<hkSerializeUtil::FormatType, int>, hkSerializeUtil::FormatType>;
template struct EmitConversion<hkEnum<hkTagfileReader::FormatType, int>, hkTagfileReader::FormatType>;
template struct EmitConversion<hkEnum<hkContentPredicate::PredicateIdEnum, unsigned short>, hkContentPredicate::PredicateIdEnum>;
template struct EmitConversion<hkRefPtr<hkResource>, hkResource *>;
template struct EmitConversion<hkRefPtr<hkStreamReader>, hkStreamReader *>;
template hkResource * hkRefPtr<hkResource>::operator->() const;
template unsigned __int64 hkPointerMapCast<unsigned __int64, unsigned __int64>::StoreCast(unsigned __int64);
template void hkArrayBase<unsigned short>::_append(hkMemoryAllocator &, unsigned short const *, int);
template void hkArrayBase<hkDataClassImpl *>::_clearAndDeallocate(hkMemoryAllocator &);
template char * hkArrayBase<char>::_expandBy(hkMemoryAllocator &, int);
template void hkArrayBase<unsigned short>::_pushBack(hkMemoryAllocator &, unsigned short const &);
template hkResult hkArrayBase<char>::_reserveExactly(hkMemoryAllocator &, int);
template bool hkFlags<hkSerializeUtil::LoadOptionBits, int>::allAreSet(int) const;
template unsigned int hkFlags<hkSerializeUtil::LoadOptionBits, int>::anyIsSet(int) const;
template unsigned int hkFlags<hkSerializeUtil::SaveOptionBits, int>::anyIsSet(int) const;
template void hkArray<unsigned short, hkContainerHeapAllocator>::append(unsigned short const *, int);
template unsigned short const * hkArrayBase<unsigned short>::begin() const;
template void hkArrayBase<hkDataClassImpl *>::clear();
template void hkArray<hkDataClassImpl *, hkContainerTempAllocator>::clearAndDeallocate();
template char * hkArray<char, hkContainerTempAllocator>::expandBy(int);
template int hkFlags<hkSerializeUtil::SaveOptionBits, int>::get(int) const;
template int hkArrayBase<hkDataClassImpl *>::getCapacity() const;
template struct Emit<hkEnum<hkContentPredicate::PredicateIdEnum, unsigned short> (hkContentPredicate::*)() const, &hkContentPredicate::getId>;
template hkSerializeDeprecated & hkSingleton<hkSerializeDeprecated>::getInstance();
template hkVersionPatchManager & hkSingleton<hkVersionPatchManager>::getInstance();
template Dummy * hkStringMap<hkTypeInfo const *, hkContainerHeapAllocator>::getIterator() const;
template char const * hkStringMap<hkTypeInfo const *, hkContainerHeapAllocator>::getKey(Dummy *) const;
template Dummy * hkStringMap<hkTypeInfo const *, hkContainerHeapAllocator>::getNext(Dummy *) const;
template int hkArrayBase<char>::getSize() const;
template int hkArrayBase<hkDataClassImpl *>::getSize() const;
template hkTypeInfo const * hkStringMap<hkTypeInfo const *, hkContainerHeapAllocator>::getValue(Dummy *) const;
template int hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>::getWithDefault(unsigned __int64, int) const;
template hkTypeInfo const * hkStringMap<hkTypeInfo const *, hkContainerHeapAllocator>::getWithDefault(char const *, hkTypeInfo const *) const;
template int hkArrayBase<unsigned short>::indexOf(unsigned short const &, int, int) const;
template void hkStringMap<hkTypeInfo const *, hkContainerHeapAllocator>::insert(char const *, hkTypeInfo const *);
template hkBool hkStringMap<hkTypeInfo const *, hkContainerHeapAllocator>::isValid(Dummy *) const;
template void hkArray<unsigned short, hkContainerHeapAllocator>::pushBack(unsigned short const &);
template hkResult hkArray<char, hkContainerTempAllocator>::reserveExactly(int);
template void hkRefPtr<hkResource>::setAndDontIncrementRefCount(hkResource *);
template struct Emit<bool (hkSerializeDeprecated::XmlPackfileHeader::*)() const, &hkSerializeDeprecated::XmlPackfileHeader::supportsPredicates>;
template struct Emit<hkTagfileWriter::Options & (hkTagfileWriter::Options::*)(hkBool), &hkTagfileWriter::Options::useExact>;
template struct Emit<hkTagfileWriter::Options & (hkTagfileWriter::Options::*)(hkBool), &hkTagfileWriter::Options::useVerbose>;
template hkResource * hkRefPtr<hkResource>::val() const;
template hkStreamReader * hkRefPtr<hkStreamReader>::val() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) hkTagfileWriter::Options(); }
#pragma inline_depth()

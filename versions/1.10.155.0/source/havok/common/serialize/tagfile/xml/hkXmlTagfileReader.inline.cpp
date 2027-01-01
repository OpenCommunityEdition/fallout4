// The inline functions and templates of headers that the original's compiler wrote out for hkXmlTagfileReader.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkDataObject;
struct __declspec(dllexport) hkSubString;
class __declspec(dllexport) hkDataArray_Value;
class __declspec(dllexport) hkXmlStreamParser;
class __declspec(dllexport) hkDataObject_Value;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/stringmap/hkstoragestringmap.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/container/substring/hksubstring.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/serialize/data/hkdataobject.h"
#include "havok/common/serialize/tagfile/xml/hkxmltagfilereader.h"
#include "havok/common/serialize/tagfile/xml/hkxmltagfilereader.local.h"
#include "havok/common/serialize/util/xml/hkxmlstreamparser.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::constructWithCopy<hkDataObject>(hkDataObject *, int, hkDataObject const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkXmlStreamParser::SubString>(hkXmlStreamParser::SubString *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkDataObject>(hkDataObject *, int, hkTrait::TraitBool<0>);
template hkDataObject const * hkAddByteOffsetConst<hkDataObject>(hkDataObject const *, __int64);
template hkArray<char const *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkDataObject, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkDataObject>::hkArrayBase();
template hkInplaceArray<char, 128, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkInplaceArray<float, 16, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkStringMap<ReferenceInfo *, hkContainerHeapAllocator>::hkStringMap();
template hkArray<char const *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkXmlStreamParser::SubString, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkDataObject, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkXmlStreamParser::SubString>::~hkArrayBase();
template hkArrayBase<hkDataObject>::~hkArrayBase();
template hkInplaceArray<char, 128, hkContainerHeapAllocator>::~hkInplaceArray();
template hkInplaceArray<float, 16, hkContainerHeapAllocator>::~hkInplaceArray();
template hkStorageStringMap<int, hkContainerHeapAllocator>::~hkStorageStringMap();
template void hkArrayBase<hkXmlStreamParser::SubString>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkDataObject>::_clearAndDeallocate(hkMemoryAllocator &);
template hkDataClass::Cinfo::Member & hkArrayBase<hkDataClass::Cinfo::Member>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hkDataObject>::_pushBack(hkMemoryAllocator &, hkDataObject const &);
template char const *& hkArrayBase<char const *>::back();
template void hkArrayBase<hkXmlStreamParser::SubString>::clear();
template void hkArrayBase<hkDataObject>::clear();
template void hkStorageStringMap<int, hkContainerHeapAllocator>::clear();
template void hkStringMap<int, hkContainerHeapAllocator>::clear();
template void hkArray<char const *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkXmlStreamParser::SubString, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkDataObject, hkContainerHeapAllocator>::clearAndDeallocate();
template hkDataClass::Cinfo::Member & hkArray<hkDataClass::Cinfo::Member, hkContainerHeapAllocator>::expandOne();
template Dummy * hkStringMap<int, hkContainerHeapAllocator>::findKey(char const *) const;
template int hkArrayBase<hkXmlStreamParser::SubString>::getCapacity() const;
template int hkArrayBase<hkDataObject>::getCapacity() const;
template Dummy * hkStringMap<ReferenceInfo *, hkContainerHeapAllocator>::getIterator() const;
template Dummy * hkStringMap<ReferenceInfo *, hkContainerHeapAllocator>::getNext(Dummy *) const;
template ReferenceInfo * hkStringMap<ReferenceInfo *, hkContainerHeapAllocator>::getValue(Dummy *) const;
template char const * hkStorageStringMap<int, hkContainerHeapAllocator>::insert(char const *, int);
template void hkStringMap<ReferenceInfo *, hkContainerHeapAllocator>::insert(char const *, ReferenceInfo *);
template hkBool hkStringMap<ReferenceInfo *, hkContainerHeapAllocator>::isValid(Dummy *) const;
template void hkArray<hkDataObject, hkContainerHeapAllocator>::pushBack(hkDataObject const &);
template void hkArray<float, hkContainerHeapAllocator>::setSize(int);
template void hkStringMap<int, hkContainerHeapAllocator>::setValue(Dummy *, int);

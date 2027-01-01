// The inline functions and templates of headers that the original's compiler wrote out for hkXmlParser.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkXmlParser;

#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/tree/hktree.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/serialize/util/xml/hkxmlparser.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

template void hkArrayUtil::constructWithCopy<hkXmlParser::Node *>(hkXmlParser::Node **, int, hkXmlParser::Node *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkXmlParser::Attribute>(hkXmlParser::Attribute *, int, hkXmlParser::Attribute const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkXmlParser::Node *>(hkXmlParser::Node **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkXmlParser::Attribute>(hkXmlParser::Attribute *, int, hkTrait::TraitBool<0>);
template hkXmlParser::Attribute const * hkAddByteOffsetConst<hkXmlParser::Attribute>(hkXmlParser::Attribute const *, __int64);
template hkArray<hkXmlParser::Node *, hkContainerHeapAllocator>::hkArray<hkXmlParser::Node *, hkContainerHeapAllocator>();
template hkArray<hkXmlParser::Attribute, hkContainerHeapAllocator>::hkArray<hkXmlParser::Attribute, hkContainerHeapAllocator>();
template hkArrayBase<hkXmlParser::Node *>::hkArrayBase<hkXmlParser::Node *>();
template hkArrayBase<hkXmlParser::Attribute>::hkArrayBase<hkXmlParser::Attribute>();
template hkRefPtr<hkXmlParser::Node>::hkRefPtr(hkRefPtr<hkXmlParser::Node> const &);
template hkRefPtr<hkXmlParser::Node>::hkRefPtr(hkXmlParser::Node *);
template hkArray<hkXmlParser::Node *, hkContainerHeapAllocator>::~hkArray<hkXmlParser::Node *, hkContainerHeapAllocator>();
template hkArray<hkXmlParser::Attribute, hkContainerHeapAllocator>::~hkArray<hkXmlParser::Attribute, hkContainerHeapAllocator>();
template hkArrayBase<hkXmlParser::Node *>::~hkArrayBase<hkXmlParser::Node *>();
template hkArrayBase<hkXmlParser::Attribute>::~hkArrayBase<hkXmlParser::Attribute>();
template hkRefPtr<hkXmlParser::Node>::~hkRefPtr<hkXmlParser::Node>();
template void * hkTree<hkRefPtr<hkXmlParser::Node>>::Node::operator new(unsigned __int64);
template void hkTree<hkRefPtr<hkXmlParser::Node>>::Node::operator delete(void *, unsigned __int64);
template hkXmlParser::Node *& hkArrayBase<hkXmlParser::Node *>::operator[](int);
template hkXmlParser::Attribute const & hkArrayBase<hkXmlParser::Attribute>::operator[](int) const;
template hkXmlParser::Node * hkRefPtr<hkXmlParser::Node>::operator->() const;
template void hkArrayBase<hkXmlParser::Node *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkXmlParser::Attribute>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkXmlParser::Node *>::_pushBack(hkMemoryAllocator &, hkXmlParser::Node *const &);
template void hkArrayBase<hkXmlParser::Attribute>::_pushBack(hkMemoryAllocator &, hkXmlParser::Attribute const &);
template hkXmlParser::Node *& hkArrayBase<hkXmlParser::Node *>::back();
template void hkArrayBase<hkXmlParser::Node *>::clear();
template void hkArrayBase<hkXmlParser::Attribute>::clear();
template void hkArray<hkXmlParser::Node *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkXmlParser::Attribute, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkXmlParser::Node *>::getCapacity() const;
template int hkArrayBase<hkXmlParser::Attribute>::getCapacity() const;
template int hkArrayBase<hkXmlParser::Node *>::getSize() const;
template int hkArrayBase<hkXmlParser::Attribute>::getSize() const;
template void hkArray<char, hkContainerHeapAllocator>::insertAt(int, char const *, int);
template void hkArrayBase<hkXmlParser::Node *>::popBack(int);
template void hkArray<hkXmlParser::Node *, hkContainerHeapAllocator>::pushBack(hkXmlParser::Node *const &);
template void hkArray<hkXmlParser::Attribute, hkContainerHeapAllocator>::pushBack(hkXmlParser::Attribute const &);
template void hkArray<hkXmlParser::Attribute, hkContainerHeapAllocator>::swap(hkArray<hkXmlParser::Attribute, hkContainerHeapAllocator> &);
template hkXmlParser::Node * hkRefPtr<hkXmlParser::Node>::val() const;

// The inline functions and templates of headers that the original's compiler wrote out for hkXmlParser.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkXmlParser;

#include <new>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/tree/hktree.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/serialize/util/xml/hkxmlparser.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template void hkArrayUtil::constructWithCopy<hkXmlParser::Node *>(hkXmlParser::Node **, int, hkXmlParser::Node *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkXmlParser::Attribute>(hkXmlParser::Attribute *, int, hkXmlParser::Attribute const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkXmlParser::Node *>(hkXmlParser::Node **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkXmlParser::Attribute>(hkXmlParser::Attribute *, int, hkTrait::TraitBool<0>);
template hkXmlParser::Attribute const * hkAddByteOffsetConst<hkXmlParser::Attribute>(hkXmlParser::Attribute const *, __int64);
template hkArray<hkXmlParser::Node *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkXmlParser::Attribute, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkXmlParser::Node *>::hkArrayBase();
template hkArrayBase<hkXmlParser::Attribute>::hkArrayBase();
template hkRefPtr<hkXmlParser::Node>::hkRefPtr(hkRefPtr<hkXmlParser::Node> const &);
template hkRefPtr<hkXmlParser::Node>::hkRefPtr(hkXmlParser::Node *);
template hkTree<hkRefPtr<hkXmlParser::Node>>::Node::Node(hkRefPtr<hkXmlParser::Node> const &);
template hkArray<hkXmlParser::Node *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkXmlParser::Attribute, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkXmlParser::Node *>::~hkArrayBase();
template hkArrayBase<hkXmlParser::Attribute>::~hkArrayBase();
template hkRefPtr<hkXmlParser::Node>::~hkRefPtr();
template hkTree<hkRefPtr<hkXmlParser::Node>>::Node::~Node();
template void * hkTree<hkRefPtr<hkXmlParser::Node>>::Node::operator new(unsigned __int64);
template void hkTree<hkRefPtr<hkXmlParser::Node>>::Node::operator delete(void *, unsigned __int64);
template hkXmlParser::Node *& hkArrayBase<hkXmlParser::Node *>::operator[](int);
template hkXmlParser::Attribute const & hkArrayBase<hkXmlParser::Attribute>::operator[](int) const;
template struct EmitConversion<hkRefPtr<hkXmlParser::Node>, hkXmlParser::Node *>;
template hkXmlParser::Node * hkRefPtr<hkXmlParser::Node>::operator->() const;
template void hkArrayBase<hkXmlParser::Node *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkXmlParser::Attribute>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkXmlParser::Node *>::_pushBack(hkMemoryAllocator &, hkXmlParser::Node *const &);
template void hkArrayBase<hkXmlParser::Attribute>::_pushBack(hkMemoryAllocator &, hkXmlParser::Attribute const &);
template hkXmlParser::Node *& hkArrayBase<hkXmlParser::Node *>::back();
template void hkArrayBase<hkXmlParser::Node *>::clear();
template void hkArrayBase<hkXmlParser::Attribute>::clear();
template void hkTree<hkRefPtr<hkXmlParser::Node>>::clear();
template void hkArray<hkXmlParser::Node *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkXmlParser::Attribute, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkXmlParser::Node *>::getCapacity() const;
template int hkArrayBase<hkXmlParser::Attribute>::getCapacity() const;
template int hkArrayBase<hkXmlParser::Node *>::getSize() const;
template int hkArrayBase<hkXmlParser::Attribute>::getSize() const;
template hkRefPtr<hkXmlParser::Node> & hkTree<hkRefPtr<hkXmlParser::Node>>::getValue(hkTree<hkRefPtr<hkXmlParser::Node>>::Node *) const;
template void hkArray<char, hkContainerHeapAllocator>::insertAt(int, char const *, int);
template hkTree<hkRefPtr<hkXmlParser::Node>>::Node * hkTree<hkRefPtr<hkXmlParser::Node>>::iterParent(hkTree<hkRefPtr<hkXmlParser::Node>>::Node *) const;
template void hkArrayBase<hkXmlParser::Node *>::popBack(int);
template void hkArray<hkXmlParser::Node *, hkContainerHeapAllocator>::pushBack(hkXmlParser::Node *const &);
template void hkArray<hkXmlParser::Attribute, hkContainerHeapAllocator>::pushBack(hkXmlParser::Attribute const &);
template void hkTree<hkRefPtr<hkXmlParser::Node>>::remove(hkTree<hkRefPtr<hkXmlParser::Node>>::Node *);
template void hkArray<hkXmlParser::Attribute, hkContainerHeapAllocator>::swap(hkArray<hkXmlParser::Attribute, hkContainerHeapAllocator> &);
template hkXmlParser::Node * hkRefPtr<hkXmlParser::Node>::val() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, const char * a0, int a1) { ::new (p) hkXmlParser::Characters(a0, a1); }
void EmitCall2(void *p, const char * a0) { ::new (p) hkXmlParser::EndElement(a0); }
void EmitCall3(void *p, hkXmlParser::NodeType a0) { ::new (p) hkXmlParser::Node(a0); }
void EmitCall4(void *p, const char * a0) { ::new (p) hkXmlParser::StartElement(a0); }
#pragma inline_depth()

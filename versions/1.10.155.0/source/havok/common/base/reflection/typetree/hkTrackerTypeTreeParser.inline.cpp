// The inline functions and templates of headers that the original's compiler wrote out for hkTrackerTypeTreeParser.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkTrackerTypeTreeParser;
class __declspec(dllexport) hkTrackerTypeTreeCache;

#include <new>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/substring/hksubstring.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/reflection/typetree/hktrackertypetreecache.h"
#include "havok/common/base/reflection/typetree/hktrackertypetreenode.h"
#include "havok/common/base/reflection/typetree/hktrackertypetreeparser.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void hkArrayUtil::constructWithCopy<hkTrackerTypeTreeNode const **>(hkTrackerTypeTreeNode const ***, int, hkTrackerTypeTreeNode const **const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkTrackerTypeTreeNode const **>(hkTrackerTypeTreeNode const ***, int, hkTrait::TraitBool<1>);
template hkArray<hkTrackerTypeTreeNode const **, hkContainerTempAllocator>::hkArray();
template hkArrayBase<hkTrackerTypeTreeNode const **>::hkArrayBase();
template hkArray<hkTrackerTypeTreeNode const **, hkContainerTempAllocator>::~hkArray();
template hkArrayBase<hkTrackerTypeTreeNode const **>::~hkArrayBase();
template hkTrackerTypeTreeNode const **& hkArrayBase<hkTrackerTypeTreeNode const **>::operator[](int);
template void hkArrayBase<hkTrackerTypeTreeNode const **>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkTrackerTypeTreeNode const **>::_pushBack(hkMemoryAllocator &, hkTrackerTypeTreeNode const **const &);
template struct Emit<void (hkTrackerTypeTreeParser::TokenContainer::*)(hkTrackerTypeTreeParser::TokenType, const hkSubString &, hkTrackerTypeTreeNode::Type), &hkTrackerTypeTreeParser::TokenContainer::addToken>;
template void hkArrayBase<hkTrackerTypeTreeNode const **>::clear();
template void hkArray<hkTrackerTypeTreeNode const **, hkContainerTempAllocator>::clearAndDeallocate();
template int hkArrayBase<hkTrackerTypeTreeNode const **>::getCapacity() const;
template int hkArrayBase<hkTrackerTypeTreeNode const **>::getSize() const;
template void hkArray<hkTrackerTypeTreeNode const **, hkContainerTempAllocator>::pushBack(hkTrackerTypeTreeNode const **const &);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) hkTrackerTypeTreeParser::TokenContainer(); }
#pragma inline_depth()

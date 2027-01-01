// The inline functions and templates of headers that the original's compiler wrote out for hkMonitorStreamAnalyzer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkMonitorStreamFrameInfo;
class __declspec(dllexport) hkColor;

#include <new>
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h"
#include "havok/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.local.h"
#include "havok/common/base/types/color/hkcolor.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/monitor/hkmonitorstream.h"
#include "havok/source/common/base/types/hkbasetypes.h"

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

template unsigned int hkPointerMap<char const *, unsigned int, hkContainerHeapAllocator>::LoadCast<unsigned int>(unsigned __int64);
template unsigned __int64 hkPointerMap<char const *, unsigned int, hkContainerHeapAllocator>::StoreCast<unsigned int>(unsigned int);
template unsigned __int64 hkPointerMap<char const *, unsigned int, hkContainerHeapAllocator>::StoreCast<char const *>(char const *);
template double * hkMemoryAllocator::_bufAlloc<double>(int &);
template hkMonitorStreamAnalyzer::Node ** hkMemoryAllocator::_bufAlloc<hkMonitorStreamAnalyzer::Node *>(int &);
template hkMonitorStreamAnalyzer_TimerCollector * hkMemoryAllocator::_bufAlloc<hkMonitorStreamAnalyzer_TimerCollector>(int &);
template void hkMemoryAllocator::_bufFree<hkMonitorStreamAnalyzer::Node *>(void *, int);
template void hkArrayUtil::construct<hkMonitorStreamAnalyzer::Node *>(hkMonitorStreamAnalyzer::Node **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkMonitorStreamAnalyzer::Node>(hkMonitorStreamAnalyzer::Node *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkMonitorStream::TimerCommand>(hkMonitorStream::TimerCommand *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkMonitorStreamAnalyzer_TimerCollector>(hkMonitorStreamAnalyzer_TimerCollector *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkMonitorStreamFrameInfo>(hkMonitorStreamFrameInfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>>(hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hkMonitorStreamAnalyzer::Node *>(hkMonitorStreamAnalyzer::Node **, int, hkMonitorStreamAnalyzer::Node *const *, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<double>(double *, int, double const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkMonitorStreamAnalyzer::Node *>(hkMonitorStreamAnalyzer::Node **, int, hkMonitorStreamAnalyzer::Node *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkMonitorStreamAnalyzerPrintByTypeInfo *>(hkMonitorStreamAnalyzerPrintByTypeInfo **, int, hkMonitorStreamAnalyzerPrintByTypeInfo *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkMonitorStreamColorTable::ColorPair>(hkMonitorStreamColorTable::ColorPair *, int, hkMonitorStreamColorTable::ColorPair const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkMonitorStream::TimerCommand>(hkMonitorStream::TimerCommand *, int, hkMonitorStream::TimerCommand const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<double>(double *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkMonitorStreamAnalyzer::Node *>(hkMonitorStreamAnalyzer::Node **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkMonitorStreamAnalyzerPrintByTypeInfo *>(hkMonitorStreamAnalyzerPrintByTypeInfo **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkMonitorStreamAnalyzer::Node>(hkMonitorStreamAnalyzer::Node *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkMonitorStream::TimerCommand>(hkMonitorStream::TimerCommand *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkMonitorStreamAnalyzer_TimerCollector>(hkMonitorStreamAnalyzer_TimerCollector *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkMonitorStreamFrameInfo>(hkMonitorStreamFrameInfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>>(hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template hkMonitorStreamColorTable::ColorPair const * hkAddByteOffsetConst<hkMonitorStreamColorTable::ColorPair>(hkMonitorStreamColorTable::ColorPair const *, __int64);
template hkMonitorStream::TimerCommand const * hkAddByteOffsetConst<hkMonitorStream::TimerCommand>(hkMonitorStream::TimerCommand const *, __int64);
template int * hkAllocate<int>(int, int);
template hkMonitorStreamAnalyzer::Node ** hkAllocateStack<hkMonitorStreamAnalyzer::Node *>(int, char const *);
template void hkDeallocate<int>(int *);
template void hkDeallocateStack<hkMonitorStreamAnalyzer::Node *>(hkMonitorStreamAnalyzer::Node **, int);
template void hkAlgorithm::quickSort<hkMonitorStreamAnalyzerPrintByTypeInfo *, bool (*)(hkMonitorStreamAnalyzerPrintByTypeInfo const *, hkMonitorStreamAnalyzerPrintByTypeInfo const *)>(hkMonitorStreamAnalyzerPrintByTypeInfo **, int, bool (*)(hkMonitorStreamAnalyzerPrintByTypeInfo const *, hkMonitorStreamAnalyzerPrintByTypeInfo const *));
template void hkAlgorithm::quickSortRecursive<hkMonitorStreamAnalyzerPrintByTypeInfo *, bool (*)(hkMonitorStreamAnalyzerPrintByTypeInfo const *, hkMonitorStreamAnalyzerPrintByTypeInfo const *)>(hkMonitorStreamAnalyzerPrintByTypeInfo **, int, int, bool (*)(hkMonitorStreamAnalyzerPrintByTypeInfo const *, hkMonitorStreamAnalyzerPrintByTypeInfo const *));
template hkArray<char, hkContainerDebugAllocator>::hkArray();
template hkArray<double, hkContainerHeapAllocator>::hkArray(int, double const &);
template hkArray<hkMonitorStreamAnalyzer::Node *, hkContainerHeapAllocator>::hkArray(hkMonitorStreamAnalyzer::Node **, int, int);
template hkArray<hkMonitorStreamAnalyzer::Node *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkMonitorStreamAnalyzerPrintByTypeInfo *, hkContainerTempAllocator>::hkArray();
template hkArray<hkMonitorStreamAnalyzer::Node, hkContainerDebugAllocator>::hkArray();
template hkArray<hkMonitorStreamStringMap::StringMap, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkMonitorStreamStringMap::StringMap, hkContainerHeapAllocator>::hkArray();
template hkArray<hkMonitorStream::TimerCommand, hkContainerHeapAllocator>::hkArray(hkMonitorStream::TimerCommand *, int, int);
template hkArray<hkMonitorStreamAnalyzer_TimerCollector, hkContainerTempAllocator>::hkArray(int);
template hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>::hkArray();
template hkArray<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<double>::hkArrayBase();
template hkArrayBase<hkMonitorStreamAnalyzer::Node *>::hkArrayBase(hkMonitorStreamAnalyzer::Node **, int, int);
template hkArrayBase<hkMonitorStreamAnalyzer::Node *>::hkArrayBase();
template hkArrayBase<hkMonitorStreamAnalyzerPrintByTypeInfo *>::hkArrayBase();
template hkArrayBase<hkMonitorStreamAnalyzer::Node>::hkArrayBase();
template hkArrayBase<hkMonitorStreamStringMap::StringMap>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkMonitorStreamStringMap::StringMap>::hkArrayBase();
template hkArrayBase<hkMonitorStream::TimerCommand>::hkArrayBase(hkMonitorStream::TimerCommand *, int, int);
template hkArrayBase<hkMonitorStreamAnalyzer_TimerCollector>::hkArrayBase();
template hkArrayBase<hkMonitorStreamFrameInfo>::hkArrayBase();
template hkArrayBase<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>>::hkArrayBase();
template hkEnum<hkMonitorStreamFrameInfo::AbsoluteTimeCounter, unsigned int>::hkEnum(hkMonitorStreamFrameInfo::AbsoluteTimeCounter);
template hkEnum<hkMonitorStreamAnalyzer::Node::NodeType, unsigned short>::hkEnum(hkMonitorStreamAnalyzer::Node::NodeType);
template hkEnum<hkMonitorStreamAnalyzer::Node::NodeType, unsigned short>::hkEnum();
template hkFlags<hkMonitorStreamAnalyzer::Node::NodeFlags, unsigned short>::hkFlags();
template hkInplaceArray<hkMonitorStreamAnalyzer::Node *, 6, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkInplaceArray<hkMonitorStreamAnalyzer::Node *, 16, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkInplaceArray<hkMonitorStream::TimerCommand, 16, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkLocalArray<hkMonitorStreamAnalyzer::Node *>::hkLocalArray(int);
template hkPointerMap<char const *, unsigned int, hkContainerHeapAllocator>::hkPointerMap();
template hkStringMap<hkMonitorStreamAnalyzerPrintByTypeInfo *, hkContainerHeapAllocator>::hkStringMap();
template hkArray<double, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkMonitorStreamAnalyzer::Node *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkMonitorStreamAnalyzerPrintByTypeInfo *, hkContainerTempAllocator>::~hkArray();
template hkArray<hkMonitorStreamAnalyzer::Node, hkContainerDebugAllocator>::~hkArray();
template hkArray<hkMonitorStream::TimerCommand, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkMonitorStreamAnalyzer_TimerCollector, hkContainerTempAllocator>::~hkArray();
template hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<double>::~hkArrayBase();
template hkArrayBase<hkMonitorStreamAnalyzer::Node *>::~hkArrayBase();
template hkArrayBase<hkMonitorStreamAnalyzerPrintByTypeInfo *>::~hkArrayBase();
template hkArrayBase<hkMonitorStreamAnalyzer::Node>::~hkArrayBase();
template hkArrayBase<hkMonitorStream::TimerCommand>::~hkArrayBase();
template hkArrayBase<hkMonitorStreamAnalyzer_TimerCollector>::~hkArrayBase();
template hkArrayBase<hkMonitorStreamFrameInfo>::~hkArrayBase();
template hkArrayBase<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>>::~hkArrayBase();
template hkInplaceArray<hkMonitorStreamAnalyzer::Node *, 6, hkContainerHeapAllocator>::~hkInplaceArray();
template hkInplaceArray<hkMonitorStreamAnalyzer::Node *, 16, hkContainerHeapAllocator>::~hkInplaceArray();
template hkInplaceArray<hkMonitorStream::TimerCommand, 16, hkContainerHeapAllocator>::~hkInplaceArray();
template hkLocalArray<hkMonitorStreamAnalyzer::Node *>::~hkLocalArray();
template hkPointerMap<char const *, unsigned int, hkContainerHeapAllocator>::~hkPointerMap();
template void hkArrayBase<hkMonitorStreamFrameInfo>::operator delete(void *, unsigned __int64);
template hkArray<hkMonitorStreamAnalyzer::Node *, hkContainerHeapAllocator> & hkArray<hkMonitorStreamAnalyzer::Node *, hkContainerHeapAllocator>::operator=(hkArray<hkMonitorStreamAnalyzer::Node *, hkContainerHeapAllocator> const &);
template void hkEnum<hkMonitorStreamAnalyzer::Node::NodeType, unsigned short>::operator=(hkMonitorStreamAnalyzer::Node::NodeType);
template hkBool hkEnum<hkMonitorStreamFrameInfo::AbsoluteTimeCounter, unsigned int>::operator==(hkMonitorStreamFrameInfo::AbsoluteTimeCounter) const;
template hkBool hkEnum<hkMonitorStreamAnalyzer::Node::NodeType, unsigned short>::operator==(hkMonitorStreamAnalyzer::Node::NodeType) const;
template hkBool hkEnum<hkMonitorStreamAnalyzer::Node::NodeType, unsigned short>::operator!=(hkMonitorStreamAnalyzer::Node::NodeType) const;
template double & hkArrayBase<double>::operator[](int);
template hkMonitorStreamAnalyzer::Node *& hkArrayBase<hkMonitorStreamAnalyzer::Node *>::operator[](int);
template hkMonitorStreamAnalyzer::Node *const & hkArrayBase<hkMonitorStreamAnalyzer::Node *>::operator[](int) const;
template hkMonitorStreamAnalyzerPrintByTypeInfo *& hkArrayBase<hkMonitorStreamAnalyzerPrintByTypeInfo *>::operator[](int);
template hkMonitorStreamColorTable::ColorPair & hkArrayBase<hkMonitorStreamColorTable::ColorPair>::operator[](int);
template hkMonitorStreamAnalyzer::Node & hkArrayBase<hkMonitorStreamAnalyzer::Node>::operator[](int);
template hkMonitorStreamAnalyzer::Node const & hkArrayBase<hkMonitorStreamAnalyzer::Node>::operator[](int) const;
template hkMonitorStream::TimerCommand & hkArrayBase<hkMonitorStream::TimerCommand>::operator[](int);
template hkMonitorStreamAnalyzer_TimerCollector & hkArrayBase<hkMonitorStreamAnalyzer_TimerCollector>::operator[](int);
template hkMonitorStreamFrameInfo & hkArrayBase<hkMonitorStreamFrameInfo>::operator[](int);
template hkMonitorStreamFrameInfo const & hkArrayBase<hkMonitorStreamFrameInfo>::operator[](int) const;
template hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator> & hkArrayBase<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>>::operator[](int);
template hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator> const & hkArrayBase<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>>::operator[](int) const;
template struct EmitConversion<hkEnum<hkMonitorStreamFrameInfo::AbsoluteTimeCounter, unsigned int>, hkMonitorStreamFrameInfo::AbsoluteTimeCounter>;
template struct EmitConversion<hkEnum<hkMonitorStreamAnalyzer::Node::NodeType, unsigned short>, hkMonitorStreamAnalyzer::Node::NodeType>;
template void hkArrayBase<double>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkMonitorStreamAnalyzer::Node *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkMonitorStreamAnalyzerPrintByTypeInfo *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkMonitorStreamAnalyzer::Node>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkMonitorStream::TimerCommand>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkMonitorStreamAnalyzer_TimerCollector>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkMonitorStreamFrameInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>>::_clearAndDeallocate(hkMemoryAllocator &);
template hkMonitorStreamFrameInfo & hkArrayBase<hkMonitorStreamFrameInfo>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hkMonitorStreamAnalyzer::Node *>::_insertAt(hkMemoryAllocator &, int, hkMonitorStreamAnalyzer::Node *const &);
template void hkArrayBase<hkMonitorStreamAnalyzer::Node *>::_insertAt(hkMemoryAllocator &, int, hkMonitorStreamAnalyzer::Node *const *, int);
template void hkArrayBase<hkMonitorStreamAnalyzer::Node *>::_pushBack(hkMemoryAllocator &, hkMonitorStreamAnalyzer::Node *const &);
template void hkArrayBase<hkMonitorStreamColorTable::ColorPair>::_pushBack(hkMemoryAllocator &, hkMonitorStreamColorTable::ColorPair const &);
template void hkArrayBase<hkMonitorStream::TimerCommand>::_pushBack(hkMemoryAllocator &, hkMonitorStream::TimerCommand const &);
template hkResult hkArrayBase<hkMonitorStreamAnalyzer::Node *>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkMonitorStreamAnalyzerPrintByTypeInfo *>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkMonitorStreamAnalyzer::Node>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkMonitorStream::TimerCommand>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkMonitorStreamAnalyzer::Node *>::_reserveExactly(hkMemoryAllocator &, int);
template void hkArrayBase<double>::_setDataUnchecked(double *, int, int);
template void hkArrayBase<hkMonitorStreamAnalyzer_TimerCollector>::_setDataUnchecked(hkMonitorStreamAnalyzer_TimerCollector *, int, int);
template void hkArrayBase<hkMonitorStreamAnalyzer::Node *>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkMonitorStream::TimerCommand>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkMonitorStreamAnalyzer::Node *>::_spliceInto(hkMemoryAllocator &, int, int, hkMonitorStreamAnalyzer::Node *const *, int);
template unsigned int hkFlags<hkMonitorStreamAnalyzer::Node::NodeFlags, unsigned short>::anyIsSet(unsigned short) const;
template hkMonitorStreamAnalyzer::Node *& hkArrayBase<hkMonitorStreamAnalyzer::Node *>::back();
template hkMonitorStreamAnalyzerPrintByTypeInfo *& hkArrayBase<hkMonitorStreamAnalyzerPrintByTypeInfo *>::back();
template hkMonitorStreamAnalyzerPrintByTypeInfo ** hkArrayBase<hkMonitorStreamAnalyzerPrintByTypeInfo *>::begin();
template void hkArrayBase<double>::clear();
template void hkArrayBase<hkMonitorStreamAnalyzer::Node *>::clear();
template void hkArrayBase<hkMonitorStreamAnalyzerPrintByTypeInfo *>::clear();
template void hkArrayBase<hkMonitorStreamAnalyzer::Node>::clear();
template void hkArrayBase<hkMonitorStream::TimerCommand>::clear();
template void hkArrayBase<hkMonitorStreamAnalyzer_TimerCollector>::clear();
template void hkArrayBase<hkMonitorStreamFrameInfo>::clear();
template void hkArrayBase<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>>::clear();
template void hkFlags<hkMonitorStreamAnalyzer::Node::NodeFlags, unsigned short>::clear();
template void hkArray<double, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkMonitorStreamAnalyzer::Node *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkMonitorStreamAnalyzerPrintByTypeInfo *, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArray<hkMonitorStreamAnalyzer::Node, hkContainerDebugAllocator>::clearAndDeallocate();
template void hkArray<hkMonitorStream::TimerCommand, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkMonitorStreamAnalyzer_TimerCollector, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArrayBase<hkMonitorStreamAnalyzer::Node *>::copy(hkMonitorStreamAnalyzer::Node **, hkMonitorStreamAnalyzer::Node *const *, int);
template hkArrayBase<hkMonitorStreamAnalyzer::Node *> & hkArrayBase<hkMonitorStreamAnalyzer::Node *>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkMonitorStreamAnalyzer::Node *> const &, hkTrait::TraitBool<1>);
template char * hkArrayBase<char>::expandByUnchecked(int);
template hkResult hkPointerMap<char const *, unsigned int, hkContainerHeapAllocator>::get(char const *, unsigned int *) const;
template hkResult hkPointerMap<void const *, char const *, hkContainerHeapAllocator>::get(void const *, char const **) const;
template int hkArrayBase<double>::getCapacity() const;
template int hkArrayBase<hkMonitorStreamAnalyzer::Node *>::getCapacity() const;
template int hkArrayBase<hkMonitorStreamAnalyzerPrintByTypeInfo *>::getCapacity() const;
template int hkArrayBase<hkMonitorStreamColorTable::ColorPair>::getCapacity() const;
template int hkArrayBase<hkMonitorStreamAnalyzer::Node>::getCapacity() const;
template int hkArrayBase<hkMonitorStream::TimerCommand>::getCapacity() const;
template int hkArrayBase<hkMonitorStreamAnalyzer_TimerCollector>::getCapacity() const;
template int hkArrayBase<hkMonitorStreamFrameInfo>::getCapacity() const;
template int hkArrayBase<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>>::getCapacity() const;
template Dummy * hkPointerMap<char const *, unsigned int, hkContainerHeapAllocator>::getIterator() const;
template Dummy * hkStringMap<hkMonitorStreamAnalyzerPrintByTypeInfo *, hkContainerHeapAllocator>::getIterator() const;
template Dummy * hkPointerMap<char const *, unsigned int, hkContainerHeapAllocator>::getNext(Dummy *) const;
template Dummy * hkStringMap<hkMonitorStreamAnalyzerPrintByTypeInfo *, hkContainerHeapAllocator>::getNext(Dummy *) const;
template int hkArrayBase<hkMonitorStreamAnalyzer::Node *>::getSize() const;
template int hkArrayBase<hkMonitorStreamAnalyzerPrintByTypeInfo *>::getSize() const;
template int hkArrayBase<hkMonitorStreamColorTable::ColorPair>::getSize() const;
template int hkArrayBase<hkMonitorStreamAnalyzer::Node>::getSize() const;
template int hkArrayBase<hkMonitorStream::TimerCommand>::getSize() const;
template int hkArrayBase<hkMonitorStreamFrameInfo>::getSize() const;
template int hkArrayBase<hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>>::getSize() const;
template int hkStringMap<hkMonitorStreamAnalyzerPrintByTypeInfo *, hkContainerHeapAllocator>::getSize() const;
template hkMonitorStreamAnalyzerPrintByTypeInfo * hkStringMap<hkMonitorStreamAnalyzerPrintByTypeInfo *, hkContainerHeapAllocator>::getValue(Dummy *) const;
template hkMonitorStreamAnalyzerPrintByTypeInfo * hkStringMap<hkMonitorStreamAnalyzerPrintByTypeInfo *, hkContainerHeapAllocator>::getWithDefault(char const *, hkMonitorStreamAnalyzerPrintByTypeInfo *) const;
template unsigned int hkPointerMap<char const *, unsigned int, hkContainerHeapAllocator>::insert(char const *, unsigned int);
template void hkStringMap<hkMonitorStreamAnalyzerPrintByTypeInfo *, hkContainerHeapAllocator>::insert(char const *, hkMonitorStreamAnalyzerPrintByTypeInfo *);
template hkBool hkArrayBase<hkMonitorStreamAnalyzer::Node *>::isEmpty() const;
template hkBool hkPointerMap<char const *, unsigned int, hkContainerHeapAllocator>::isValid(Dummy *) const;
template hkBool hkStringMap<hkMonitorStreamAnalyzerPrintByTypeInfo *, hkContainerHeapAllocator>::isValid(Dummy *) const;
template void hkFlags<hkMonitorStreamAnalyzer::Node::NodeFlags, unsigned short>::orWith(unsigned short);
template void hkArrayBase<hkMonitorStreamAnalyzer::Node *>::popBack(int);
template void hkArrayBase<hkMonitorStream::TimerCommand>::popBack(int);
template void hkArray<char, hkContainerDebugAllocator>::pushBack(char const &);
template void hkArray<hkMonitorStreamAnalyzer::Node *, hkContainerHeapAllocator>::pushBack(hkMonitorStreamAnalyzer::Node *const &);
template void hkArray<hkMonitorStreamColorTable::ColorPair, hkContainerHeapAllocator>::pushBack(hkMonitorStreamColorTable::ColorPair const &);
template void hkArray<hkMonitorStream::TimerCommand, hkContainerHeapAllocator>::pushBack(hkMonitorStream::TimerCommand const &);
template void hkArrayBase<hkMonitorStreamAnalyzerPrintByTypeInfo *>::pushBackUnchecked(hkMonitorStreamAnalyzerPrintByTypeInfo *const &);
template hkResult hkArray<char, hkContainerDebugAllocator>::reserve(int);
template hkResult hkArray<hkMonitorStreamAnalyzerPrintByTypeInfo *, hkContainerTempAllocator>::reserve(int);
template hkResult hkArray<hkMonitorStreamAnalyzer::Node *, hkContainerHeapAllocator>::reserveExactly(int);
template void hkArray<char, hkContainerDebugAllocator>::setSize(int);
template void hkArray<hkMonitorStreamAnalyzer::Node *, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkMonitorStream::TimerCommand, hkContainerHeapAllocator>::setSize(int);
template struct Emit<float (hkMonitorStreamAnalyzer::Node::*)() const, &hkMonitorStreamAnalyzer::Node::valuesSum>;
template hkBool hkLocalArray<hkMonitorStreamAnalyzer::Node *>::wasReallocated() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, const char * a0, unsigned int a1) { ::new (p) hkMonitorStreamColorTable::ColorPair(a0, a1); }
void EmitCall2(void *p) { ::new (p) hkMonitorStreamAnalyzer::CombinedThreadSummaryOptions(); }
void EmitCall3(void *p) { ::new (p) hkMonitorStreamAnalyzer::Node(); }
#pragma inline_depth()

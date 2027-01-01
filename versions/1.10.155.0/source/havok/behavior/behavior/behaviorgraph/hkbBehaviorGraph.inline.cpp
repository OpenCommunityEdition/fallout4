// The inline functions and templates of headers that the original's compiler wrote out for hkbBehaviorGraph.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbEvent;
class __declspec(dllexport) hkPseudoRandomGenerator;
class __declspec(dllexport) hkbGeneratorPartitionInfo;
struct __declspec(dllexport) hkbNodeInfo;
class __declspec(dllexport) hkbReferencedGeneratorSyncInfo;
class __declspec(dllexport) hkRefVariant;

#include "havok/behavior/behavior/statemachine/hkbstatelistener.h"
#include "havok/common/base/algorithm/pseudorandom/hkpseudorandomgenerator.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefvariant.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/serialize/copier/hkobjectcopier.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratorpartitioninfo.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h"
#include "havok/source/behavior/behavior/linker/hkbsymbolidmap.h"
#include "havok/source/behavior/behavior/node/hkbnodeinfo.h"
#include "havok/source/behavior/behavior/utils/hkbutils.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalue.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/container/stringmap/hkcachedhashmap.h"
#include "havok/source/common/base/container/stringmap/hkstringmap.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

template hkbStateListener * hkPointerMap<hkbStateListener *, hkbStateListener *, hkContainerHeapAllocator>::LoadCast<hkbStateListener *>(unsigned __int64);
template void * hkPointerMap<void const *, void *, hkContainerHeapAllocator>::LoadCast<void *>(unsigned __int64);
template void const * hkPointerMap<void const *, void *, hkContainerHeapAllocator>::LoadCast<void const *>(unsigned __int64);
template unsigned __int64 hkPointerMap<hkbStateListener *, hkbStateListener *, hkContainerHeapAllocator>::StoreCast<hkbStateListener *>(hkbStateListener *);
template void hkArrayUtil::constructWithArray<hkbNodeChildInfo>(hkbNodeChildInfo *, int, hkbNodeChildInfo const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<short>(short *, int, short const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkbNodeInfo *>(hkbNodeInfo **, int, hkbNodeInfo *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkbStateListener *>(hkbStateListener **, int, hkbStateListener *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbNodeInfo *>(hkbNodeInfo **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbStateListener *>(hkbStateListener **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbUtils::NodeBehaviorPair>(hkbUtils::NodeBehaviorPair *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkRefVariant>(hkRefVariant *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkbVariableValue>(hkbVariableValue *, int, hkTrait::TraitBool<1>);
template float * hkAllocate<float>(int, int);
template hkbNodeInfo ** hkAllocateStack<hkbNodeInfo *>(int, char const *);
template hkbStateListener ** hkAllocateStack<hkbStateListener *>(int, char const *);
template void hkDeallocate<float>(float *);
template void hkDeallocateStack<hkbNodeInfo *>(hkbNodeInfo **, int);
template void hkDeallocateStack<hkbStateListener *>(hkbStateListener **, int);
template hkArray<int, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkbNodeInfo *, hkContainerHeapAllocator>::hkArray<hkbNodeInfo *, hkContainerHeapAllocator>();
template hkArray<hkbStateListener *, hkContainerHeapAllocator>::hkArray<hkbStateListener *, hkContainerHeapAllocator>();
template hkArray<void *, hkContainerHeapAllocator>::hkArray<void *, hkContainerHeapAllocator>();
template hkArray<hkbUtils::NodeBehaviorPair, hkContainerTempAllocator>::hkArray<hkbUtils::NodeBehaviorPair, hkContainerTempAllocator>();
template hkArray<hkRefVariant, hkContainerHeapAllocator>::hkArray<hkRefVariant, hkContainerHeapAllocator>();
template hkArray<hkbVariableValue, hkContainerHeapAllocator>::hkArray<hkbVariableValue, hkContainerHeapAllocator>();
template hkArrayBase<int>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbNodeInfo *>::hkArrayBase<hkbNodeInfo *>();
template hkArrayBase<hkbStateListener *>::hkArrayBase<hkbStateListener *>();
template hkArrayBase<hkbUtils::NodeBehaviorPair>::hkArrayBase<hkbUtils::NodeBehaviorPair>();
template hkArrayBase<hkRefVariant>::hkArrayBase<hkRefVariant>();
template hkArrayBase<hkbVariableValue>::hkArrayBase<hkbVariableValue>();
template hkFlags<hkbNodeInfo::Flags, signed char>::hkFlags(signed char);
template hkFlags<hkbNodeInfo::Flags, signed char>::hkFlags<hkbNodeInfo::Flags, signed char>();
template hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned int>::hkFlags(unsigned int);
template hkPointerMap<hkbStateListener *, hkbStateListener *, hkContainerHeapAllocator>::hkPointerMap<hkbStateListener *, hkbStateListener *, hkContainerHeapAllocator>();
template hkPointerMap<void const *, void *, hkContainerHeapAllocator>::hkPointerMap<void const *, void *, hkContainerHeapAllocator>();
template hkRefPtr<hkbReferencedGeneratorSyncInfo>::hkRefPtr<hkbReferencedGeneratorSyncInfo>();
template hkRefPtr<hkbSymbolIdMap>::hkRefPtr(hkRefPtr<hkbSymbolIdMap> const &);
template hkRefPtr<hkbSymbolIdMap>::hkRefPtr(hkbSymbolIdMap *);
template hkRefPtr<hkbSymbolIdMap>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkArray<hkbNodeInfo *, hkContainerHeapAllocator>::~hkArray<hkbNodeInfo *, hkContainerHeapAllocator>();
template hkArray<hkbStateListener *, hkContainerHeapAllocator>::~hkArray<hkbStateListener *, hkContainerHeapAllocator>();
template hkArray<void *, hkContainerHeapAllocator>::~hkArray<void *, hkContainerHeapAllocator>();
template hkArray<hkbUtils::NodeBehaviorPair, hkContainerTempAllocator>::~hkArray<hkbUtils::NodeBehaviorPair, hkContainerTempAllocator>();
template hkArray<hkRefVariant, hkContainerHeapAllocator>::~hkArray<hkRefVariant, hkContainerHeapAllocator>();
template hkArray<hkbVariableValue, hkContainerHeapAllocator>::~hkArray<hkbVariableValue, hkContainerHeapAllocator>();
template hkArrayBase<hkbNodeInfo *>::~hkArrayBase<hkbNodeInfo *>();
template hkArrayBase<hkbStateListener *>::~hkArrayBase<hkbStateListener *>();
template hkArrayBase<hkbUtils::NodeBehaviorPair>::~hkArrayBase<hkbUtils::NodeBehaviorPair>();
template hkArrayBase<hkRefVariant>::~hkArrayBase<hkRefVariant>();
template hkArrayBase<hkbVariableValue>::~hkArrayBase<hkbVariableValue>();
template hkLocalArray<hkbNodeInfo *>::~hkLocalArray<hkbNodeInfo *>();
template hkLocalArray<hkbStateListener *>::~hkLocalArray<hkbStateListener *>();
template hkPointerMap<int, short, hkContainerHeapAllocator>::~hkPointerMap<int, short, hkContainerHeapAllocator>();
template hkPointerMap<hkbStateListener *, hkbStateListener *, hkContainerHeapAllocator>::~hkPointerMap<hkbStateListener *, hkbStateListener *, hkContainerHeapAllocator>();
template hkPointerMap<void const *, void *, hkContainerHeapAllocator>::~hkPointerMap<void const *, void *, hkContainerHeapAllocator>();
template hkRefPtr<hkbReferencedGeneratorSyncInfo>::~hkRefPtr<hkbReferencedGeneratorSyncInfo>();
template void * hkArrayBase<hkbNodeInfo *>::operator new(unsigned __int64);
template void * hkPointerMap<hkbStateListener *, hkbStateListener *, hkContainerHeapAllocator>::operator new(unsigned __int64);
template void hkArrayBase<int>::operator delete(void *, unsigned __int64);
template void hkArrayBase<hkbNodeInfo *>::operator delete(void *, unsigned __int64);
template void hkPointerMap<int, short, hkContainerHeapAllocator>::operator delete(void *, unsigned __int64);
template void hkPointerMap<hkbStateListener *, hkbStateListener *, hkContainerHeapAllocator>::operator delete(void *, unsigned __int64);
template void hkRefPtr<hkbSymbolIdMap>::operator=(hkbSymbolIdMap *);
template hkbNodeInfo *& hkArrayBase<hkbNodeInfo *>::operator[](int);
template hkbStateListener *& hkArrayBase<hkbStateListener *>::operator[](int);
template hkbUtils::NodeBehaviorPair & hkArrayBase<hkbUtils::NodeBehaviorPair>::operator[](int);
template hkbNodeChildInfo const & hkArrayBase<hkbNodeChildInfo>::operator[](int) const;
template hkbReferencedGeneratorSyncInfo * hkRefPtr<hkbReferencedGeneratorSyncInfo>::operator->() const;
template hkbStateListener * hkPointerMapCast<hkbStateListener *, unsigned __int64>::LoadCast(unsigned __int64);
template void * hkPointerMapCast<void *, unsigned __int64>::LoadCast(unsigned __int64);
template void const * hkPointerMapCast<void const *, unsigned __int64>::LoadCast(unsigned __int64);
template unsigned __int64 hkPointerMapCast<hkbStateListener *, unsigned __int64>::StoreCast(hkbStateListener *);
template void hkArrayBase<hkbNodeChildInfo>::_append(hkMemoryAllocator &, hkbNodeChildInfo const *, int);
template void hkArrayBase<hkbNodeInfo *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbStateListener *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbUtils::NodeBehaviorPair>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRefVariant>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbVariableValue>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<short>::_insertAt(hkMemoryAllocator &, int, short const *, int);
template void hkArrayBase<short>::_pushBack(hkMemoryAllocator &, short const &);
template void hkArrayBase<hkbNodeInfo *>::_pushBack(hkMemoryAllocator &, hkbNodeInfo *const &);
template void hkArrayBase<hkbStateListener *>::_pushBack(hkMemoryAllocator &, hkbStateListener *const &);
template void hkArrayBase<short>::_spliceInto(hkMemoryAllocator &, int, int, short const *, int);
template void hkFlags<hkbNodeInfo::Flags, signed char>::andWith(signed char);
template void hkArray<hkbNodeChildInfo, hkContainerHeapAllocator>::append(hkbNodeChildInfo const *, int);
template float * hkArrayBase<float>::begin();
template hkbNodeChildInfo * hkArrayBase<hkbNodeChildInfo>::begin();
template void hkArrayBase<hkbNodeInfo *>::clear();
template void hkArrayBase<hkbStateListener *>::clear();
template void hkArrayBase<hkbUtils::NodeBehaviorPair>::clear();
template void hkArrayBase<hkRefVariant>::clear();
template void hkArrayBase<hkbVariableValue>::clear();
template void hkArray<hkbNodeInfo *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbStateListener *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<void *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbUtils::NodeBehaviorPair, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArray<hkRefVariant, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbVariableValue, hkContainerHeapAllocator>::clearAndDeallocate();
template hkResult hkStringMap<int, hkContainerHeapAllocator>::get(char const *, int *) const;
template int hkArrayBase<hkbNodeInfo *>::getCapacity() const;
template int hkArrayBase<hkbStateListener *>::getCapacity() const;
template int hkArrayBase<hkbUtils::NodeBehaviorPair>::getCapacity() const;
template int hkArrayBase<hkRefVariant>::getCapacity() const;
template int hkArrayBase<hkbVariableValue>::getCapacity() const;
template Dummy * hkPointerMap<int, hkArray<int, hkContainerHeapAllocator> *, hkContainerHeapAllocator>::getIterator() const;
template Dummy * hkPointerMap<hkbStateListener *, hkbStateListener *, hkContainerHeapAllocator>::getIterator() const;
template Dummy * hkPointerMap<void const *, void *, hkContainerHeapAllocator>::getIterator() const;
template Dummy * hkStringMap<int, hkContainerHeapAllocator>::getIterator() const;
template hkbStateListener * hkPointerMap<hkbStateListener *, hkbStateListener *, hkContainerHeapAllocator>::getKey(Dummy *) const;
template void const * hkPointerMap<void const *, void *, hkContainerHeapAllocator>::getKey(Dummy *) const;
template char const * hkStringMap<int, hkContainerHeapAllocator>::getKey(Dummy *) const;
template Dummy * hkPointerMap<int, hkArray<int, hkContainerHeapAllocator> *, hkContainerHeapAllocator>::getNext(Dummy *) const;
template Dummy * hkPointerMap<hkbStateListener *, hkbStateListener *, hkContainerHeapAllocator>::getNext(Dummy *) const;
template Dummy * hkPointerMap<void const *, void *, hkContainerHeapAllocator>::getNext(Dummy *) const;
template Dummy * hkStringMap<int, hkContainerHeapAllocator>::getNext(Dummy *) const;
template int hkArrayBase<hkbStateListener *>::getSize() const;
template int hkArrayBase<hkbUtils::NodeBehaviorPair>::getSize() const;
template int hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>::getSize() const;
template int hkPointerMap<hkbStateListener *, hkbStateListener *, hkContainerHeapAllocator>::getSize() const;
template int hkStringMap<int, hkContainerHeapAllocator>::getSize() const;
template hkArray<int, hkContainerHeapAllocator> * hkPointerMap<int, hkArray<int, hkContainerHeapAllocator> *, hkContainerHeapAllocator>::getValue(Dummy *) const;
template hkbStateListener * hkPointerMap<hkbStateListener *, hkbStateListener *, hkContainerHeapAllocator>::getValue(Dummy *) const;
template void * hkPointerMap<void const *, void *, hkContainerHeapAllocator>::getValue(Dummy *) const;
template int hkStringMap<int, hkContainerHeapAllocator>::getValue(Dummy *) const;
template hkbStateListener * hkPointerMap<hkbStateListener *, hkbStateListener *, hkContainerHeapAllocator>::getWithDefault(hkbStateListener *, hkbStateListener *) const;
template unsigned int hkPointerMap<hkbStateListener *, hkbStateListener *, hkContainerHeapAllocator>::insert(hkbStateListener *, hkbStateListener *);
template hkBool hkPointerMap<int, hkArray<int, hkContainerHeapAllocator> *, hkContainerHeapAllocator>::isValid(Dummy *) const;
template hkBool hkPointerMap<hkbStateListener *, hkbStateListener *, hkContainerHeapAllocator>::isValid(Dummy *) const;
template hkBool hkPointerMap<void const *, void *, hkContainerHeapAllocator>::isValid(Dummy *) const;
template hkBool hkStringMap<int, hkContainerHeapAllocator>::isValid(Dummy *) const;
template void hkFlags<hkbNodeInfo::Flags, signed char>::orWith(signed char);
template void hkArray<short, hkContainerHeapAllocator>::pushBack(short const &);
template void hkArray<hkbNodeInfo *, hkContainerHeapAllocator>::pushBack(hkbNodeInfo *const &);
template void hkArray<hkbStateListener *, hkContainerHeapAllocator>::pushBack(hkbStateListener *const &);
template hkResult hkPointerMap<hkbStateListener *, hkbStateListener *, hkContainerHeapAllocator>::remove(hkbStateListener *);
template void hkRefPtr<hkbReferencedGeneratorSyncInfo>::setAndDontIncrementRefCount(hkbReferencedGeneratorSyncInfo *);
template void hkFlags<hkbNodeInfo::Flags, signed char>::setWithMask(signed char, signed char);
template hkBool hkLocalArray<hkbNodeInfo *>::wasReallocated() const;
template hkBool hkLocalArray<hkbStateListener *>::wasReallocated() const;

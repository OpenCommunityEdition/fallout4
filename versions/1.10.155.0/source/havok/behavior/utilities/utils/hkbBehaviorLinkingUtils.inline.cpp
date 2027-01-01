// The inline functions and templates of headers that the original's compiler wrote out for hkbBehaviorLinkingUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbBehaviorGraphStringData;
class __declspec(dllexport) hkbBehaviorGraphData;
class __declspec(dllexport) hkbVariableValueSet;
class __declspec(dllexport) hkbSequence;
class __declspec(dllexport) hkbClipGenerator;
class __declspec(dllexport) hkbBehaviorGraph;

#include "havok/behavior/behavior/sequence/hkbsequence.h"
#include "havok/behavior/behavior/sequence/hkbsequencestringdata.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hkrefvariant.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraphdata.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraphstringdata.h"
#include "havok/source/behavior/behavior/character/hkbanimationbindingset.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/event/hkbeventinfo.h"
#include "havok/source/behavior/behavior/generator/clip/hkbclipgenerator.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/behavior/utils/hkbutils.h"
#include "havok/source/behavior/behavior/variables/hkbvariableinfo.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalue.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalueset.h"
#include "havok/source/behavior/utilities/utils/hkbassetloader.h"
#include "havok/source/behavior/utilities/utils/hkbbehaviorlinkingutils.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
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

template unsigned __int64 hkPointerMap<hkbBehaviorGraph *, int, hkContainerHeapAllocator>::StoreCast<int>(int);
template unsigned __int64 hkPointerMap<hkbBehaviorGraph *, int, hkContainerHeapAllocator>::StoreCast<hkbBehaviorGraph *>(hkbBehaviorGraph *);
template int hkbVariableValueSet::addQuad<hkVector4f>(hkVector4f const &);
template int hkbVariableValueSet::addWord<int>(int);
template void hkArrayUtil::construct<hkbAnimationBindingWithTriggers *>(hkbAnimationBindingWithTriggers **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkbBehaviorLinkingUtils::BundleBindingInfo>(hkbBehaviorLinkingUtils::BundleBindingInfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkRefPtr<hkbAssetBundle>>(hkRefPtr<hkbAssetBundle> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkbBehaviorGraph *>(hkbBehaviorGraph **, int, hkbBehaviorGraph *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkbVariableBounds>(hkbVariableBounds *, int, hkbVariableBounds const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkbEventInfo>(hkbEventInfo *, int, hkbEventInfo const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkbVariableInfo>(hkbVariableInfo *, int, hkbVariableInfo const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkbVariableValue>(hkbVariableValue *, int, hkbVariableValue const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbBehaviorGraph *>(hkbBehaviorGraph **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbBehaviorLinkingUtils::BundleBindingInfo>(hkbBehaviorLinkingUtils::BundleBindingInfo *, int, hkTrait::TraitBool<0>);
template hkbEventInfo const * hkAddByteOffsetConst<hkbEventInfo>(hkbEventInfo const *, __int64);
template hkbVariableInfo const * hkAddByteOffsetConst<hkbVariableInfo>(hkbVariableInfo const *, __int64);
template hkbBehaviorLinkingUtils::BundleBindingInfo * hkAllocateStack<hkbBehaviorLinkingUtils::BundleBindingInfo>(int, char const *);
template void hkDeallocateStack<hkbBehaviorLinkingUtils::BundleBindingInfo>(hkbBehaviorLinkingUtils::BundleBindingInfo *, int);
template hkArray<hkbBehaviorGraph *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkbNode *, hkContainerTempAllocator>::hkArray();
template hkArray<hkbBehaviorLinkingUtils::BundleBindingInfo, hkContainerHeapAllocator>::hkArray();
template hkArray<hkbUtils::NodeBehaviorPair, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkbBehaviorGraph *>::hkArrayBase();
template hkArrayBase<hkbBehaviorLinkingUtils::BundleBindingInfo>::hkArrayBase();
template hkLocalArray<hkbBehaviorLinkingUtils::BundleBindingInfo>::hkLocalArray(int);
template hkPointerMap<hkbBehaviorGraph *, int, hkContainerHeapAllocator>::hkPointerMap();
template hkRefPtr<hkbAssetBundle>::hkRefPtr();
template hkStringMap<hkbBehaviorLinkingUtils::BundleBindingInfo *, hkContainerHeapAllocator>::hkStringMap();
template hkArray<hkbBehaviorGraph *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkbNode *, hkContainerTempAllocator>::~hkArray();
template hkArray<hkbBehaviorLinkingUtils::BundleBindingInfo, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkbUtils::NodeBehaviorPair, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkbBehaviorGraph *>::~hkArrayBase();
template hkArrayBase<hkbBehaviorLinkingUtils::BundleBindingInfo>::~hkArrayBase();
template hkLocalArray<hkbBehaviorLinkingUtils::BundleBindingInfo>::~hkLocalArray();
template hkPointerMap<hkbBehaviorGraph *, int, hkContainerHeapAllocator>::~hkPointerMap();
template void hkRefPtr<hkbAssetBundle>::operator=(hkbAssetBundle *);
template hkBool hkEnum<hkbVariableInfo::VariableType, signed char>::operator==(hkbVariableInfo::VariableType) const;
template hkbBehaviorGraph *& hkArrayBase<hkbBehaviorGraph *>::operator[](int);
template hkbCharacter *const & hkArrayBase<hkbCharacter *>::operator[](int) const;
template hkbVariableBounds const & hkArrayBase<hkbVariableBounds>::operator[](int) const;
template hkRefPtr<hkbAssetBundle> & hkArrayBase<hkRefPtr<hkbAssetBundle>>::operator[](int);
template hkBool const & hkArrayBase<hkBool>::operator[](int) const;
template hkRefVariant const & hkArrayBase<hkRefVariant>::operator[](int) const;
template struct EmitConversion<hkRefPtr<hkbSequenceStringData>, hkbSequenceStringData *>;
template void hkArrayBase<hkbBehaviorGraph *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbBehaviorLinkingUtils::BundleBindingInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template hkbAnimationBindingWithTriggers ** hkArrayBase<hkbAnimationBindingWithTriggers *>::_expandBy(hkMemoryAllocator &, int);
template hkbBehaviorLinkingUtils::BundleBindingInfo & hkArrayBase<hkbBehaviorLinkingUtils::BundleBindingInfo>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<float>::_pushBack(hkMemoryAllocator &, float const &);
template void hkArrayBase<hkbBehaviorGraph *>::_pushBack(hkMemoryAllocator &, hkbBehaviorGraph *const &);
template void hkArrayBase<hkbVariableBounds>::_pushBack(hkMemoryAllocator &, hkbVariableBounds const &);
template void hkArrayBase<hkbEventInfo>::_pushBack(hkMemoryAllocator &, hkbEventInfo const &);
template void hkArrayBase<hkbVariableInfo>::_pushBack(hkMemoryAllocator &, hkbVariableInfo const &);
template void hkArrayBase<hkbVariableValue>::_pushBack(hkMemoryAllocator &, hkbVariableValue const &);
template hkResult hkArrayBase<hkbAnimationBindingWithTriggers *>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkbUtils::NodeBehaviorPair>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkRefPtr<hkbAssetBundle>>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkRefPtr<hkbAssetBundle>>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkbBehaviorGraph *>::clear();
template void hkArrayBase<hkbBehaviorLinkingUtils::BundleBindingInfo>::clear();
template void hkArray<hkbBehaviorGraph *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbNode *, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArray<hkbBehaviorLinkingUtils::BundleBindingInfo, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbUtils::NodeBehaviorPair, hkContainerHeapAllocator>::clearAndDeallocate();
template hkbAnimationBindingWithTriggers ** hkArray<hkbAnimationBindingWithTriggers *, hkContainerHeapAllocator>::expandBy(int);
template hkbBehaviorLinkingUtils::BundleBindingInfo & hkArray<hkbBehaviorLinkingUtils::BundleBindingInfo, hkContainerHeapAllocator>::expandOne();
template Dummy * hkStringMap<int, hkContainerHeapAllocator>::findOrInsertKey(char const *, int);
template hkResult hkStringMap<hkbBehaviorLinkingUtils::BundleBindingInfo *, hkContainerHeapAllocator>::get(char const *, hkbBehaviorLinkingUtils::BundleBindingInfo **) const;
template int hkArrayBase<hkbBehaviorGraph *>::getCapacity() const;
template int hkArrayBase<hkbBehaviorLinkingUtils::BundleBindingInfo>::getCapacity() const;
template int hkArrayBase<hkbVariableBounds>::getCapacity() const;
template int hkArrayBase<hkbEventInfo>::getCapacity() const;
template int hkArrayBase<hkbVariableInfo>::getCapacity() const;
template int hkArrayBase<hkbBehaviorGraph *>::getSize() const;
template int hkArrayBase<hkbVariableBounds>::getSize() const;
template int hkArrayBase<hkRefPtr<hkbAssetBundle>>::getSize() const;
template hkbBehaviorGraph * hkStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator>::getWithDefault(char const *, hkbBehaviorGraph *) const;
template hkBool hkPointerMap<hkbBehaviorGraph *, int, hkContainerHeapAllocator>::hasKey(hkbBehaviorGraph *) const;
template unsigned int hkPointerMap<hkbBehaviorGraph *, int, hkContainerHeapAllocator>::insert(hkbBehaviorGraph *, int);
template void hkStringMap<hkbBehaviorLinkingUtils::BundleBindingInfo *, hkContainerHeapAllocator>::insert(char const *, hkbBehaviorLinkingUtils::BundleBindingInfo *);
template void hkArray<float, hkContainerHeapAllocator>::pushBack(float const &);
template void hkArray<hkbBehaviorGraph *, hkContainerHeapAllocator>::pushBack(hkbBehaviorGraph *const &);
template void hkArray<hkbUtils::NodeBehaviorPair, hkContainerHeapAllocator>::pushBack(hkbUtils::NodeBehaviorPair const &);
template void hkArray<hkbVariableBounds, hkContainerHeapAllocator>::pushBack(hkbVariableBounds const &);
template void hkArray<hkbEventInfo, hkContainerHeapAllocator>::pushBack(hkbEventInfo const &);
template void hkArray<hkbVariableInfo, hkContainerHeapAllocator>::pushBack(hkbVariableInfo const &);
template void hkArray<hkbVariableValue, hkContainerHeapAllocator>::pushBack(hkbVariableValue const &);
template hkResult hkArray<hkbUtils::NodeBehaviorPair, hkContainerHeapAllocator>::reserve(int);
template void hkArray<hkRefPtr<hkbAssetBundle>, hkContainerHeapAllocator>::setSize(int);
template hkbSequenceStringData * hkRefPtr<hkbSequenceStringData>::val() const;
template hkBool hkLocalArray<hkbBehaviorLinkingUtils::BundleBindingInfo>::wasReallocated() const;

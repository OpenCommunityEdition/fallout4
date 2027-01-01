// The inline functions and templates of headers that the original's compiler wrote out for hkbBehaviorGraph.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbEvent;
struct __declspec(dllexport) hkbNodeInfo;
class __declspec(dllexport) hkbNodeInternalStateInfo;
class __declspec(dllexport) hkbVariableValueSet;
class __declspec(dllexport) hkDisableError;
class __declspec(dllexport) hkPseudoRandomGenerator;
class __declspec(dllexport) hkaDefaultAnimationControl;
class __declspec(dllexport) hkbBehaviorGraph;
class __declspec(dllexport) hkbGeneratorOutput;
class __declspec(dllexport) hkbGeneratorPartitionInfo;
class __declspec(dllexport) hkbReferencedGeneratorSyncInfo;
class __declspec(dllexport) hkRefVariant;
class __declspec(dllexport) IBehaviorGraphSymbolSwapSingleton;
class __declspec(dllexport) hkbNode;
class __declspec(dllexport) hkbGenerator;
class __declspec(dllexport) hkbSequence;
class __declspec(dllexport) hkbGeneratorSyncInfo;
class __declspec(dllexport) hkbStateMachine;
class __declspec(dllexport) hkbEventBase;
struct __declspec(dllexport) hkbNodeChildInfo;
class __declspec(dllexport) hkbCharacter;
class __declspec(dllexport) hkaAnimationControl;
class __declspec(dllexport) hkbBehaviorReferenceGenerator;

#include <new>
#include <xmmintrin.h>
#include "havok/behavior/behavior/behaviorgraph/hkbbehaviorgraphinternalstate.h"
#include "havok/behavior/behavior/sequence/hkbsequence.h"
#include "havok/behavior/behavior/statemachine/hkbstatelistener.h"
#include "havok/common/base/algorithm/pseudorandom/hkpseudorandomgenerator.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/bitfield/hkbitfield.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/container/pointermap/hklocalpointermap.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/container/stringmap/hkcachedhashmap.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/debugutil/determinismutil/hkcheckdeterminismutil.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/system/error/hkerror.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hkrefvariant.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/serialize/copier/hkobjectcopier.h"
#include "havok/source/animation/animation/playback/control/default/hkadefaultanimationcontrol.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraphdata.h"
#include "havok/source/behavior/behavior/behaviorgraph/ibehaviorgraphsymbolswapsingleton.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratorpartitioninfo.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h"
#include "havok/source/behavior/behavior/linker/hkbsymbolidmap.h"
#include "havok/source/behavior/behavior/multithreaded/hkbbehaviorjob.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/behavior/node/hkbnodeinfo.h"
#include "havok/source/behavior/behavior/statemachine/hkbstatemachine.h"
#include "havok/source/behavior/behavior/utils/hkbutils.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalue.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalueset.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/container/stringmap/hkcachedhashmap.h"
#include "havok/source/common/base/container/stringmap/hkstringmap.h"
#include "havok/source/common/base/debugutil/determinismutil/hkcheckdeterminismutil.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/animation/animation/animation/hkaanimationbinding.h"
#include "havok/source/animation/animation/playback/control/hkaanimationcontrol.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/generator/behaviorreference/hkbbehaviorreferencegenerator.h"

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

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
int (*phkMath_countBitsSet)(unsigned int) = &hkMath::countBitsSet;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
template int hkPointerMap<hkbGenerator *, int, hkContainerHeapAllocator>::LoadCast<int>(unsigned __int64);
template hkbBehaviorGraph * hkPointerMap<hkbBehaviorGraph *, hkbBehaviorGraph *, hkContainerHeapAllocator>::LoadCast<hkbBehaviorGraph *>(unsigned __int64);
template hkbGeneratorOutput * hkPointerMap<hkbNode *, hkbGeneratorOutput *, hkContainerHeapAllocator>::LoadCast<hkbGeneratorOutput *>(unsigned __int64);
template hkbNode * hkPointerMap<hkbNode *, hkbNode *, hkContainerHeapAllocator>::LoadCast<hkbNode *>(unsigned __int64);
template hkbStateListener * hkPointerMap<hkbStateListener *, hkbStateListener *, hkContainerHeapAllocator>::LoadCast<hkbStateListener *>(unsigned __int64);
template void * hkPointerMap<void const *, void *, hkContainerHeapAllocator>::LoadCast<void *>(unsigned __int64);
template hkbNodeInternalStateInfo const * hkPointerMap<short, hkbNodeInternalStateInfo const *, hkContainerHeapAllocator>::LoadCast<hkbNodeInternalStateInfo const *>(unsigned __int64);
template void const * hkPointerMap<void const *, void *, hkContainerHeapAllocator>::LoadCast<void const *>(unsigned __int64);
template unsigned __int64 hkPointerMap<short, hkbNodeInternalStateInfo const *, hkContainerHeapAllocator>::StoreCast<short>(short);
template unsigned __int64 hkPointerMap<hkbGenerator *, int, hkContainerHeapAllocator>::StoreCast<int>(int);
template unsigned __int64 hkPointerMap<hkbBehaviorGraph *, hkbBehaviorGraph *, hkContainerHeapAllocator>::StoreCast<hkbBehaviorGraph *>(hkbBehaviorGraph *);
template unsigned __int64 hkPointerMap<hkbGenerator *, int, hkContainerHeapAllocator>::StoreCast<hkbGenerator *>(hkbGenerator *);
template unsigned __int64 hkPointerMap<hkbNode *, hkbGeneratorOutput *, hkContainerHeapAllocator>::StoreCast<hkbGeneratorOutput *>(hkbGeneratorOutput *);
template unsigned __int64 hkPointerMap<hkbNode *, hkbNode *, hkContainerHeapAllocator>::StoreCast<hkbNode *>(hkbNode *);
template unsigned __int64 hkPointerMap<hkbNode *, hkbGeneratorOutput *, hkContainerHeapAllocator>::StoreCast<hkbNode *>(hkbNode *);
template unsigned __int64 hkPointerMap<hkbStateListener *, hkbStateListener *, hkContainerHeapAllocator>::StoreCast<hkbStateListener *>(hkbStateListener *);
template unsigned __int64 hkPointerMap<short, hkbNodeInternalStateInfo const *, hkContainerHeapAllocator>::StoreCast<hkbNodeInternalStateInfo const *>(hkbNodeInternalStateInfo const *);
template hkbNodeInfo & hkbBehaviorGraph::accessNodeInfo<1>(hkbNode const *);
template void hkCheckDeterminismUtil::checkMt<unsigned int>(int, unsigned int const &);
template void hkCheckDeterminismUtil::checkMt<hkBool>(int, hkBool const &);
template void hkCheckDeterminismUtil::checkMt<bool>(int, bool const &);
template void hkArrayUtil::constructWithArray<hkbNodeChildInfo>(hkbNodeChildInfo *, int, hkbNodeChildInfo const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<short>(short *, int, short const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkbNodeInfo *>(hkbNodeInfo **, int, hkbNodeInfo *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkbBehaviorGraph::GlobalTransitionData *>(hkbBehaviorGraph::GlobalTransitionData **, int, hkbBehaviorGraph::GlobalTransitionData *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkbGeneratorOutput *>(hkbGeneratorOutput **, int, hkbGeneratorOutput *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkbNode *>(hkbNode **, int, hkbNode *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkbStateListener *>(hkbStateListener **, int, hkbStateListener *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkRefPtr<hkbNodeInternalStateInfo>>(hkRefPtr<hkbNodeInternalStateInfo> *, int, hkRefPtr<hkbNodeInternalStateInfo> const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkbNodeInfo *>(hkbNodeInfo **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbBehaviorGraph::GlobalTransitionData *>(hkbBehaviorGraph::GlobalTransitionData **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbGenerateNodesJob *>(hkbGenerateNodesJob **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbGeneratorOutput *>(hkbGeneratorOutput **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbNode *>(hkbNode **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbStateListener *>(hkbStateListener **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbUtils::NodeBehaviorPair>(hkbUtils::NodeBehaviorPair *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkRefVariant>(hkRefVariant *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkbVariableValue>(hkbVariableValue *, int, hkTrait::TraitBool<1>);
template hkbGeneratorSyncInfo const & hkbBehaviorGraph::getSyncInfo<1>(hkbGenerator const *) const;
template hkRefPtr<hkbNodeInternalStateInfo> const * hkAddByteOffsetConst<hkRefPtr<hkbNodeInternalStateInfo>>(hkRefPtr<hkbNodeInternalStateInfo> const *, __int64);
template float * hkAllocate<float>(int, int);
template hkbNodeInfo ** hkAllocateStack<hkbNodeInfo *>(int, char const *);
template hkbGeneratorOutput ** hkAllocateStack<hkbGeneratorOutput *>(int, char const *);
template hkbNode ** hkAllocateStack<hkbNode *>(int, char const *);
template hkbStateListener ** hkAllocateStack<hkbStateListener *>(int, char const *);
template hkbGeneratorOutput const ** hkAllocateStack<hkbGeneratorOutput const *>(int, char const *);
template hkbGeneratorOutput * hkAllocateStack<hkbGeneratorOutput>(int, char const *);
template void hkDeallocate<float>(float *);
template void hkDeallocateStack<hkbNodeInfo *>(hkbNodeInfo **, int);
template void hkDeallocateStack<hkbGeneratorOutput *>(hkbGeneratorOutput **, int);
template void hkDeallocateStack<hkbNode *>(hkbNode **, int);
template void hkDeallocateStack<hkbStateListener *>(hkbStateListener **, int);
template void hkDeallocateStack<hkbGeneratorOutput const *>(hkbGeneratorOutput const **, int);
template void hkDeallocateStack<hkbGeneratorOutput>(hkbGeneratorOutput *, int);
template hkArray<int, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkbNodeInfo *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkbBehaviorGraph::GlobalTransitionData *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkbGenerateNodesJob *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkbGeneratorOutput *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkbNode *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkbStateListener *, hkContainerHeapAllocator>::hkArray();
template hkArray<void *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkbUtils::NodeBehaviorPair, hkContainerTempAllocator>::hkArray();
template hkArray<hkRefVariant, hkContainerHeapAllocator>::hkArray();
template hkArray<hkbVariableValue, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<int>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbNodeInfo *>::hkArrayBase();
template hkArrayBase<hkbBehaviorGraph::GlobalTransitionData *>::hkArrayBase();
template hkArrayBase<hkbGenerateNodesJob *>::hkArrayBase();
template hkArrayBase<hkbGeneratorOutput *>::hkArrayBase();
template hkArrayBase<hkbNode *>::hkArrayBase();
template hkArrayBase<hkbStateListener *>::hkArrayBase();
template hkArrayBase<hkbUtils::NodeBehaviorPair>::hkArrayBase();
template hkArrayBase<hkRefVariant>::hkArrayBase();
template hkArrayBase<hkbVariableValue>::hkArrayBase();
template hkEnum<hkbBehaviorGraph::VariableMode, signed char>::hkEnum(hkbBehaviorGraph::VariableMode);
template hkEnum<hkbBehaviorGraph::VariableMode, signed char>::hkEnum();
template hkFixedArray<hkbGeneratorOutput const *>::hkFixedArray();
template hkFlags<hkbNodeInfo::Flags, signed char>::hkFlags(signed char);
template hkFlags<hkbNodeInfo::Flags, signed char>::hkFlags();
template hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned int>::hkFlags(unsigned int);
template hkLocalArray<hkbNodeInfo *>::hkLocalArray(int);
template hkLocalArray<hkbGeneratorOutput *>::hkLocalArray(int);
template hkLocalArray<hkbNode *>::hkLocalArray(int);
template hkLocalArray<hkbStateListener *>::hkLocalArray(int);
template hkLocalBuffer<hkbGeneratorOutput const *>::hkLocalBuffer(int, char const *);
template hkLocalPointerMap<short, hkbNodeInternalStateInfo const *, hkContainerHeapAllocator>::hkLocalPointerMap(int);
template hkLocalPointerMap<hkbGenerator *, int, hkContainerHeapAllocator>::hkLocalPointerMap(int);
template hkPadSpu<hkbGeneratorOutput const **>::hkPadSpu();
template hkPointerMap<short, hkbNodeInternalStateInfo const *, hkContainerHeapAllocator>::hkPointerMap(hkPointerMap<short, hkbNodeInternalStateInfo const *, hkContainerHeapAllocator>::InternalInitializer);
template hkPointerMap<hkbBehaviorGraph *, hkbBehaviorGraph *, hkContainerHeapAllocator>::hkPointerMap();
template hkPointerMap<hkbGenerator *, int, hkContainerHeapAllocator>::hkPointerMap(hkPointerMap<hkbGenerator *, int, hkContainerHeapAllocator>::InternalInitializer);
template hkPointerMap<hkbGenerator *, int, hkContainerHeapAllocator>::hkPointerMap();
template hkPointerMap<hkbNode *, hkbNode *, hkContainerHeapAllocator>::hkPointerMap();
template hkPointerMap<hkbNode *, hkbGeneratorOutput *, hkContainerHeapAllocator>::hkPointerMap();
template hkPointerMap<hkbStateListener *, hkbStateListener *, hkContainerHeapAllocator>::hkPointerMap();
template hkPointerMap<void const *, void *, hkContainerHeapAllocator>::hkPointerMap();
template hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkbBehaviorGraphData>::hkRefPtr(hkRefPtr<hkbBehaviorGraphData> const &);
template hkRefPtr<hkbBehaviorGraphData>::hkRefPtr(hkbBehaviorGraphData *);
template hkRefPtr<hkbBehaviorGraphData>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkbGenerator>::hkRefPtr(hkRefPtr<hkbGenerator> const &);
template hkRefPtr<hkbGenerator>::hkRefPtr(hkbGenerator *);
template hkRefPtr<hkbGenerator>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkbNodeInternalStateInfo>::hkRefPtr(hkRefPtr<hkbNodeInternalStateInfo> const &);
template hkRefPtr<hkbNodeInternalStateInfo>::hkRefPtr(hkbNodeInternalStateInfo *);
template hkRefPtr<hkbReferencedGeneratorSyncInfo>::hkRefPtr();
template hkRefPtr<hkbSymbolIdMap>::hkRefPtr(hkRefPtr<hkbSymbolIdMap> const &);
template hkRefPtr<hkbSymbolIdMap>::hkRefPtr(hkbSymbolIdMap *);
template hkRefPtr<hkbSymbolIdMap>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkArray<hkbNodeInfo *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkbBehaviorGraph::GlobalTransitionData *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkbGenerateNodesJob *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkbGeneratorOutput *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkbNode *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkbStateListener *, hkContainerHeapAllocator>::~hkArray();
template hkArray<void *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkbUtils::NodeBehaviorPair, hkContainerTempAllocator>::~hkArray();
template hkArray<hkRefVariant, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkbVariableValue, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkbNodeInfo *>::~hkArrayBase();
template hkArrayBase<hkbBehaviorGraph::GlobalTransitionData *>::~hkArrayBase();
template hkArrayBase<hkbGenerateNodesJob *>::~hkArrayBase();
template hkArrayBase<hkbGeneratorOutput *>::~hkArrayBase();
template hkArrayBase<hkbNode *>::~hkArrayBase();
template hkArrayBase<hkbStateListener *>::~hkArrayBase();
template hkArrayBase<hkbUtils::NodeBehaviorPair>::~hkArrayBase();
template hkArrayBase<hkRefVariant>::~hkArrayBase();
template hkArrayBase<hkbVariableValue>::~hkArrayBase();
template hkLocalArray<hkbNodeInfo *>::~hkLocalArray();
template hkLocalArray<hkbGeneratorOutput *>::~hkLocalArray();
template hkLocalArray<hkbNode *>::~hkLocalArray();
template hkLocalArray<hkbStateListener *>::~hkLocalArray();
template hkLocalBuffer<hkbGeneratorOutput const *>::~hkLocalBuffer();
template hkLocalPointerMap<short, hkbNodeInternalStateInfo const *, hkContainerHeapAllocator>::~hkLocalPointerMap();
template hkLocalPointerMap<hkbGenerator *, int, hkContainerHeapAllocator>::~hkLocalPointerMap();
template hkPointerMap<short, hkbNodeInternalStateInfo const *, hkContainerHeapAllocator>::~hkPointerMap();
template hkPointerMap<int, short, hkContainerHeapAllocator>::~hkPointerMap();
template hkPointerMap<hkbBehaviorGraph *, hkbBehaviorGraph *, hkContainerHeapAllocator>::~hkPointerMap();
template hkPointerMap<hkbGenerator *, int, hkContainerHeapAllocator>::~hkPointerMap();
template hkPointerMap<hkbNode *, hkbNode *, hkContainerHeapAllocator>::~hkPointerMap();
template hkPointerMap<hkbNode *, hkbGeneratorOutput *, hkContainerHeapAllocator>::~hkPointerMap();
template hkPointerMap<hkbStateListener *, hkbStateListener *, hkContainerHeapAllocator>::~hkPointerMap();
template hkPointerMap<void const *, void *, hkContainerHeapAllocator>::~hkPointerMap();
template hkRefPtr<hkbBehaviorGraphData>::~hkRefPtr();
template hkRefPtr<hkbGenerator>::~hkRefPtr();
template hkRefPtr<hkbNodeInternalStateInfo>::~hkRefPtr();
template hkRefPtr<hkbReferencedGeneratorSyncInfo>::~hkRefPtr();
template void * hkArrayBase<hkbNodeInfo *>::operator new(unsigned __int64);
template void * hkPointerMap<hkbNode *, hkbNode *, hkContainerHeapAllocator>::operator new(unsigned __int64);
template void * hkPointerMap<hkbStateListener *, hkbStateListener *, hkContainerHeapAllocator>::operator new(unsigned __int64);
template void hkArrayBase<int>::operator delete(void *, unsigned __int64);
template void hkArrayBase<hkbNodeInfo *>::operator delete(void *, unsigned __int64);
template void hkPointerMap<unsigned short, hkbStateMachine *, hkContainerHeapAllocator>::operator delete(void *, unsigned __int64);
template void hkPointerMap<int, short, hkContainerHeapAllocator>::operator delete(void *, unsigned __int64);
template void hkPointerMap<hkbNode *, hkbNode *, hkContainerHeapAllocator>::operator delete(void *, unsigned __int64);
template void hkPointerMap<hkbStateListener *, hkbStateListener *, hkContainerHeapAllocator>::operator delete(void *, unsigned __int64);
template void hkEnum<hkbNode::CloneState, signed char>::operator=(hkbNode::CloneState);
template void hkPadSpu<hkbGeneratorOutput const **>::operator=(hkbGeneratorOutput const **);
template void hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>::operator=(hkbBehaviorGraph::GlobalTransitionData *);
template void hkRefPtr<hkbBehaviorGraphData>::operator=(hkbBehaviorGraphData *);
template void hkRefPtr<hkbGenerator>::operator=(hkbGenerator *);
template void hkRefPtr<hkbSymbolIdMap>::operator=(hkbSymbolIdMap *);
template hkBool hkEnum<hkbBehaviorGraph::VariableMode, signed char>::operator==(hkbBehaviorGraph::VariableMode) const;
template hkbNodeInfo *& hkArrayBase<hkbNodeInfo *>::operator[](int);
template hkbBehaviorGraph::GlobalTransitionData *& hkArrayBase<hkbBehaviorGraph::GlobalTransitionData *>::operator[](int);
template hkbGenerateNodesJob *& hkArrayBase<hkbGenerateNodesJob *>::operator[](int);
template hkbGeneratorOutput *& hkArrayBase<hkbGeneratorOutput *>::operator[](int);
template hkbNode *& hkArrayBase<hkbNode *>::operator[](int);
template hkbStateListener *& hkArrayBase<hkbStateListener *>::operator[](int);
template hkbUtils::NodeBehaviorPair & hkArrayBase<hkbUtils::NodeBehaviorPair>::operator[](int);
template hkbNodeChildInfo const & hkArrayBase<hkbNodeChildInfo>::operator[](int) const;
template hkRefPtr<hkbNodeInternalStateInfo> const & hkArrayBase<hkRefPtr<hkbNodeInternalStateInfo>>::operator[](int) const;
template hkbGeneratorOutput const *& hkFixedArray<hkbGeneratorOutput const *>::operator[](int);
template struct EmitConversion<hkPadSpu<hkbGeneratorOutput const **>, hkbGeneratorOutput const **>;
template struct EmitConversion<hkRefPtr<hkbNodeInternalStateInfo>, hkbNodeInternalStateInfo *>;
template struct EmitConversion<hkRefPtr<hkbVariableValueSet>, hkbVariableValueSet *>;
template hkbBehaviorGraphData * hkRefPtr<hkbBehaviorGraphData>::operator->() const;
template hkbReferencedGeneratorSyncInfo * hkRefPtr<hkbReferencedGeneratorSyncInfo>::operator->() const;
template hkbBehaviorGraph * hkPointerMapCast<hkbBehaviorGraph *, unsigned __int64>::LoadCast(unsigned __int64);
template hkbGeneratorOutput * hkPointerMapCast<hkbGeneratorOutput *, unsigned __int64>::LoadCast(unsigned __int64);
template hkbNode * hkPointerMapCast<hkbNode *, unsigned __int64>::LoadCast(unsigned __int64);
template hkbStateListener * hkPointerMapCast<hkbStateListener *, unsigned __int64>::LoadCast(unsigned __int64);
template void * hkPointerMapCast<void *, unsigned __int64>::LoadCast(unsigned __int64);
template hkbNodeInternalStateInfo const * hkPointerMapCast<hkbNodeInternalStateInfo const *, unsigned __int64>::LoadCast(unsigned __int64);
template void const * hkPointerMapCast<void const *, unsigned __int64>::LoadCast(unsigned __int64);
template unsigned __int64 hkPointerMapCast<hkbBehaviorGraph *, unsigned __int64>::StoreCast(hkbBehaviorGraph *);
template unsigned __int64 hkPointerMapCast<hkbGenerator *, unsigned __int64>::StoreCast(hkbGenerator *);
template unsigned __int64 hkPointerMapCast<hkbNode *, unsigned __int64>::StoreCast(hkbNode *);
template unsigned __int64 hkPointerMapCast<hkbStateListener *, unsigned __int64>::StoreCast(hkbStateListener *);
template unsigned __int64 hkPointerMapCast<hkbNodeInternalStateInfo const *, unsigned __int64>::StoreCast(hkbNodeInternalStateInfo const *);
template void hkArrayBase<hkbNodeChildInfo>::_append(hkMemoryAllocator &, hkbNodeChildInfo const *, int);
template void hkArrayBase<hkbNodeInfo *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbBehaviorGraph::GlobalTransitionData *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbGenerateNodesJob *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbGeneratorOutput *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbNode *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbStateListener *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbUtils::NodeBehaviorPair>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRefVariant>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbVariableValue>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<short>::_insertAt(hkMemoryAllocator &, int, short const &);
template void hkArrayBase<short>::_insertAt(hkMemoryAllocator &, int, short const *, int);
template void hkArrayBase<short>::_pushBack(hkMemoryAllocator &, short const &);
template void hkArrayBase<hkbNodeInfo *>::_pushBack(hkMemoryAllocator &, hkbNodeInfo *const &);
template void hkArrayBase<hkbBehaviorGraph::GlobalTransitionData *>::_pushBack(hkMemoryAllocator &, hkbBehaviorGraph::GlobalTransitionData *const &);
template void hkArrayBase<hkbGeneratorOutput *>::_pushBack(hkMemoryAllocator &, hkbGeneratorOutput *const &);
template void hkArrayBase<hkbNode *>::_pushBack(hkMemoryAllocator &, hkbNode *const &);
template void hkArrayBase<hkbStateListener *>::_pushBack(hkMemoryAllocator &, hkbStateListener *const &);
template void hkArrayBase<hkRefPtr<hkbNodeInternalStateInfo>>::_pushBack(hkMemoryAllocator &, hkRefPtr<hkbNodeInternalStateInfo> const &);
template void hkArrayBase<short>::_spliceInto(hkMemoryAllocator &, int, int, short const *, int);
template void hkFlags<hkbNodeInfo::Flags, signed char>::andWith(signed char);
template void hkArray<hkbNodeChildInfo, hkContainerHeapAllocator>::append(hkbNodeChildInfo const *, int);
template hkbNode *& hkArrayBase<hkbNode *>::back();
template float * hkArrayBase<float>::begin();
template hkbNodeChildInfo * hkArrayBase<hkbNodeChildInfo>::begin();
template hkbGeneratorOutput const ** hkFixedArray<hkbGeneratorOutput const *>::begin();
template void hkArrayBase<hkbNodeInfo *>::clear();
template void hkArrayBase<hkbBehaviorGraph::GlobalTransitionData *>::clear();
template void hkArrayBase<hkbGenerateNodesJob *>::clear();
template void hkArrayBase<hkbGeneratorOutput *>::clear();
template void hkArrayBase<hkbNode *>::clear();
template void hkArrayBase<hkbStateListener *>::clear();
template void hkArrayBase<hkbUtils::NodeBehaviorPair>::clear();
template void hkArrayBase<hkRefVariant>::clear();
template void hkArrayBase<hkbVariableValue>::clear();
template void hkArray<hkbNodeInfo *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbBehaviorGraph::GlobalTransitionData *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbGenerateNodesJob *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbGeneratorOutput *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbNode *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbStateListener *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<void *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbUtils::NodeBehaviorPair, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArray<hkRefVariant, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbVariableValue, hkContainerHeapAllocator>::clearAndDeallocate();
template Dummy * hkPointerMap<hkbNode *, hkbGeneratorOutput *, hkContainerHeapAllocator>::findKey(hkbNode *) const;
template hkResult hkStringMap<int, hkContainerHeapAllocator>::get(char const *, int *) const;
template int hkArrayBase<hkbNodeInfo *>::getCapacity() const;
template int hkArrayBase<hkbBehaviorGraph::GlobalTransitionData *>::getCapacity() const;
template int hkArrayBase<hkbGenerateNodesJob *>::getCapacity() const;
template int hkArrayBase<hkbGeneratorOutput *>::getCapacity() const;
template int hkArrayBase<hkbNode *>::getCapacity() const;
template int hkArrayBase<hkbStateListener *>::getCapacity() const;
template int hkArrayBase<hkbUtils::NodeBehaviorPair>::getCapacity() const;
template int hkArrayBase<hkRefPtr<hkbNodeInternalStateInfo>>::getCapacity() const;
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
template int hkArrayBase<hkbBehaviorGraph::GlobalTransitionData *>::getSize() const;
template int hkArrayBase<hkbGenerateNodesJob *>::getSize() const;
template int hkArrayBase<hkbGeneratorOutput *>::getSize() const;
template int hkArrayBase<hkbNode *>::getSize() const;
template int hkArrayBase<hkbStateListener *>::getSize() const;
template int hkArrayBase<hkbUtils::NodeBehaviorPair>::getSize() const;
template int hkArrayBase<hkRefPtr<hkbNodeInternalStateInfo>>::getSize() const;
template int hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>::getSize() const;
template int hkPointerMap<unsigned short, hkbStateMachine *, hkContainerHeapAllocator>::getSize() const;
template int hkPointerMap<hkbGenerator *, int, hkContainerHeapAllocator>::getSize() const;
template int hkPointerMap<hkbStateListener *, hkbStateListener *, hkContainerHeapAllocator>::getSize() const;
template int hkStringMap<int, hkContainerHeapAllocator>::getSize() const;
template hkArray<int, hkContainerHeapAllocator> * hkPointerMap<int, hkArray<int, hkContainerHeapAllocator> *, hkContainerHeapAllocator>::getValue(Dummy *) const;
template hkbGeneratorOutput * hkPointerMap<hkbNode *, hkbGeneratorOutput *, hkContainerHeapAllocator>::getValue(Dummy *) const;
template hkbStateListener * hkPointerMap<hkbStateListener *, hkbStateListener *, hkContainerHeapAllocator>::getValue(Dummy *) const;
template void * hkPointerMap<void const *, void *, hkContainerHeapAllocator>::getValue(Dummy *) const;
template int hkStringMap<int, hkContainerHeapAllocator>::getValue(Dummy *) const;
template hkbNodeInternalStateInfo const * hkPointerMap<short, hkbNodeInternalStateInfo const *, hkContainerHeapAllocator>::getWithDefault(short, hkbNodeInternalStateInfo const *) const;
template hkbBehaviorGraph * hkPointerMap<hkbBehaviorGraph *, hkbBehaviorGraph *, hkContainerHeapAllocator>::getWithDefault(hkbBehaviorGraph *, hkbBehaviorGraph *) const;
template int hkPointerMap<hkbGenerator *, int, hkContainerHeapAllocator>::getWithDefault(hkbGenerator *, int) const;
template hkbNode * hkPointerMap<hkbNode *, hkbNode *, hkContainerHeapAllocator>::getWithDefault(hkbNode *, hkbNode *) const;
template hkbGeneratorOutput * hkPointerMap<hkbNode *, hkbGeneratorOutput *, hkContainerHeapAllocator>::getWithDefault(hkbNode *, hkbGeneratorOutput *) const;
template hkbStateListener * hkPointerMap<hkbStateListener *, hkbStateListener *, hkContainerHeapAllocator>::getWithDefault(hkbStateListener *, hkbStateListener *) const;
template hkBool hkPointerMap<hkbGenerator *, int, hkContainerHeapAllocator>::hasKey(hkbGenerator *) const;
template int hkArrayBase<hkbBehaviorGraph::GlobalTransitionData *>::indexOf(hkbBehaviorGraph::GlobalTransitionData *const &, int, int) const;
template int hkArrayBase<hkbNode *>::indexOf(hkbNode *const &, int, int) const;
template unsigned int hkLocalPointerMap<short, hkbNodeInternalStateInfo const *, hkContainerHeapAllocator>::insert(short, hkbNodeInternalStateInfo const *);
template unsigned int hkPointerMap<short, hkbNodeInternalStateInfo const *, hkContainerHeapAllocator>::insert(short, hkbNodeInternalStateInfo const *);
template unsigned int hkPointerMap<hkbBehaviorGraph *, hkbBehaviorGraph *, hkContainerHeapAllocator>::insert(hkbBehaviorGraph *, hkbBehaviorGraph *);
template unsigned int hkPointerMap<hkbGenerator *, int, hkContainerHeapAllocator>::insert(hkbGenerator *, int);
template unsigned int hkPointerMap<hkbNode *, hkbNode *, hkContainerHeapAllocator>::insert(hkbNode *, hkbNode *);
template unsigned int hkPointerMap<hkbNode *, hkbGeneratorOutput *, hkContainerHeapAllocator>::insert(hkbNode *, hkbGeneratorOutput *);
template unsigned int hkPointerMap<hkbStateListener *, hkbStateListener *, hkContainerHeapAllocator>::insert(hkbStateListener *, hkbStateListener *);
template hkBool hkPointerMap<int, hkArray<int, hkContainerHeapAllocator> *, hkContainerHeapAllocator>::isValid(Dummy *) const;
template hkBool hkPointerMap<hkbStateListener *, hkbStateListener *, hkContainerHeapAllocator>::isValid(Dummy *) const;
template hkBool hkPointerMap<void const *, void *, hkContainerHeapAllocator>::isValid(Dummy *) const;
template hkBool hkStringMap<int, hkContainerHeapAllocator>::isValid(Dummy *) const;
template void hkFlags<hkbNodeInfo::Flags, signed char>::orWith(signed char);
template void hkArrayBase<hkbNode *>::popBack(int);
template void hkArray<short, hkContainerHeapAllocator>::pushBack(short const &);
template void hkArray<hkbNodeInfo *, hkContainerHeapAllocator>::pushBack(hkbNodeInfo *const &);
template void hkArray<hkbBehaviorGraph::GlobalTransitionData *, hkContainerHeapAllocator>::pushBack(hkbBehaviorGraph::GlobalTransitionData *const &);
template void hkArray<hkbGeneratorOutput *, hkContainerHeapAllocator>::pushBack(hkbGeneratorOutput *const &);
template void hkArray<hkbNode *, hkContainerHeapAllocator>::pushBack(hkbNode *const &);
template void hkArray<hkbStateListener *, hkContainerHeapAllocator>::pushBack(hkbStateListener *const &);
template void hkArray<hkRefPtr<hkbNodeInternalStateInfo>, hkContainerHeapAllocator>::pushBack(hkRefPtr<hkbNodeInternalStateInfo> const &);
template hkResult hkPointerMap<hkbNode *, hkbNode *, hkContainerHeapAllocator>::remove(hkbNode *);
template hkResult hkPointerMap<hkbStateListener *, hkbStateListener *, hkContainerHeapAllocator>::remove(hkbStateListener *);
template void hkArrayBase<hkbBehaviorGraph::GlobalTransitionData *>::removeAt(int);
template void hkArrayBase<hkbGeneratorOutput *>::removeAt(int);
template void hkArrayBase<hkbNode *>::removeAt(int);
template struct Emit<void (hkbGeneratorSyncInfo::ActiveInterval::*)(), &hkbGeneratorSyncInfo::ActiveInterval::reset>;
template void hkRefPtr<hkbReferencedGeneratorSyncInfo>::setAndDontIncrementRefCount(hkbReferencedGeneratorSyncInfo *);
template void hkRefPtr<hkbVariableValueSet>::setAndDontIncrementRefCount(hkbVariableValueSet *);
template struct Emit<void (hkbGeneratorOutput::Track::*)(), &hkbGeneratorOutput::Track::setValid>;
template void hkFlags<hkbNodeInfo::Flags, signed char>::setWithMask(signed char, signed char);
template hkbGeneratorOutput const ** hkPadSpu<hkbGeneratorOutput const **>::val() const;
template hkbNodeInternalStateInfo * hkRefPtr<hkbNodeInternalStateInfo>::val() const;
template hkbVariableValueSet * hkRefPtr<hkbVariableValueSet>::val() const;
template hkBool hkLocalArray<hkbNodeInfo *>::wasReallocated() const;
template hkBool hkLocalArray<hkbGeneratorOutput *>::wasReallocated() const;
template hkBool hkLocalArray<hkbNode *>::wasReallocated() const;
template hkBool hkLocalArray<hkbStateListener *>::wasReallocated() const;

template unsigned __int64 hkPointerMap<unsigned short, hkbStateMachine *, hkContainerHeapAllocator>::StoreCast<unsigned short>(unsigned short);
template unsigned __int64 hkPointerMap<int, hkArray<int, hkContainerHeapAllocator> *, hkContainerHeapAllocator>::StoreCast<int>(int);
template unsigned __int64 hkPointerMap<int, hkArray<int, hkContainerHeapAllocator> *, hkContainerHeapAllocator>::StoreCast<hkArray<int, hkContainerHeapAllocator> *>(hkArray<int, hkContainerHeapAllocator> *);
template unsigned __int64 hkPointerMap<unsigned short, hkbStateMachine *, hkContainerHeapAllocator>::StoreCast<hkbStateMachine *>(hkbStateMachine *);
template hkbGeneratorSyncInfo & hkbBehaviorGraph::accessSyncInfo<1>(hkbGenerator const *);
template void hkArrayUtil::construct<hkbNodeChildInfo>(hkbNodeChildInfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<short>(short *, int, short const *, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkbBehaviorGraph::StateMachineInfo>(hkbBehaviorGraph::StateMachineInfo *, int, hkbBehaviorGraph::StateMachineInfo const &, hkTrait::TraitBool<0>);
template void hkbBehaviorGraph::copySyncInfo<0, 1>(hkbGenerator const *, hkbGenerator const *);
template void hkArrayUtil::destruct<hkbBehaviorGraph::StateMachineInfo>(hkbBehaviorGraph::StateMachineInfo *, int, hkTrait::TraitBool<0>);
template hkbGeneratorSyncInfo const & hkbBehaviorGraph::getSyncInfo<0>(hkbGenerator const *) const;
template hkbBehaviorGraph::StateMachineInfo const * hkAddByteOffsetConst<hkbBehaviorGraph::StateMachineInfo>(hkbBehaviorGraph::StateMachineInfo const *, __int64);
template float * hkAllocateStack<float>(int, char const *);
template void hkDeallocateStack<float>(float *, int);
template hkArray<short, hkContainerHeapAllocator>::hkArray();
template hkArray<int, hkContainerHeapAllocator>::hkArray(int, int const &);
template hkArray<hkbBehaviorGraph::StateMachineInfo, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkbBehaviorGraph::StateMachineInfo>::hkArrayBase();
template hkFixedArray<float>::hkFixedArray();
template hkLocalBuffer<float>::hkLocalBuffer(int, char const *);
template hkMap<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>, hkContainerHeapAllocator>::hkMap(hkMap<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>, hkContainerHeapAllocator>::InternalInitializer);
template hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>>::hkMapBase(hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>>::InternalInitializer);
template hkPadSpu<float *>::hkPadSpu();
template hkPointerMap<unsigned short, hkbStateMachine *, hkContainerHeapAllocator>::hkPointerMap();
template hkPointerMap<int, short, hkContainerHeapAllocator>::hkPointerMap();
template hkPointerMap<int, hkArray<int, hkContainerHeapAllocator> *, hkContainerHeapAllocator>::hkPointerMap();
template hkPointerMap<hkbStateMachine *, int, hkContainerHeapAllocator>::hkPointerMap();
template hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>::hkRefPtr(hkbBehaviorGraph::GlobalTransitionData *);
template hkArray<short, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkbBehaviorGraph::StateMachineInfo, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkbBehaviorGraph::StateMachineInfo>::~hkArrayBase();
template hkLocalBuffer<float>::~hkLocalBuffer();
template hkPointerMap<unsigned short, hkbStateMachine *, hkContainerHeapAllocator>::~hkPointerMap();
template hkPointerMap<int, hkArray<int, hkContainerHeapAllocator> *, hkContainerHeapAllocator>::~hkPointerMap();
template hkPointerMap<hkbStateMachine *, int, hkContainerHeapAllocator>::~hkPointerMap();
template hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>::~hkRefPtr();
template void * hkArrayBase<short>::operator new(unsigned __int64);
template void * hkArrayBase<int>::operator new(unsigned __int64);
template void * hkPointerMap<int, short, hkContainerHeapAllocator>::operator new(unsigned __int64);
template void hkEnum<hkbNodeType, unsigned char>::operator=(hkbNodeType);
template void hkPadSpu<float *>::operator=(float *);
template hkBool hkEnum<hkbStateMachine::StartStateMode, signed char>::operator!=(hkbStateMachine::StartStateMode) const;
template hkbBehaviorGraph::StateMachineInfo & hkArrayBase<hkbBehaviorGraph::StateMachineInfo>::operator[](int);
template float & hkFixedArray<float>::operator[](int);
template struct EmitConversion<hkPadSpu<float *>, float *>;
template struct EmitConversion<hkRefPtr<hkaAnimationBinding const>, hkaAnimationBinding const *>;
template struct EmitConversion<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, hkbBehaviorGraph::GlobalTransitionData *>;
template hkbBehaviorGraph::GlobalTransitionData * hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>::operator->() const;
template unsigned __int64 hkPointerMapCast<unsigned short, unsigned __int64>::StoreCast(unsigned short);
template unsigned __int64 hkPointerMapCast<hkArray<int, hkContainerHeapAllocator> *, unsigned __int64>::StoreCast(hkArray<int, hkContainerHeapAllocator> *);
template unsigned __int64 hkPointerMapCast<hkbGeneratorOutput *, unsigned __int64>::StoreCast(hkbGeneratorOutput *);
template void hkArrayBase<hkbBehaviorGraph::StateMachineInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbBehaviorGraph::StateMachineInfo>::_pushBack(hkMemoryAllocator &, hkbBehaviorGraph::StateMachineInfo const &);
template hkResult hkArrayBase<short>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkbNodeChildInfo>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<int>::_reserveExactly(hkMemoryAllocator &, int);
template void hkArrayBase<hkbNodeChildInfo>::_setSize(hkMemoryAllocator &, int);
template struct Emit<float * (hkbGeneratorOutput::Track::*)(), &hkbGeneratorOutput::Track::accessDataReal>;
template void hkFlags<hkbGeneratorOutput::TrackFlags, signed char>::andWith(signed char);
template unsigned int hkFlags<hkbGeneratorOutput::TrackFlags, signed char>::anyIsSet(signed char) const;
template float * hkFixedArray<float>::begin();
template void hkArrayBase<hkbBehaviorGraph::StateMachineInfo>::clear();
template void hkArray<short, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbBehaviorGraph::StateMachineInfo, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkbBehaviorGraph::StateMachineInfo>::getCapacity() const;
template struct Emit<const hkQsTransformf * (hkbGeneratorOutput::ConstTrack::*)() const, &hkbGeneratorOutput::ConstTrack::getDataQsTransform>;
template int hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>>::getSize() const;
template hkArray<int, hkContainerHeapAllocator> * hkPointerMap<int, hkArray<int, hkContainerHeapAllocator> *, hkContainerHeapAllocator>::getWithDefault(int, hkArray<int, hkContainerHeapAllocator> *) const;
template unsigned int hkPointerMap<unsigned short, hkbStateMachine *, hkContainerHeapAllocator>::insert(unsigned short, hkbStateMachine *);
template unsigned int hkPointerMap<int, short, hkContainerHeapAllocator>::insert(int, short);
template unsigned int hkPointerMap<int, hkArray<int, hkContainerHeapAllocator> *, hkContainerHeapAllocator>::insert(int, hkArray<int, hkContainerHeapAllocator> *);
template unsigned int hkPointerMap<hkbStateMachine *, int, hkContainerHeapAllocator>::insert(hkbStateMachine *, int);
template void hkArray<hkbBehaviorGraph::StateMachineInfo, hkContainerHeapAllocator>::pushBack(hkbBehaviorGraph::StateMachineInfo const &);
template hkResult hkArray<int, hkContainerHeapAllocator>::reserveExactly(int);
template void hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>::setAndDontIncrementRefCount(hkbBehaviorGraph::GlobalTransitionData *);
template void hkRefPtr<hkReferencedObject>::setAndDontIncrementRefCount(hkReferencedObject *);
template void hkArray<hkbNodeChildInfo, hkContainerHeapAllocator>::setSize(int);
template float * hkPadSpu<float *>::val() const;
template hkaAnimationBinding const * hkRefPtr<hkaAnimationBinding const>::val() const;
template hkbBehaviorGraph::GlobalTransitionData * hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>::val() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, hkbBehaviorGraph & a0, const hkbContext & a1, hkbGeneratorOutput & a2, float a3) { ::new (p) hkbBehaviorGraph::GenerateWorkingData(a0, a1, a2, a3); }
void EmitCall2(void *p) { ::new (p) hkbBehaviorGraph::GlobalTransitionData(); }
void EmitCall3(void *p) { ::new (p) hkbStateMachine::ProspectiveTransitionInfo(); }
void EmitCall4(void *p) { ::new (p) hkbStateMachine::TransitionInfoReference(); }
#pragma inline_depth()

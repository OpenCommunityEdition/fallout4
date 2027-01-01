// The inline functions and templates of headers that the original's compiler wrote out for bhkVisualDebugger.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpAllShapeViewer;
#ifdef BETAVERSION
class __declspec(dllexport) hkbCharacterControlCommand;
class __declspec(dllexport) hclClothContext;
class __declspec(dllexport) hkVisualDebugger;
class __declspec(dllexport) hkbBehaviorContext;
class __declspec(dllexport) hkbWorld;
class __declspec(dllexport) hknpProcessContext;
class __declspec(dllexport) hkProcessContext;
class __declspec(dllexport) hknpShapeViewer;
class __declspec(dllexport) hkbFootIkViewer;
#endif

#include "bshavok/bhkconvert.h"
#include "bshavok/hknpallshapeviewer.h"
#ifdef BETAVERSION
#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstset.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkvisualdebugger.local.h"
#include "bsmain/bsnodevisitation.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/behavior/utilities/visualdebugger/hkbskinloader.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/visualize/hkprocess.h"
#include "havok/common/visualize/hkprocesscontext.h"
#include "havok/common/visualize/hkvisualdebugger.h"
#include "havok/physics/physics/extensions/viewers/hknpprocesscontext.h"
#include "havok/physics/physics/extensions/viewers/shape/hknpshapeviewer.h"
#include "havok/source/behavior/behavior/world/hkbworld.h"
#include "havok/source/behavior/utilities/visualdebugger/hkbbehaviorcontext.h"
#include "havok/source/behavior/utilities/visualdebugger/hkbvdbcommands.h"
#include "havok/source/behavior/utilities/visualdebugger/viewer/hkbfootikviewer.h"
#include "havok/source/cloth/cloth/utilities/visualdebugger/hclclothcontext.h"
#include "havok/source/cloth/cloth/world/hclworld.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/monitor/hkmonitorstream.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/visualize/shape/hkdisplaygeometry.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#endif

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

#ifdef BETAVERSION
template unsigned int BSTArray<NiPointer<BSGeometry>, BSTArrayHeapAllocator>::Add<BSGeometry *>(BSGeometry *);
template unsigned int BSTArray<BSTTuple<hknpBodyId, unsigned int>, BSTArrayHeapAllocator>::Add<hknpBodyId, unsigned int>(hknpBodyId, unsigned int);
template unsigned int BSCRC32::CRC<hkMonitorStream *>(hkMonitorStream *const &, unsigned int);
template unsigned int BSCRC32::CRC<hkMonitorStream *>(hkMonitorStream *const &, unsigned int, BSIntToType<8>);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor>(BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned __int64 const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy> *, unsigned int, hkMonitorStream *const &, BSTScatterTableKernel<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>, 8>>::AlwaysMatchFunctor &);
template void BSTArray<NiPointer<BSGeometry>, BSTArrayHeapAllocator>::ConstructItems<BSGeometry *>(unsigned int, unsigned int, BSGeometry *);
template void BSTArray<BSTTuple<hknpBodyId, unsigned int>, BSTArrayHeapAllocator>::ConstructItems<hknpBodyId, unsigned int>(unsigned int, unsigned int, hknpBodyId, unsigned int);
template bool BSTScatterTableKernel<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>, 8>>::GetAt<hkMonitorStream *>(BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy> const *, unsigned int, hkMonitorStream *const &, hkMonitorStream *&) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<NiPointer<NiNode>>(BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned __int64 const &, NiPointer<NiNode> &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>, 8>>::KillTable<void (hkMonitorStream *const &, hkMonitorStream *const &)>(void (&)(hkMonitorStream *const &, hkMonitorStream *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned __int64 const &, NiPointer<NiNode> const &)>(void (&)(unsigned __int64 const &, NiPointer<NiNode> const &), bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy> *, unsigned int, hkMonitorStream *const &, hkMonitorStream *const &, BSTScatterTableKernel<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned __int64 const &, NiPointer<NiNode> const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor>(hkMonitorStream *const &, hkMonitorStream *const &, BSTScatterTableKernel<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(unsigned __int64 const &, NiPointer<NiNode> const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template void hkArrayUtil::destruct<hclClothContextWorldListener *>(hclClothContextWorldListener **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hclWorld *>(hclWorld **, int, hkTrait::TraitBool<1>);
template hkProcessContext ** hkAllocateStack<hkProcessContext *>(int, char const *);
template void hkDeallocateStack<hkProcessContext *>(hkProcessContext **, int);
template BSTArray<BSTTuple<hknpBodyId, unsigned int>, BSTArrayHeapAllocator>::BSTArray();
template BSTDefaultScatterTable<unsigned __int64, NiPointer<NiNode>>::BSTDefaultScatterTable();
template BSTHashMap<unsigned __int64, NiPointer<NiNode>, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned __int64, NiPointer<NiNode>, BSTDefaultScatterTable<unsigned __int64, NiPointer<NiNode>>>>::BSTHashMapBase();
template BSTScatterTable<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTable<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<hkMonitorStream *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<unsigned __int64, NiPointer<NiNode>>::BSTScatterTableDefaultKVStorage(unsigned __int64 const &, NiPointer<NiNode> const &);
template BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>::BSTScatterTableEntry(BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy> *, hkMonitorStream *const &, hkMonitorStream *const &);
template BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage> *, unsigned __int64 const &, NiPointer<NiNode> const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTSet<hkMonitorStream *, ::BSTScatterTableDefaultHashPolicy>::BSTSet();
template BSTSetBase<BSTSetTraits<hkMonitorStream *, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::BSTSetBase();
template BSTSetKeyValuePolicy<hkMonitorStream *, hkMonitorStream *>::BSTSetKeyValuePolicy(hkMonitorStream *const &, hkMonitorStream *const &);
template BSTTuple<hknpBodyId, unsigned int>::BSTTuple(hknpBodyId const &, unsigned int const &);
template NiPointer<BSFrameLocalGeometry>::NiPointer();
template hkArray<hclClothContextWorldListener *, hkContainerHeapAllocator>::hkArray();
template hkArray<hclWorld *, hkContainerHeapAllocator>::hkArray();
template hkArray<char const *, hkContainerHeapAllocator>::hkArray(char const **, int, int);
template hkArrayBase<hclClothContextWorldListener *>::hkArrayBase();
template hkArrayBase<hclWorld *>::hkArrayBase();
template hkArrayBase<char const *>::hkArrayBase(char const **, int, int);
template hkEnum<hkbCharacterControlCommand::CharacterControlCommand, unsigned char>::hkEnum();
template hkInplaceArray<char const *, 6, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkRefPtr<hclClothContext>::hkRefPtr();
template hkRefPtr<hkVisualDebugger>::hkRefPtr();
template hkRefPtr<hkbBehaviorContext>::hkRefPtr();
template hkRefPtr<hkbWorld>::hkRefPtr();
template hkRefPtr<hknpProcessContext>::hkRefPtr();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor::AlwaysMatchExtractValueFunctor(NiPointer<NiNode> *);
template BSTScatterTableBase<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy> const *, unsigned int);
template BSTArray<BSTTuple<hknpBodyId, unsigned int>, BSTArrayHeapAllocator>::~BSTArray();
template BSTDefaultScatterTable<unsigned __int64, NiPointer<NiNode>>::~BSTDefaultScatterTable();
template BSTHashMap<unsigned __int64, NiPointer<NiNode>, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned __int64, NiPointer<NiNode>, BSTDefaultScatterTable<unsigned __int64, NiPointer<NiNode>>>>::~BSTHashMapBase();
template BSTScatterTable<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<hkMonitorStream *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<unsigned __int64, NiPointer<NiNode>>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>::~BSTScatterTableEntry();
template BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTSetBase<BSTSetTraits<hkMonitorStream *, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::~BSTSetBase();
template BSTSetKeyValuePolicy<hkMonitorStream *, hkMonitorStream *>::~BSTSetKeyValuePolicy();
template NiPointer<BSFrameLocalGeometry>::~NiPointer();
template hkArray<hclClothContextWorldListener *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclWorld *, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclClothContextWorldListener *>::~hkArrayBase();
template hkArrayBase<hclWorld *>::~hkArrayBase();
template hkInplaceArray<char const *, 6, hkContainerHeapAllocator>::~hkInplaceArray();
template hkLocalArray<hkProcessContext *>::~hkLocalArray();
template hkRefPtr<hclClothContext>::~hkRefPtr();
template hkRefPtr<hkVisualDebugger>::~hkRefPtr();
template hkRefPtr<hkbBehaviorContext>::~hkRefPtr();
template hkRefPtr<hkbWorld>::~hkRefPtr();
template hkRefPtr<hknpProcessContext>::~hkRefPtr();
template BSTScatterTableBase<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::~ConstIterator();
template NiPointer<BSFrameLocalGeometry> & NiPointer<BSFrameLocalGeometry>::operator=(BSFrameLocalGeometry *);
template void hkEnum<hkbCharacterControlCommand::CharacterControlCommand, unsigned char>::operator=(hkbCharacterControlCommand::CharacterControlCommand);
template void hkRefPtr<hclClothContext>::operator=(hclClothContext *);
template void hkRefPtr<hkVisualDebugger>::operator=(hkVisualDebugger *);
template void hkRefPtr<hkbBehaviorContext>::operator=(hkbBehaviorContext *);
template void hkRefPtr<hkbWorld>::operator=(hkbWorld *);
template void hkRefPtr<hknpProcessContext>::operator=(hknpProcessContext *);
template void BSTScatterTableKernel<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>, 8>>::NoOpPreviousValueFunctor::operator=(hkMonitorStream *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(NiPointer<NiNode> const &);
template bool NiPointer<BSFrameLocalGeometry>::operator!=(BSFrameLocalGeometry *) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator const &) const;
template BSTTuple<hknpBodyId, unsigned int> & BSTArray<BSTTuple<hknpBodyId, unsigned int>, BSTArrayHeapAllocator>::operator[](unsigned int);
template hclWorld *& hkArrayBase<hclWorld *>::operator[](int);
template struct EmitConversion<NiPointer<BSFrameLocalGeometry>, BSFrameLocalGeometry *>;
template struct EmitConversion<hkRefPtr<hclClothContext>, hclClothContext *>;
template struct EmitConversion<hkRefPtr<hkVisualDebugger>, hkVisualDebugger *>;
template struct EmitConversion<hkRefPtr<hkbBehaviorContext>, hkbBehaviorContext *>;
template struct EmitConversion<hkRefPtr<hkbWorld>, hkbWorld *>;
template struct EmitConversion<hkRefPtr<hknpProcessContext>, hknpProcessContext *>;
template BSFrameLocalGeometry * NiPointer<BSFrameLocalGeometry>::operator->() const;
template hclClothContext * hkRefPtr<hclClothContext>::operator->() const;
template hkVisualDebugger * hkRefPtr<hkVisualDebugger>::operator->() const;
template hkbBehaviorContext * hkRefPtr<hkbBehaviorContext>::operator->() const;
template hkbWorld * hkRefPtr<hkbWorld>::operator->() const;
template hknpProcessContext * hkRefPtr<hknpProcessContext>::operator->() const;
template BSTScatterTableBase<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator::operator++();
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor::operator()(unsigned __int64 const &, NiPointer<NiNode> const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>, 8>>::AlwaysMatchFunctor::operator()(hkMonitorStream *const &, hkMonitorStream *const &) const;
template bool BSTSetBase<BSTSetTraits<hkMonitorStream *, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::AddElement(hkMonitorStream *const &);
template unsigned int BSTArray<BSTTuple<hknpBodyId, unsigned int>, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableBase<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>, 8>>::BeginImpl() const;
template void BSTArray<BSTTuple<hknpBodyId, unsigned int>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>, 8>>::ConstructEntry(BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy> *, hkMonitorStream *const &, hkMonitorStream *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage> *, unsigned __int64 const &, NiPointer<NiNode> const &);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>::Deallocate(BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>, 8>>::DestructEntry(BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSTTuple<hknpBodyId, unsigned int>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>, 8>>::EndImpl() const;
template bool BSTHashMapBase<BSTHashMapTraits<unsigned __int64, NiPointer<NiNode>, BSTDefaultScatterTable<unsigned __int64, NiPointer<NiNode>>>>::GetAt(unsigned __int64 const &, NiPointer<NiNode> &) const;
template BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy> const * BSTScatterTableKernel<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>, 8>>::GetAt(BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy> const *, unsigned int, hkMonitorStream *const &) const;
template BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned __int64 const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>, 8>>::GetAtImpl(hkMonitorStream *const &, hkMonitorStream *&) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(unsigned __int64 const &, NiPointer<NiNode> &) const;
template bool BSTSetBase<BSTSetTraits<hkMonitorStream *, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::GetIsElement(hkMonitorStream *const &) const;
template BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>, 8>>::GetNewEntry(BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy> *);
template BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>, 8>>::GetOccupied(BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy> *, BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy> const *);
template unsigned int BSTScatterTableDefaultHashPolicy<hkMonitorStream *>::Hash(hkMonitorStream *const &) const;
template BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>, 8>>::HashToEntry(BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy> *, unsigned int);
template BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy> const * BSTScatterTableKernel<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>, 8>>::HashToEntry(BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy> const *, unsigned int) const;
template BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>, 8>>::InitializeTable(BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>, 8>>::NoOpFunctor(hkMonitorStream *const &, hkMonitorStream *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned __int64 const &, NiPointer<NiNode> const &);
template unsigned __int64 const & BSTScatterTableDefaultKVStorage<unsigned __int64, NiPointer<NiNode>>::QKey() const;
template hkMonitorStream *const & BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>::QKey() const;
template unsigned __int64 const & BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template hkMonitorStream *const & BSTSetKeyValuePolicy<hkMonitorStream *, hkMonitorStream *>::QKey() const;
template BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template NiPointer<NiNode> const & BSTScatterTableDefaultKVStorage<unsigned __int64, NiPointer<NiNode>>::QValue() const;
template hkMonitorStream *const & BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>::QValue() const;
template NiPointer<NiNode> const & BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template hkMonitorStream *const & BSTSetKeyValuePolicy<hkMonitorStream *, hkMonitorStream *>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void NiPointer<BSFrameLocalGeometry>::Release(BSFrameLocalGeometry *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>, 8>>::Remove(BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy> *, unsigned int, hkMonitorStream *const &);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned __int64, NiPointer<NiNode>, BSTDefaultScatterTable<unsigned __int64, NiPointer<NiNode>>>>::RemoveAt(unsigned __int64 const &, NiPointer<NiNode> &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveAt(BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned __int64 const &, NiPointer<NiNode> &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveAtImpl(unsigned __int64 const &, NiPointer<NiNode> &);
template bool BSTSetBase<BSTSetTraits<hkMonitorStream *, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator>>::RemoveElement(hkMonitorStream *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>, 8>>::RemoveImpl(hkMonitorStream *const &);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned __int64, NiPointer<NiNode>, BSTDefaultScatterTable<unsigned __int64, NiPointer<NiNode>>>>::SetAt(unsigned __int64 const &, NiPointer<NiNode> const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>, 8>>::SetAt(BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy> *, unsigned int, BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>, 8>>::SetAtImpl(hkMonitorStream *const &, hkMonitorStream *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(unsigned __int64 const &, NiPointer<NiNode> const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<unsigned __int64, NiPointer<NiNode>>::SetValue(NiPointer<NiNode> const &);
template void BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, ::BSTSetKeyValuePolicy>::SetValue(hkMonitorStream *const &);
template void BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, ::BSTScatterTableDefaultKVStorage>::SetValue(NiPointer<NiNode> const &);
template void BSTSetKeyValuePolicy<hkMonitorStream *, hkMonitorStream *>::SetValue(hkMonitorStream *const &);
template void hkArrayBase<hclClothContextWorldListener *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclWorld *>::_clearAndDeallocate(hkMemoryAllocator &);
template hkDisplayGeometry *const * hkArrayBase<hkDisplayGeometry *>::begin() const;
template hkProcess ** hkArrayBase<hkProcess *>::begin();
template void hkArrayBase<hclClothContextWorldListener *>::clear();
template void hkArrayBase<hclWorld *>::clear();
template void hkArray<hclClothContextWorldListener *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclWorld *, hkContainerHeapAllocator>::clearAndDeallocate();
template hkDisplayGeometry *const * hkArrayBase<hkDisplayGeometry *>::end() const;
template hkProcess ** hkArrayBase<hkProcess *>::end();
template int hkArrayBase<hclClothContextWorldListener *>::getCapacity() const;
template int hkArrayBase<hclWorld *>::getCapacity() const;
template int hkArrayBase<hclWorld *>::getSize() const;
template int hkArrayBase<hkProcess *>::indexOf(hkProcess *const &, int, int) const;
template int hkArrayBase<char const *>::indexOf(char const *const &, int, int) const;
template void hkRefPtr<hclClothContext>::setAndDontIncrementRefCount(hclClothContext *);
template void hkRefPtr<hkVisualDebugger>::setAndDontIncrementRefCount(hkVisualDebugger *);
template void hkRefPtr<hkbBehaviorContext>::setAndDontIncrementRefCount(hkbBehaviorContext *);
template void hkRefPtr<hkbWorld>::setAndDontIncrementRefCount(hkbWorld *);
template void hkRefPtr<hknpProcessContext>::setAndDontIncrementRefCount(hknpProcessContext *);
template hclClothContext * hkRefPtr<hclClothContext>::val() const;
template hkVisualDebugger * hkRefPtr<hkVisualDebugger>::val() const;
template hkbBehaviorContext * hkRefPtr<hkbBehaviorContext>::val() const;
template hkbWorld * hkRefPtr<hkbWorld>::val() const;
template hknpProcessContext * hkRefPtr<hknpProcessContext>::val() const;
template hkBool hkLocalArray<hkProcessContext *>::wasReallocated() const;
#endif

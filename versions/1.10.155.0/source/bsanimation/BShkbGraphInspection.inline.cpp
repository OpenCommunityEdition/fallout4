// The inline functions and templates of headers that the original's compiler wrote out for BShkbGraphInspection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbStateMachine;
class __declspec(dllexport) hkbModifierGenerator;
class __declspec(dllexport) hkbBehaviorGraph;
class __declspec(dllexport) hkbBlenderGenerator;
class __declspec(dllexport) hkbBlenderGeneratorChild;

#include "bsanimation/bshkbgraphinspection.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstbtree.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscrapset.h"
#include "havok/behavior/behavior/generator/blender/hkbblendergenerator.h"
#include "havok/behavior/behavior/generator/blender/hkbblendergeneratorchild.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/generator/blender/layer/hkblayer.h"
#include "havok/source/behavior/behavior/generator/blender/layer/hkblayergenerator.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/generator/modifier/hkbmodifiergenerator.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/behavior/statemachine/hkbstatemachine.h"
#include "havok/source/behavior/behavior/variables/hkbvariableinfo.h"
#include "havok/source/behavior/custom/generator/bsboneswitch/bsboneswitchgeneratorbonedata.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

template BSScrapArray<BShkbUtils::StateRecursionData>::BSScrapArray(unsigned int);
template BSTArray<BShkbUtils::StateRecursionData, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTBTree<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTree(unsigned int);
template BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTreePolicy(unsigned int);
template BSTHashMapBase<BSTHashMapTraits<hkbNode *, hkbNode *, BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::BSTHashMapBase(unsigned int);
template BSTScrapSet<hkbNode *>::BSTScrapSet(unsigned int);
template BSTArray<BShkbUtils::StateRecursionData, BSScrapArrayAllocator>::~BSTArray<BShkbUtils::StateRecursionData, BSScrapArrayAllocator>();
template hkBool hkEnum<hkbStateMachine::StartStateMode, signed char>::operator!=(hkbStateMachine::StartStateMode) const;
template BShkbUtils::StateRecursionData & BSTArray<BShkbUtils::StateRecursionData, BSScrapArrayAllocator>::operator[](unsigned int);
template BSBoneSwitchGeneratorBoneData *& hkArrayBase<BSBoneSwitchGeneratorBoneData *>::operator[](int);
template hkbBlenderGeneratorChild *const & hkArrayBase<hkbBlenderGeneratorChild *>::operator[](int) const;
template hkbGenerator *& hkArrayBase<hkbGenerator *>::operator[](int);
template hkbLayer *& hkArrayBase<hkbLayer *>::operator[](int);
template hkbLayerGenerator::LayerInternalState & hkArrayBase<hkbLayerGenerator::LayerInternalState>::operator[](int);
template hkRefPtr<hkbModifier>::operator hkbModifier *() const;
template void BSTArray<BShkbUtils::StateRecursionData, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BShkbUtils::StateRecursionData, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<BShkbUtils::StateRecursionData, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template unsigned int BSTArray<BShkbUtils::StateRecursionData, BSScrapArrayAllocator>::QAllocSize() const;
template int const * hkArrayBase<int>::begin() const;
template int hkArrayBase<BSBoneSwitchGeneratorBoneData *>::getSize() const;
template int hkArrayBase<hkbBlenderGeneratorChild *>::getSize() const;
template int hkArrayBase<hkbGenerator *>::getSize() const;
template int hkArrayBase<hkbLayer *>::getSize() const;
template int hkArrayBase<hkbLayerGenerator::LayerInternalState>::getSize() const;
template int hkArrayBase<hkbVariableInfo>::getSize() const;
template hkBool hkArrayBase<hkbVariableInfo>::isEmpty() const;
template hkResult hkArray<int, hkContainerHeapAllocator>::reserve(int);
template hkbModifier * hkRefPtr<hkbModifier>::val() const;

// The inline functions and templates of headers that the original's compiler wrote out for BShkbGraphInspection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbBlendingTransitionEffect;
class __declspec(dllexport) hkbBehaviorGraph;
class __declspec(dllexport) hkbStateMachine;
class __declspec(dllexport) hkbModifierGenerator;
class __declspec(dllexport) hkbLayerGenerator;
class __declspec(dllexport) hkbBlenderGenerator;
class __declspec(dllexport) hkbBlenderGeneratorChild;
class __declspec(dllexport) hkbNode;
#ifdef BETAVERSION
namespace BShkbUtils { struct __declspec(dllexport) StateRecursionData; }
#endif

#include "bsanimation/bshkbgraphinspection.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstbtree.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscrapset.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "havok/behavior/behavior/generator/blender/hkbblendergenerator.h"
#include "havok/behavior/behavior/generator/blender/hkbblendergeneratorchild.h"
#include "havok/behavior/behavior/transitioneffect/blending/hkbblendingtransitioneffect.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/generator/blender/hkbblendergenerator.h"
#include "havok/source/behavior/behavior/generator/blender/hkbblendergeneratorchild.h"
#include "havok/source/behavior/behavior/generator/blender/layer/hkblayer.h"
#include "havok/source/behavior/behavior/generator/blender/layer/hkblayergenerator.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/generator/modifier/hkbmodifiergenerator.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/behavior/statemachine/hkbstatemachine.h"
#include "havok/source/behavior/behavior/transitioneffect/blending/hkbblendingtransitioneffect.h"
#include "havok/source/behavior/behavior/utils/hkbblendcurveutils.h"
#include "havok/source/behavior/behavior/variables/hkbvariableinfo.h"
#include "havok/source/behavior/custom/generator/bsboneswitch/bsboneswitchgeneratorbonedata.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template void AllocateSufficient<BShkbUtils::StateRecursionData, BSScrapArrayAllocator>(BSTArray<BShkbUtils::StateRecursionData, BSScrapArrayAllocator> &, unsigned int);
template BSScrapArray<BShkbUtils::StateRecursionData>::BSScrapArray(unsigned int);
template BSTArray<BShkbUtils::StateRecursionData, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTBTree<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTree(unsigned int);
template BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTreePolicy(unsigned int);
template BSTHashMapBase<BSTHashMapTraits<hkbNode *, hkbNode *, BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::BSTHashMapBase(unsigned int);
template BSTScrapSet<hkbNode *>::BSTScrapSet(unsigned int);
template BSTArray<BShkbUtils::StateRecursionData, BSScrapArrayAllocator>::~BSTArray();
template hkBool hkEnum<hkbStateMachine::StartStateMode, signed char>::operator!=(hkbStateMachine::StartStateMode) const;
template BShkbUtils::StateRecursionData & BSTArray<BShkbUtils::StateRecursionData, BSScrapArrayAllocator>::operator[](unsigned int);
template BSBoneSwitchGeneratorBoneData *& hkArrayBase<BSBoneSwitchGeneratorBoneData *>::operator[](int);
template hkbBlenderGeneratorChild *const & hkArrayBase<hkbBlenderGeneratorChild *>::operator[](int) const;
template hkbGenerator *& hkArrayBase<hkbGenerator *>::operator[](int);
template hkbLayer *& hkArrayBase<hkbLayer *>::operator[](int);
template hkbLayerGenerator::LayerInternalState & hkArrayBase<hkbLayerGenerator::LayerInternalState>::operator[](int);
template struct EmitConversion<hkEnum<hkbBlendCurveUtils::BlendCurve, signed char>, hkbBlendCurveUtils::BlendCurve>;
template struct EmitConversion<hkRefPtr<hkbModifier>, hkbModifier *>;
template void BSTArray<BShkbUtils::StateRecursionData, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BShkbUtils::StateRecursionData, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<BShkbUtils::StateRecursionData, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template unsigned int BSTArray<BShkbUtils::StateRecursionData, BSScrapArrayAllocator>::QAllocSize() const;
template int const * hkArrayBase<int>::begin() const;
template unsigned short hkFlags<hkbBlendingTransitionEffect::FlagBits, unsigned short>::get() const;
template int hkArrayBase<BSBoneSwitchGeneratorBoneData *>::getSize() const;
template int hkArrayBase<hkbBlenderGeneratorChild *>::getSize() const;
template int hkArrayBase<hkbGenerator *>::getSize() const;
template int hkArrayBase<hkbLayer *>::getSize() const;
template int hkArrayBase<hkbLayerGenerator::LayerInternalState>::getSize() const;
template int hkArrayBase<hkbVariableInfo>::getSize() const;
template hkBool hkArrayBase<hkbVariableInfo>::isEmpty() const;
template hkResult hkArray<int, hkContainerHeapAllocator>::reserve(int);
template hkbModifier * hkRefPtr<hkbModifier>::val() const;

#ifdef BETAVERSION
template unsigned int BSTArray<BShkbUtils::StateRecursionData, BSScrapArrayAllocator>::Add<hkbGenerator *, hkbBehaviorGraph *, int, unsigned short>(hkbGenerator *, hkbBehaviorGraph *, int, unsigned short);
template void BSTArray<BShkbUtils::StateRecursionData, BSScrapArrayAllocator>::ConstructItems<hkbGenerator *, hkbBehaviorGraph *, int, unsigned short>(unsigned int, unsigned int, hkbGenerator *, hkbBehaviorGraph *, int, unsigned short);
template bool BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntry<BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *&, hkbNode *const &, hkbNode *const &, BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntryAtRoot<BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(hkbNode *const &, hkbNode *const &, BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtIfNotPresentImpl<BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(hkbNode *const &, hkbNode *const &, BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::PreviousValueInvokedDetect(BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template BSTScrapSet<hkbNode *>::Entry::Entry(BSTScrapSet<hkbNode *>::Entry const &);
template BSTScrapSet<hkbNode *>::Entry::Entry();
template BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::EntryAccum();
template BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::~EntryAccum();
template BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor> const & BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::operator=(hkbNode *const &);
template BSTScrapSet<hkbNode *>::Entry const & BSTScrapSet<hkbNode *>::Entry::operator=(BSTScrapSet<hkbNode *>::Entry const &);
template BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const & BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::operator=(BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator=(hkbNode *const &);
template bool BSTScrapSet<hkbNode *>::AddElementUnique(hkbNode *const &);
template unsigned int BSTArray<BShkbUtils::StateRecursionData, BSScrapArrayAllocator>::AddUninitialized();
template void BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::AdoptNodeEntry(BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int);
template void BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::MoveToNode(BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
template BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NewNode();
template BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QRightEntryNode(unsigned int) const;
template void BSTScrapSet<hkbNode *>::Entry::Set(hkbNode *const &, hkbNode *const &);
template bool BSTArray<BShkbUtils::StateRecursionData, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<hkbNode *, hkbNode *, BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::SetAtIfNotPresent(hkbNode *const &, hkbNode *const &);
template void BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetFromAccum(unsigned int, BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetRightEntryNode(unsigned int, BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template void BSTScrapSet<hkbNode *>::Entry::SetValue(hkbNode *const &);
template void BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ShiftRight(BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
#endif

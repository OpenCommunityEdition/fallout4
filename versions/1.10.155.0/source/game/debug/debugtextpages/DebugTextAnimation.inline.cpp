// The inline functions and templates of headers that the original's compiler wrote out for DebugTextAnimation.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
namespace BSAnimGraphVisit { class __declspec(dllexport) BShkbVisitor; }
class __declspec(dllexport) IMovementQueryState;
class __declspec(dllexport) hkbStateMachine;
#endif

#ifdef BETAVERSION
#include <functional>
#include <xmemory0>
#include <xtr1common>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bsanimationgraphdata.h"
#include "bsanimation/bsanimationgraphvisitation.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bsttuple.h"
#include "bspathfinding/imovementquerystate.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/statemachine/hkbstatemachine.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "shared/animation/bgsbehaviorrootdata.h"
#endif

#ifdef BETAVERSION
template unsigned int Find<BGSBehaviorRootData, ArrayEqualFunctor<BGSBehaviorRootData, BGSBehaviorRootData>, BSScrapArrayAllocator, BGSBehaviorRootData>(BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator> const &, BGSBehaviorRootData const &, unsigned int, ArrayEqualFunctor<BGSBehaviorRootData, BGSBehaviorRootData> const &);
template BSContainer::ForEachResult BSTArray<BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach<std::function<BSContainer::ForEachResult (BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>)>>(std::function<BSContainer::ForEachResult (BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>)> const &) const;
template bool IsInArray<BGSBehaviorRootData, ArrayEqualFunctor<BGSBehaviorRootData, BGSBehaviorRootData>, BSScrapArrayAllocator, BGSBehaviorRootData>(BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator> const &, BGSBehaviorRootData const &, ArrayEqualFunctor<BGSBehaviorRootData, BGSBehaviorRootData> const &);
template bool IsInArray<BGSBehaviorRootData, BSScrapArrayAllocator, BGSBehaviorRootData>(BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator> const &, BGSBehaviorRootData const &);
template bool IsInObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, BSFixedString, 32>(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> const &, BSFixedString const &);
template BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount> && std::forward<BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>>(BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount> &);
template BSScrapArray<BSTTuple<BSFixedString, float>>::BSScrapArray<BSTTuple<BSFixedString, float>>();
template BSTArray<BSTTuple<BSFixedString, float>, BSScrapArrayAllocator>::BSTArray<BSTTuple<BSFixedString, float>, BSScrapArrayAllocator>();
template std::allocator<std::_Func_class<BSContainer::ForEachResult, BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::allocator(std::allocator<std::_Func_class<BSContainer::ForEachResult, BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>> const &);
template std::allocator<std::_Func_class<BSContainer::ForEachResult, BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::allocator<std::_Func_class<BSContainer::ForEachResult, BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>();
template BSTArray<BSTTuple<BSFixedString, float>, BSScrapArrayAllocator>::~BSTArray<BSTTuple<BSFixedString, float>, BSScrapArrayAllocator>();
template BSTTuple<BSFixedString, float>::~BSTTuple<BSFixedString, float>();
template std::_Func_base<BSContainer::ForEachResult, BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_base<BSContainer::ForEachResult, BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>();
template std::_Func_class<BSContainer::ForEachResult, BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_class<BSContainer::ForEachResult, BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>();
template std::function<BSContainer::ForEachResult (BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>)>::~function<BSContainer::ForEachResult (BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>)>();
template BSTTuple<BSFixedString, float> & BSTArray<BSTTuple<BSFixedString, float>, BSScrapArrayAllocator>::operator[](unsigned int);
template hkbStateMachine::ActiveTransitionInfo const & hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::operator[](int) const;
template hkbEventProperty & hkArrayBase<hkbEventProperty>::operator[](int);
template hkbStateMachine::EventPropertyArray * hkRefPtr<hkbStateMachine::EventPropertyArray>::operator->() const;
template AnimationGraphData::WeightedClipData * BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>::Iterator::operator->();
template BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount> const & BSTArrayConstIterator<BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>>::operator*() const;
template BSTArrayConstIterator<BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>> & BSTArrayConstIterator<BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>>::operator++();
template bool ArrayEqualFunctor<BGSBehaviorRootData, BGSBehaviorRootData>::operator()(BGSBehaviorRootData const &, BGSBehaviorRootData const &) const;
template BSContainer::ForEachResult std::_Func_class<BSContainer::ForEachResult, BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::operator()(BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>) const;
template void BSTArray<BSTTuple<BSFixedString, float>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTTuple<BSFixedString, float>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTArray<BSFixedString, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<BSFixedString>);
template void BSTArray<BSFixedString, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<BSFixedString> BSTArray<BSFixedString, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSFixedString>);
template BSTArrayIterator<BSFixedString> BSTArray<BSFixedString, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<BSFixedString>);
template void BSTArray<BSFixedString, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool std::_Func_class<BSContainer::ForEachResult, BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Local() const;
template void std::_Func_class<BSContainer::ForEachResult, BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Set(std::_Func_base<BSContainer::ForEachResult, BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> *);
template void std::_Func_class<BSContainer::ForEachResult, BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Tidy();
template BSTArrayConstIterator<BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::end() const;
template int hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::getSize() const;
template int hkArrayBase<hkbEventProperty>::getSize() const;
template hkbStateMachine::EventPropertyArray * hkRefPtr<hkbStateMachine::EventPropertyArray>::val() const;
#endif

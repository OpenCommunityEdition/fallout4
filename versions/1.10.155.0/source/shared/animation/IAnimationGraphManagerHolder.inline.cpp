// The inline functions and templates of headers that the original's compiler wrote out for IAnimationGraphManagerHolder.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace AnimationSystemUtils { struct __declspec(dllexport) GetNameFunctor; }
class __declspec(dllexport) BShkbAnimationGraph;

#include "bsanimation/bsanimationgraphchannel.h"
#include "bsanimation/bsanimationgraphmanager.h"
#include "bsanimation/bshkbanimationgraph.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstobjectarena.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "shared/animation/animationsystemutils.h"
#include "shared/animation/ianimationgraphmanagerholder.h"
#include "shared/animation/ianimationgraphmanagerholder.local.h"

template bool BSTSmartPointer<BSAnimationGraphManager, ::BSTSmartPointerIntrusiveRefCount>::operator==<BSAnimationGraphManager, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BSAnimationGraphManager, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template bool BSTSmartPointer<BSAnimationGraphManager, ::BSTSmartPointerIntrusiveRefCount>::operator!=<BSAnimationGraphManager, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BSAnimationGraphManager, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template void BSAnimationGraphManager::ForEachAnimationGraph<AnimationSystemUtils::SetGraphVariableFunctor<int>>(AnimationSystemUtils::SetGraphVariableFunctor<int> &);
template void BSAnimationGraphManager::ForEachAnimationGraph<AnimationSystemUtils::SetGraphVariableFunctor<float>>(AnimationSystemUtils::SetGraphVariableFunctor<float> &);
template void BSAnimationGraphManager::ForEachAnimationGraph<AnimationSystemUtils::SetGraphVariableFunctor<NiPoint3>>(AnimationSystemUtils::SetGraphVariableFunctor<NiPoint3> &);
template void BSAnimationGraphManager::ForEachAnimationGraph<AnimationSystemUtils::SetGraphVariableFunctor<NiQuaternion>>(AnimationSystemUtils::SetGraphVariableFunctor<NiQuaternion> &);
template void BSAnimationGraphManager::ForEachAnimationGraph<AnimationSystemUtils::SetGraphVariableFunctor<bool>>(AnimationSystemUtils::SetGraphVariableFunctor<bool> &);
template bool BShkbAnimationGraph::GetVariable<int>(BSFixedString const &, int &) const;
template bool BShkbAnimationGraph::GetVariable<float>(BSFixedString const &, float &) const;
template bool BShkbAnimationGraph::GetVariable<NiPoint3>(BSFixedString const &, NiPoint3 &) const;
template bool BShkbAnimationGraph::GetVariable<bool>(BSFixedString const &, bool &) const;
template bool BShkbAnimationGraph::SetVariable<NiQuaternion>(BSFixedString const &, NiQuaternion const &);
template void BSAnimationGraphManager::VisitActiveGraph<AnimationSystemUtils::GetNameFunctor>(AnimationSystemUtils::GetNameFunctor const &) const;
template NiAVObject *&& std::move<NiAVObject *&>(NiAVObject *&);
template BSScrapArray<NiAVObject *>::BSScrapArray(unsigned int);
template BSScrapArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>>::BSScrapArray(unsigned int);
template BSTArray<NiAVObject *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTSmartPointer<BSAnimationGraphManager, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSAnimationGraphManager *);
template BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template AnimationSystemUtils::SetGraphVariableFunctor<int>::SetGraphVariableFunctor(BSFixedString const &, int const &);
template AnimationSystemUtils::SetGraphVariableFunctor<float>::SetGraphVariableFunctor(BSFixedString const &, float const &);
template AnimationSystemUtils::SetGraphVariableFunctor<NiPoint3>::SetGraphVariableFunctor(BSFixedString const &, NiPoint3 const &);
template AnimationSystemUtils::SetGraphVariableFunctor<NiQuaternion>::SetGraphVariableFunctor(BSFixedString const &, NiQuaternion const &);
template AnimationSystemUtils::SetGraphVariableFunctor<bool>::SetGraphVariableFunctor(BSFixedString const &, bool const &);
template BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::~BSTArray();
template BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSStaticStringT<260> const & BSTArray<BSStaticStringT<260>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSContainer::ForEachResult AnimationSystemUtils::SetGraphVariableFunctor<int>::operator()(BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount> &);
template BSContainer::ForEachResult AnimationSystemUtils::SetGraphVariableFunctor<float>::operator()(BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount> &);
template BSContainer::ForEachResult AnimationSystemUtils::SetGraphVariableFunctor<NiPoint3>::operator()(BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount> &);
template BSContainer::ForEachResult AnimationSystemUtils::SetGraphVariableFunctor<NiQuaternion>::operator()(BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount> &);
template BSContainer::ForEachResult AnimationSystemUtils::SetGraphVariableFunctor<bool>::operator()(BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount> &);
template unsigned int BSTArray<NiAVObject *, BSScrapArrayAllocator>::Add(NiAVObject *&&);
template unsigned int BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Add(BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::Clear(bool);
template void BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<NiAVObject *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template char const * BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template bool BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template unsigned int BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template void BSTSmartPointerIntrusiveRefCount<BSAnimationGraphChannel>::Release(BSAnimationGraphChannel *);
template void BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void * BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Reserve();

// The inline functions and templates of headers that the original's compiler wrote out for MagicItem.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) MagicItemFindFunctor;
class __declspec(dllexport) MagicItemFindKeywordFunctor;
class __declspec(dllexport) MagicItemTraversalFunctor;
namespace BSModelDB { class __declspec(dllexport) QueuedHandles; }
namespace TESModelDB { class __declspec(dllexport) TESQueuedHandles; }
class __declspec(dllexport) ActorValueInfo;
class __declspec(dllexport) IOTask;
class __declspec(dllexport) MagicItem;
class __declspec(dllexport) EffectItem;
class __declspec(dllexport) EffectSetting;

#include <new>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/iomanager.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/nibslodnodeenums.h"
#include "bsmain/queuedfiles.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsresource/bsresourceutil.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actorvalue.h"
#include "shared/animation/animationsystemfileloadutils.h"
#include "shared/fileio/tesmodeldb.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/effectsetting.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicitem.local.h"
#include "shared/magic/magicitemfindfunctor.h"
#include "shared/magic/magicitemfindkeywordfunctor.h"
#include "shared/magic/magicitemtraversalfunctor.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles>::BSAutoQueuedResourceCollection(QueuedMagicItem *);
template BSTSmartPointer<AnimationSystemUtils::TESModelAndAnimationHandles, ::BSTSmartPointerGamebryoRefCount>::BSTSmartPointer(QueuedMagicItem *);
template void BSTArray<EffectItem *, BSTArrayHeapAllocator>::ConstructItems<EffectItem *const &>(unsigned int, unsigned int, EffectItem *const &);
template BSContainer::ForEachResult BSTArray<EffectItem *, BSTArrayHeapAllocator>::ForEach<MagicItemTraversalFunctor>(MagicItemTraversalFunctor &) const;
template bool BSResource::QBusy<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>>(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>> const &);
template BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::BSQueuedResourceCollection(IO_TASK_PRIORITY, QueuedFile *, bool);
template BSTArray<EffectItem *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::HandleEntry, BSTSmallArrayHeapAllocator<48>>::BSTArray();
template BSTArrayConstIterator<EffectItem *>::BSTArrayConstIterator(EffectItem *const *);
template BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::HandleEntry, 2>::BSTSmallArray();
template BSTSmallArrayHeapAllocator<48>::BSTSmallArrayHeapAllocator();
template BSTSmartPointer<QueuedFile, ::BSTSmartPointerGamebryoRefCount>::BSTSmartPointer();
template BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles>::~BSAutoQueuedResourceCollection();
template BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::~BSQueuedResourceCollection();
template BSTArray<EffectItem *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::HandleEntry, BSTSmallArrayHeapAllocator<48>>::~BSTArray();
template BSTArrayConstIterator<EffectItem *>::~BSTArrayConstIterator();
template BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::HandleEntry, 2>::~BSTSmallArray();
template BSTSmartPointer<QueuedFile, ::BSTSmartPointerGamebryoRefCount>::~BSTSmartPointer();
template BSTSmartPointer<AnimationSystemUtils::TESModelAndAnimationHandles, ::BSTSmartPointerGamebryoRefCount>::~BSTSmartPointer();
template BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::HandleEntry::~HandleEntry();
template BSTSmartPointer<QueuedFile, ::BSTSmartPointerGamebryoRefCount> const & BSTSmartPointer<QueuedFile, ::BSTSmartPointerGamebryoRefCount>::operator=(QueuedFile *);
template BSTSmartPointer<AnimationSystemUtils::TESModelAndAnimationHandles, ::BSTSmartPointerGamebryoRefCount> const & BSTSmartPointer<AnimationSystemUtils::TESModelAndAnimationHandles, ::BSTSmartPointerGamebryoRefCount>::operator=(AnimationSystemUtils::TESModelAndAnimationHandles *);
template bool BSTSmartPointer<QueuedFile, ::BSTSmartPointerGamebryoRefCount>::operator!() const;
template bool BSTSmartPointer<AnimationSystemUtils::TESModelAndAnimationHandles, ::BSTSmartPointerGamebryoRefCount>::operator!() const;
template bool BSTArrayConstIterator<EffectItem *>::operator!=(BSTArrayConstIterator<EffectItem *> const &) const;
template EffectItem *& BSTArray<EffectItem *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::HandleEntry & BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::HandleEntry, BSTSmallArrayHeapAllocator<48>>::operator[](unsigned int);
template BSTSmartPointer<AnimationSystemUtils::TESModelAndAnimationHandles, ::BSTSmartPointerGamebryoRefCount> const & BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles>::operator->();
template QueuedFile * BSTSmartPointer<QueuedFile, ::BSTSmartPointerGamebryoRefCount>::operator->() const;
template AnimationSystemUtils::TESModelAndAnimationHandles * BSTSmartPointer<AnimationSystemUtils::TESModelAndAnimationHandles, ::BSTSmartPointerGamebryoRefCount>::operator->() const;
template BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs> * BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>>::operator->() const;
template EffectItem *const & BSTArrayConstIterator<EffectItem *>::operator*() const;
template BSTArrayConstIterator<EffectItem *> & BSTArrayConstIterator<EffectItem *>::operator++();
template QueuedFile * BSTSmartPointerGamebryoRefCount<QueuedFile>::Acquire(QueuedFile *);
template AnimationSystemUtils::TESModelAndAnimationHandles * BSTSmartPointerGamebryoRefCount<AnimationSystemUtils::TESModelAndAnimationHandles>::Acquire(AnimationSystemUtils::TESModelAndAnimationHandles *);
template unsigned int BSTArray<EffectItem *, BSTArrayHeapAllocator>::Add(EffectItem *const &);
template unsigned int BSTArray<EffectItem *, BSTArrayHeapAllocator>::AddUninitialized();
template struct Emit<int (*)(volatile int &), &BSAtomicDecrement>;
template struct Emit<int (*)(volatile int &), &BSAtomicIncrement>;
template struct Emit<int (*)(int, int), &BSMAX>;
template void BSTArray<EffectItem *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::HandleEntry, BSTSmallArrayHeapAllocator<48>>::Clear(bool);
template void BSTSmallArrayHeapAllocator<48>::Deallocate();
template void BSTArray<EffectItem *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::HandleEntry, BSTSmallArrayHeapAllocator<48>>::DestructItems(unsigned int, unsigned int);
template void BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::DoClearHandles();
template void BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::DoForceLoad();
template unsigned int BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::DoOnRequeue(IO_TASK_PRIORITY, IO_TASK_PRIORITY);
template void BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::DoRegisterPostFlush();
template void BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::ForceLoad();
template void BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::GenerateKey();
template struct Emit<QueuedFile * (*)(const BSTSmartPointer<QueuedFile, BSTSmartPointerGamebryoRefCount> &), &GetPtr>;
template void BSTArray<EffectItem *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::OnErrorImpl(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>> const &, BSFixedString const &, BSResource::ErrorCode);
template void * BSTSmallArrayHeapAllocator<48>::QBuffer();
template struct Emit<int (MagicItem::Data::*)() const, &MagicItem::Data::QCostOverride>;
template void BSTSmartPointerGamebryoRefCount<QueuedFile>::Release(QueuedFile *);
template void BSTSmartPointerGamebryoRefCount<AnimationSystemUtils::TESModelAndAnimationHandles>::Release(AnimationSystemUtils::TESModelAndAnimationHandles *);
template void BSTArray<EffectItem *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayConstIterator<EffectItem *> BSTArray<EffectItem *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<EffectItem *> BSTArray<EffectItem *, BSTArrayHeapAllocator>::end() const;

#ifdef BETAVERSION
template unsigned int BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::DoGetBusyHandleCount();
template unsigned int BSTSmallArrayHeapAllocator<48>::QAllocSize() const;
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, ENUM_LOD_MULT a0, bool a1, bool a2, unsigned int a3, bool a4, bool a5, bool a6, bool a7) { ::new (p) BSModelDB::DBTraits::ArgsType(a0, a1, a2, a3, a4, a5, a6, a7); }
#pragma inline_depth()

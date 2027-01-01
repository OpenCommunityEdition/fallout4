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
class __declspec(dllexport) EffectSetting;

#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/iomanager.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/queuedfiles.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actorvalue.h"
#include "shared/fileio/tesmodeldb.h"
#include "shared/magic/effectsetting.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicitemfindfunctor.h"
#include "shared/magic/magicitemfindkeywordfunctor.h"
#include "shared/magic/magicitemtraversalfunctor.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template bool BSResource::QBusy<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>>(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>> const &);
template BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::BSQueuedResourceCollection(IO_TASK_PRIORITY, QueuedFile *, bool);
template BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::HandleEntry, BSTSmallArrayHeapAllocator<48>>::BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::HandleEntry, BSTSmallArrayHeapAllocator<48>>();
template BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::HandleEntry, 2>::BSTSmallArray();
template BSTSmallArrayHeapAllocator<48>::BSTSmallArrayHeapAllocator();
template BSTSmartPointer<QueuedFile, BSTSmartPointerGamebryoRefCount>::BSTSmartPointer();
template BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::~BSQueuedResourceCollection();
template BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::HandleEntry, BSTSmallArrayHeapAllocator<48>>::~BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::HandleEntry, BSTSmallArrayHeapAllocator<48>>();
template BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::HandleEntry, 2>::~BSTSmallArray();
template BSTSmartPointer<QueuedFile, BSTSmartPointerGamebryoRefCount>::~BSTSmartPointer();
template BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::HandleEntry::~HandleEntry();
template BSTSmartPointer<QueuedFile, BSTSmartPointerGamebryoRefCount> const & BSTSmartPointer<QueuedFile, BSTSmartPointerGamebryoRefCount>::operator=(QueuedFile *);
template BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::HandleEntry & BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::HandleEntry, BSTSmallArrayHeapAllocator<48>>::operator[](unsigned int);
template QueuedFile * BSTSmartPointerGamebryoRefCount<QueuedFile>::Acquire(QueuedFile *);
template void BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::HandleEntry, BSTSmallArrayHeapAllocator<48>>::Clear(bool);
template void BSTSmallArrayHeapAllocator<48>::Deallocate();
template void BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::HandleEntry, BSTSmallArrayHeapAllocator<48>>::DestructItems(unsigned int, unsigned int);
template void BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::DoClearHandles();
template void BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::DoForceLoad();
template unsigned int BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::DoOnRequeue(IO_TASK_PRIORITY, IO_TASK_PRIORITY);
template void BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::DoRegisterPostFlush();
template void BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::ForceLoad();
template void BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::OnErrorImpl(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>> const &, BSFixedString const &, BSResource::ErrorCode);
template void * BSTSmallArrayHeapAllocator<48>::QBuffer();
template struct Emit<int (MagicItem::Data::*)() const, &MagicItem::Data::QCostOverride>;
template void BSTSmartPointerGamebryoRefCount<QueuedFile>::Release(QueuedFile *);

#ifdef BETAVERSION
template unsigned int BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::DoGetBusyHandleCount();
template unsigned int BSTSmallArrayHeapAllocator<48>::QAllocSize() const;
#endif

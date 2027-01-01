// The inline functions and templates of headers that the original's compiler wrote out for BGSArtObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/queuedfiles.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/bgsartobject.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template bool TESFile::GetChunkDataStruct<BGSArtObject::Data>(BGSArtObject::Data &);
template BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>::HandleEntry && std::move<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>::HandleEntry &>(BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>::HandleEntry &);
template BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>::BSQueuedResourceCollection(IO_TASK_PRIORITY, QueuedFile *, bool);
template BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>::HandleEntry, BSTSmallArrayHeapAllocator<24>>::BSTArray();
template BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>::HandleEntry, 1>::BSTSmallArray();
template ConcreteFormFactory<BGSArtObject, 129>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSArtObject, 129, 84, 4>::ConcreteObjectFormFactory(char const *);
template BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>::HandleEntry::HandleEntry(BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>::HandleEntry &&);
template BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>::HandleEntry::HandleEntry(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>> &&, BSFixedString &&);
template BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>::~BSQueuedResourceCollection();
template BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>::HandleEntry, BSTSmallArrayHeapAllocator<24>>::~BSTArray();
template BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>::HandleEntry, 1>::~BSTSmallArray();
template ConcreteFormFactory<BGSArtObject, 129>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<BGSArtObject, 129, 84, 4>::~ConcreteObjectFormFactory();
template BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>::HandleEntry::~HandleEntry();
template NiPointer<BGSArtObjectCloneTask> & NiPointer<BGSArtObjectCloneTask>::operator=(BGSArtObjectCloneTask *);
template BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>::HandleEntry & BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>::HandleEntry, BSTSmallArrayHeapAllocator<24>>::operator[](unsigned int);
template BGSArtObjectCloneTask * NiPointer<BGSArtObjectCloneTask>::operator->() const;
template BGSArtObjectCloneTask * NiPointer<BGSArtObjectCloneTask>::Acquire(BGSArtObjectCloneTask *);
template void BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>::Add(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>> &&, bool, BSFixedString &&);
template unsigned int BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>::HandleEntry, BSTSmallArrayHeapAllocator<24>>::Add(BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>::HandleEntry &&);
template unsigned int BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>::HandleEntry, BSTSmallArrayHeapAllocator<24>>::AddUninitialized();
template void BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>::HandleEntry, BSTSmallArrayHeapAllocator<24>>::Clear(bool);
template TESForm * ConcreteFormFactory<BGSArtObject, 129>::Create();
template void BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>::HandleEntry, BSTSmallArrayHeapAllocator<24>>::DestructItems(unsigned int, unsigned int);
template void BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>::DoClearHandles();
template void BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>::DoForceLoad();
template unsigned int BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>::DoOnRequeue(IO_TASK_PRIORITY, IO_TASK_PRIORITY);
template void BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>::DoRegisterPostFlush();
template void BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>::ForceLoad();
template void BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>::GenerateKey();
template ENUM_FORM_ID ConcreteFormFactory<BGSArtObject, 129>::GetFormID() const;
template char const * ConcreteFormFactory<BGSArtObject, 129>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSArtObject, 129, 84, 4>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSArtObject, 129, 84, 4>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSArtObject, 129, 84, 4>::GetObjectType() const;
template void BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>::OnErrorImpl(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits>> const &, BSFixedString const &, BSResource::ErrorCode);
template BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>::HandleEntry, 1> & BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>::QRequestedHandles();
template void NiPointer<BGSArtObjectCloneTask>::Release(BGSArtObjectCloneTask *);

#ifdef BETAVERSION
template unsigned int BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>::DoGetBusyHandleCount();
#endif

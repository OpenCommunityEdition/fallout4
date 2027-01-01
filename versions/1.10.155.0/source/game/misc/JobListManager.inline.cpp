// The inline functions and templates of headers that the original's compiler wrote out for JobListManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) RunAnimationsParams;
class __declspec(dllexport) Main;
class __declspec(dllexport) BSSystemUtility;
class __declspec(dllexport) UI;
namespace BSClothUtils { class __declspec(dllexport) BSTransformSet; }
class __declspec(dllexport) bhkWorld;
class __declspec(dllexport) PipboyDataManager;

#include <memory>
#include <xmemory0>
#include "bsanimation/animationfilemanagersingleton.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bscore/win32/bscoreutils_win32.inl"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhkworld.h"
#include "bshavok/bsclothutils.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturedb.h"
#include "bsmenu/ui.h"
#include "bspathfinding/movementavoidboxmanager.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/movementnavmeshboundsmanager.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrycache.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceentryqueue.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptconstants.h"
#include "bsshader/bsshaderdata.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsthreadstages.h"
#include "bssystemutilities/bssystemutility.h"
#include "game/ai/attractionobjectlos.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/hazard.h"
#include "game/ai/movement/movementavoidancemanager.h"
#include "game/interface/hud/huddatamodel.h"
#include "game/interface/pipboydatamanager.h"
#include "game/misc/joblistmanager.local.h"
#include "game/misc/main.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/distantterrain/bgsdistantobjectblock.h"
#include "shared/distantterrain/bgsdistanttreeblock.h"
#include "shared/distantterrain/bgsterrainchunk.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/facegen/bsfacegendb.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tempeffects/bsdismember.h"
#include "shared/tesforms/world/bgscombinedcellgeometrydb.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/water/bgswateraudio.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void BSTArray<JobListManager::ManagerJL *, BSTArrayHeapAllocator>::ConstructItems<JobListManager::ManagerJL *const &>(unsigned int, unsigned int, JobListManager::ManagerJL *const &);
template BSResource::EntryCacheTryReleaseResult BSResource::REntryCache<BSResource::EntryCacheTraits<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs, BSResource::DAP, 64>>::TryRelease<bool (BSResource::ID const &, BSShaderData *const &)>(BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs> *, bool (&)(BSResource::ID const &, BSShaderData *const &), bool);
template JobListManager::ManagerJL * std::addressof<JobListManager::ManagerJL>(JobListManager::ManagerJL &);
template JobListManager::ManagerJL *&& std::move<JobListManager::ManagerJL *&>(JobListManager::ManagerJL *&);
template BSTArray<JobListManager::ManagerJL *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<JobListManager::ManagerJL *>::BSTArrayConstIterator(JobListManager::ManagerJL *const *);
template BSTArrayIterator<JobListManager::ManagerJL *>::BSTArrayIterator(JobListManager::ManagerJL **);
template BSTSingletonSDM<JobListManager::ServingThread, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<JobListManager::ServingThread, BSTSingletonSDMOpStaticBuffer<JobListManager::ServingThread>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<JobListManager::ServingThread>::BSTSingletonSDMOpStaticBuffer();
template std::_Unique_ptr_base<JobListManager::ManagerJL, std::default_delete<JobListManager::ManagerJL>, 1>::_Unique_ptr_base(JobListManager::ManagerJL *);
template std::default_delete<JobListManager::ManagerJL>::default_delete();
template std::unique_ptr<JobListManager::ManagerJL, std::default_delete<JobListManager::ManagerJL>>::unique_ptr();
template BSTArray<JobListManager::ManagerJL *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<JobListManager::ManagerJL *>::~BSTArrayConstIterator();
template BSTArrayIterator<JobListManager::ManagerJL *>::~BSTArrayIterator();
template BSTSingletonSDM<JobListManager::ServingThread, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<JobListManager::ServingThread, BSTSingletonSDMOpStaticBuffer<JobListManager::ServingThread>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<JobListManager::ServingThread>::~BSTSingletonSDMOpStaticBuffer();
template BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>::~Entry();
template std::unique_ptr<JobListManager::ManagerJL, std::default_delete<JobListManager::ManagerJL>>::~unique_ptr();
template std::unique_ptr<JobListManager::ManagerJL, std::default_delete<JobListManager::ManagerJL>> & std::unique_ptr<JobListManager::ManagerJL, std::default_delete<JobListManager::ManagerJL>>::operator=(std::nullptr_t);
template bool BSTArrayConstIterator<JobListManager::ManagerJL *>::operator!=(BSTArrayConstIterator<JobListManager::ManagerJL *> const &) const;
template JobListManager::ManagerJL *& BSTArray<JobListManager::ManagerJL *, BSTArrayHeapAllocator>::operator[](unsigned int);
template JobListManager::ManagerJL * std::unique_ptr<JobListManager::ManagerJL, std::default_delete<JobListManager::ManagerJL>>::operator->() const;
template JobListManager::ManagerJL *& BSTArrayIterator<JobListManager::ManagerJL *>::operator*() const;
template JobListManager::ManagerJL & std::unique_ptr<JobListManager::ManagerJL, std::default_delete<JobListManager::ManagerJL>>::operator*() const;
template BSTArrayIterator<JobListManager::ManagerJL *> & BSTArrayIterator<JobListManager::ManagerJL *>::operator++();
template void std::default_delete<JobListManager::ManagerJL>::operator()(JobListManager::ManagerJL *) const;
template unsigned int BSTArray<JobListManager::ManagerJL *, BSTArrayHeapAllocator>::Add(JobListManager::ManagerJL *&&);
template unsigned int BSTArray<JobListManager::ManagerJL *, BSTArrayHeapAllocator>::Add(JobListManager::ManagerJL *const &);
template unsigned int BSTArray<JobListManager::ManagerJL *, BSTArrayHeapAllocator>::AddUninitialized();
template struct Emit<void (*)(), &BSSetThreadAffinityForeground>;
template void BSTArray<JobListManager::ManagerJL *, BSTArrayHeapAllocator>::Clear(bool);
template JobListManager::ServingThread * BSTSingletonSDMOpStaticBuffer<JobListManager::ServingThread>::Create();
template void BSTSingletonSDMOpStaticBuffer<JobListManager::ServingThread>::Destroy(JobListManager::ServingThread *);
template void BSResource::REntryCache<BSResource::EntryCacheTraits<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs, BSResource::DAP, 64>>::Destroy(BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs> *);
template void BSTArray<JobListManager::ManagerJL *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSResource::EntryDBBase<BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>>::FlushReleaseQueue();
template void BSResource::EntryDB<BSMaterialDB::DBTraits>::FlushReleases(bool);
template NiPointer<NiAVObject> const & BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template void BSTSingletonSDM<JobListManager::ServingThread, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<JobListManager::ServingThread, BSTSingletonSDMOpStaticBuffer<JobListManager::ServingThread>>>::InitSDM();
template void BSTSingletonSDM<JobListManager::ServingThread, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<JobListManager::ServingThread, BSTSingletonSDMOpStaticBuffer<JobListManager::ServingThread>>>::KillSDM();
template bool BSResource::EntryQueue<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>>::Pop(BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs> *&);
template struct Emit<const BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> & (BSClothUtils::BSTransformSet::*)() const, &BSClothUtils::BSTransformSet::QBoneMap>;
template void * BSTSingletonSDMOpStaticBuffer<JobListManager::ServingThread>::QBuffer();
template bool BSTSingletonSDMBase<BSTSDMTraits<BGSDismembermentManager, BSTSingletonSDMOpStaticBuffer<BGSDismembermentManager>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<BGSWaterAudio, BSTSingletonSDMOpStaticBuffer<BGSWaterAudio>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<JobListManager::ServingThread, BSTSingletonSDMOpStaticBuffer<JobListManager::ServingThread>>>::QInitialized();
template AnimationFileManagerSingleton & BSTSingletonSDM<AnimationFileManagerSingleton, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template AttractionObjectLOSManager & BSTSingletonSDM<AttractionObjectLOSManager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSThreadStagesManager & BSTSingletonSDM<BSThreadStagesManager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template GameUIModel & BSTSingletonSDM<GameUIModel, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template Hazard::Manager & BSTSingletonSDM<Hazard::Manager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template MovementAvoidBoxManager & BSTSingletonSDM<MovementAvoidBoxManager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template MovementAvoidanceManager & BSTSingletonSDM<MovementAvoidanceManager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template MovementNavmeshBoundsManager & BSTSingletonSDM<MovementNavmeshBoundsManager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template JobListManager::ServingThread & BSTSingletonSDM<JobListManager::ServingThread, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template AnimationFileManagerSingleton & BSTSingletonSDMBase<BSTSDMTraits<AnimationFileManagerSingleton, BSTSingletonSDMOpStaticBuffer<AnimationFileManagerSingleton>>>::QInstance();
template AttractionObjectLOSManager & BSTSingletonSDMBase<BSTSDMTraits<AttractionObjectLOSManager, BSTSingletonSDMOpStaticBuffer<AttractionObjectLOSManager>>>::QInstance();
template BSThreadStagesManager & BSTSingletonSDMBase<BSTSDMTraits<BSThreadStagesManager, BSTSingletonSDMOpStaticBuffer<BSThreadStagesManager>>>::QInstance();
template GameUIModel & BSTSingletonSDMBase<BSTSDMTraits<GameUIModel, BSTSingletonSDMOpStaticBuffer<GameUIModel>>>::QInstance();
template Hazard::Manager & BSTSingletonSDMBase<BSTSDMTraits<Hazard::Manager, BSTSingletonSDMOpStaticBuffer<Hazard::Manager>>>::QInstance();
template MovementAvoidBoxManager & BSTSingletonSDMBase<BSTSDMTraits<MovementAvoidBoxManager, BSTSingletonSDMOpStaticBuffer<MovementAvoidBoxManager>>>::QInstance();
template MovementAvoidanceManager & BSTSingletonSDMBase<BSTSDMTraits<MovementAvoidanceManager, BSTSingletonSDMOpStaticBuffer<MovementAvoidanceManager>>>::QInstance();
template MovementNavmeshBoundsManager & BSTSingletonSDMBase<BSTSDMTraits<MovementNavmeshBoundsManager, BSTSingletonSDMOpStaticBuffer<MovementNavmeshBoundsManager>>>::QInstance();
template JobListManager::ServingThread & BSTSingletonSDMBase<BSTSDMTraits<JobListManager::ServingThread, BSTSingletonSDMOpStaticBuffer<JobListManager::ServingThread>>>::QInstance();
template BSThreadStagesManager *& BSTSingletonSDMBase<BSTSDMTraits<BSThreadStagesManager, BSTSingletonSDMOpStaticBuffer<BSThreadStagesManager>>>::QInstancePtr();
template Hazard::Manager *& BSTSingletonSDMBase<BSTSDMTraits<Hazard::Manager, BSTSingletonSDMOpStaticBuffer<Hazard::Manager>>>::QInstancePtr();
template MovementAvoidBoxManager *& BSTSingletonSDMBase<BSTSDMTraits<MovementAvoidBoxManager, BSTSingletonSDMOpStaticBuffer<MovementAvoidBoxManager>>>::QInstancePtr();
template MovementAvoidanceManager *& BSTSingletonSDMBase<BSTSDMTraits<MovementAvoidanceManager, BSTSingletonSDMOpStaticBuffer<MovementAvoidanceManager>>>::QInstancePtr();
template MovementNavmeshBoundsManager *& BSTSingletonSDMBase<BSTSDMTraits<MovementNavmeshBoundsManager, BSTSingletonSDMOpStaticBuffer<MovementNavmeshBoundsManager>>>::QInstancePtr();
template JobListManager::ServingThread *& BSTSingletonSDMBase<BSTSDMTraits<JobListManager::ServingThread, BSTSingletonSDMOpStaticBuffer<JobListManager::ServingThread>>>::QInstancePtr();
template BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs> * BSResource::REntryCache<BSResource::EntryCacheTraits<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs, BSResource::DAP, 64>>::QTombstone();
template void BSResource::EntryDBBase<BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>>::ReleaseEntry(BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs> *, unsigned int);
template void BSResource::REntryCache<BSResource::EntryCacheTraits<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs, BSResource::DAP, 64>>::ReleaseWriteCtrl();
template unsigned int BSResource::EntryBucketQueue<BSResource::Entry<BSShaderData *, BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>::CArgs>, 32>::UpdateStep();
template void std::unique_ptr<JobListManager::ManagerJL, std::default_delete<JobListManager::ManagerJL>>::_Delete();
template BSTArrayIterator<JobListManager::ManagerJL *> BSTArray<JobListManager::ManagerJL *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<JobListManager::ManagerJL *> BSTArray<JobListManager::ManagerJL *, BSTArrayHeapAllocator>::end();
template JobListManager::ManagerJL * std::unique_ptr<JobListManager::ManagerJL, std::default_delete<JobListManager::ManagerJL>>::get() const;
template std::default_delete<JobListManager::ManagerJL> & std::_Unique_ptr_base<JobListManager::ManagerJL, std::default_delete<JobListManager::ManagerJL>, 1>::get_deleter();
template JobListManager::ManagerJL * std::pointer_traits<JobListManager::ManagerJL *>::pointer_to(JobListManager::ManagerJL &);
template void std::unique_ptr<JobListManager::ManagerJL, std::default_delete<JobListManager::ManagerJL>>::reset(JobListManager::ManagerJL *);

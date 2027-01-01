// The inline functions and templates of headers that the original's compiler wrote out for JobListManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSSystemUtility;

#include <memory>
#include <xmemory0>
#include "bsanimation/animationfilemanagersingleton.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bspathfinding/movementavoidboxmanager.h"
#include "bssystem/bsthreadstages.h"
#include "bssystemutilities/bssystemutility.h"
#include "game/ai/attractionobjectlos.h"
#include "game/ai/movement/movementavoidancemanager.h"
#include "game/misc/joblistmanager.local.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tempeffects/bsdismember.h"
#include "shared/water/bgswateraudio.h"

template void BSTArray<JobListManager::ManagerJL *, BSTArrayHeapAllocator>::ConstructItems<JobListManager::ManagerJL *const &>(unsigned int, unsigned int, JobListManager::ManagerJL *const &);
template JobListManager::ManagerJL * std::addressof<JobListManager::ManagerJL>(JobListManager::ManagerJL &);
template JobListManager::ManagerJL *&& std::move<JobListManager::ManagerJL *&>(JobListManager::ManagerJL *&);
template BSTArray<JobListManager::ManagerJL *, BSTArrayHeapAllocator>::BSTArray<JobListManager::ManagerJL *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<JobListManager::ManagerJL *>::BSTArrayConstIterator(JobListManager::ManagerJL *const *);
template BSTArrayIterator<JobListManager::ManagerJL *>::BSTArrayIterator(JobListManager::ManagerJL **);
template BSTSingletonSDM<JobListManager::ServingThread, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<JobListManager::ServingThread, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<JobListManager::ServingThread, BSTSingletonSDMOpStaticBuffer<JobListManager::ServingThread>>>::BSTSingletonSDMBase<BSTSDMTraits<JobListManager::ServingThread, BSTSingletonSDMOpStaticBuffer<JobListManager::ServingThread>>>();
template BSTSingletonSDMOpStaticBuffer<JobListManager::ServingThread>::BSTSingletonSDMOpStaticBuffer<JobListManager::ServingThread>();
template std::_Unique_ptr_base<JobListManager::ManagerJL, std::default_delete<JobListManager::ManagerJL>, 1>::_Unique_ptr_base(JobListManager::ManagerJL *);
template std::default_delete<JobListManager::ManagerJL>::default_delete<JobListManager::ManagerJL>();
template std::unique_ptr<JobListManager::ManagerJL, std::default_delete<JobListManager::ManagerJL>>::unique_ptr<JobListManager::ManagerJL, std::default_delete<JobListManager::ManagerJL>>();
template BSTArray<JobListManager::ManagerJL *, BSTArrayHeapAllocator>::~BSTArray<JobListManager::ManagerJL *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<JobListManager::ManagerJL *>::~BSTArrayConstIterator<JobListManager::ManagerJL *>();
template BSTArrayIterator<JobListManager::ManagerJL *>::~BSTArrayIterator<JobListManager::ManagerJL *>();
template BSTSingletonSDM<JobListManager::ServingThread, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<JobListManager::ServingThread, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<JobListManager::ServingThread, BSTSingletonSDMOpStaticBuffer<JobListManager::ServingThread>>>::~BSTSingletonSDMBase<BSTSDMTraits<JobListManager::ServingThread, BSTSingletonSDMOpStaticBuffer<JobListManager::ServingThread>>>();
template BSTSingletonSDMOpStaticBuffer<JobListManager::ServingThread>::~BSTSingletonSDMOpStaticBuffer<JobListManager::ServingThread>();
template bool BSTArrayConstIterator<JobListManager::ManagerJL *>::operator!=(BSTArrayConstIterator<JobListManager::ManagerJL *> const &) const;
template JobListManager::ManagerJL *& BSTArray<JobListManager::ManagerJL *, BSTArrayHeapAllocator>::operator[](unsigned int);
template JobListManager::ManagerJL * std::unique_ptr<JobListManager::ManagerJL, std::default_delete<JobListManager::ManagerJL>>::operator->() const;
template JobListManager::ManagerJL *& BSTArrayIterator<JobListManager::ManagerJL *>::operator*() const;
template JobListManager::ManagerJL & std::unique_ptr<JobListManager::ManagerJL, std::default_delete<JobListManager::ManagerJL>>::operator*() const;
template BSTArrayIterator<JobListManager::ManagerJL *> & BSTArrayIterator<JobListManager::ManagerJL *>::operator++();
template unsigned int BSTArray<JobListManager::ManagerJL *, BSTArrayHeapAllocator>::Add(JobListManager::ManagerJL *&&);
template unsigned int BSTArray<JobListManager::ManagerJL *, BSTArrayHeapAllocator>::Add(JobListManager::ManagerJL *const &);
template unsigned int BSTArray<JobListManager::ManagerJL *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<JobListManager::ManagerJL *, BSTArrayHeapAllocator>::Clear(bool);
template JobListManager::ServingThread * BSTSingletonSDMOpStaticBuffer<JobListManager::ServingThread>::Create();
template void BSTSingletonSDMOpStaticBuffer<JobListManager::ServingThread>::Destroy(JobListManager::ServingThread *);
template void BSTArray<JobListManager::ManagerJL *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template NiPointer<NiAVObject> const & BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template void BSTSingletonSDM<JobListManager::ServingThread, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<JobListManager::ServingThread, BSTSingletonSDMOpStaticBuffer<JobListManager::ServingThread>>>::InitSDM();
template void BSTSingletonSDM<JobListManager::ServingThread, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<JobListManager::ServingThread, BSTSingletonSDMOpStaticBuffer<JobListManager::ServingThread>>>::KillSDM();
template void * BSTSingletonSDMOpStaticBuffer<JobListManager::ServingThread>::QBuffer();
template bool BSTSingletonSDMBase<BSTSDMTraits<BGSDismembermentManager, BSTSingletonSDMOpStaticBuffer<BGSDismembermentManager>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<BGSWaterAudio, BSTSingletonSDMOpStaticBuffer<BGSWaterAudio>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<JobListManager::ServingThread, BSTSingletonSDMOpStaticBuffer<JobListManager::ServingThread>>>::QInitialized();
template AnimationFileManagerSingleton & BSTSingletonSDM<AnimationFileManagerSingleton, BSTSingletonSDMOpStaticBuffer>::QInstance();
template AttractionObjectLOSManager & BSTSingletonSDM<AttractionObjectLOSManager, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSThreadStagesManager & BSTSingletonSDM<BSThreadStagesManager, BSTSingletonSDMOpStaticBuffer>::QInstance();
template MovementAvoidBoxManager & BSTSingletonSDM<MovementAvoidBoxManager, BSTSingletonSDMOpStaticBuffer>::QInstance();
template MovementAvoidanceManager & BSTSingletonSDM<MovementAvoidanceManager, BSTSingletonSDMOpStaticBuffer>::QInstance();
template JobListManager::ServingThread & BSTSingletonSDM<JobListManager::ServingThread, BSTSingletonSDMOpStaticBuffer>::QInstance();
template AnimationFileManagerSingleton & BSTSingletonSDMBase<BSTSDMTraits<AnimationFileManagerSingleton, BSTSingletonSDMOpStaticBuffer<AnimationFileManagerSingleton>>>::QInstance();
template AttractionObjectLOSManager & BSTSingletonSDMBase<BSTSDMTraits<AttractionObjectLOSManager, BSTSingletonSDMOpStaticBuffer<AttractionObjectLOSManager>>>::QInstance();
template BSThreadStagesManager & BSTSingletonSDMBase<BSTSDMTraits<BSThreadStagesManager, BSTSingletonSDMOpStaticBuffer<BSThreadStagesManager>>>::QInstance();
template MovementAvoidBoxManager & BSTSingletonSDMBase<BSTSDMTraits<MovementAvoidBoxManager, BSTSingletonSDMOpStaticBuffer<MovementAvoidBoxManager>>>::QInstance();
template MovementAvoidanceManager & BSTSingletonSDMBase<BSTSDMTraits<MovementAvoidanceManager, BSTSingletonSDMOpStaticBuffer<MovementAvoidanceManager>>>::QInstance();
template JobListManager::ServingThread & BSTSingletonSDMBase<BSTSDMTraits<JobListManager::ServingThread, BSTSingletonSDMOpStaticBuffer<JobListManager::ServingThread>>>::QInstance();
template BSThreadStagesManager *& BSTSingletonSDMBase<BSTSDMTraits<BSThreadStagesManager, BSTSingletonSDMOpStaticBuffer<BSThreadStagesManager>>>::QInstancePtr();
template MovementAvoidBoxManager *& BSTSingletonSDMBase<BSTSDMTraits<MovementAvoidBoxManager, BSTSingletonSDMOpStaticBuffer<MovementAvoidBoxManager>>>::QInstancePtr();
template MovementAvoidanceManager *& BSTSingletonSDMBase<BSTSDMTraits<MovementAvoidanceManager, BSTSingletonSDMOpStaticBuffer<MovementAvoidanceManager>>>::QInstancePtr();
template JobListManager::ServingThread *& BSTSingletonSDMBase<BSTSDMTraits<JobListManager::ServingThread, BSTSingletonSDMOpStaticBuffer<JobListManager::ServingThread>>>::QInstancePtr();
template BSTArrayIterator<JobListManager::ManagerJL *> BSTArray<JobListManager::ManagerJL *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<JobListManager::ManagerJL *> BSTArray<JobListManager::ManagerJL *, BSTArrayHeapAllocator>::end();
template JobListManager::ManagerJL * std::unique_ptr<JobListManager::ManagerJL, std::default_delete<JobListManager::ManagerJL>>::get() const;
template std::default_delete<JobListManager::ManagerJL> & std::_Unique_ptr_base<JobListManager::ManagerJL, std::default_delete<JobListManager::ManagerJL>, 1>::get_deleter();
template JobListManager::ManagerJL * std::pointer_traits<JobListManager::ManagerJL *>::pointer_to(JobListManager::ManagerJL &);

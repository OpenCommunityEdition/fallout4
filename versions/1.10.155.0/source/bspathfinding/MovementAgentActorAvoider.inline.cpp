// The inline functions and templates of headers that the original's compiler wrote out for MovementAgentActorAvoider.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) IMovementQueryActorAvoidance;
class __declspec(dllexport) MovementActorAvoidanceParameters;

#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstobjectarena.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bspathingstreamhelper.h"
#include "bspathfinding/imovementquerypathingstate.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/movementactoravoidanceparameters.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementagentactoravoider.h"
#include "bspathfinding/movementagentactoravoider.local.h"
#include "bspathfinding/movementavoidancepriority.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/velocityobstacle.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"

template void BSTArray<AvoidActorInfo, BSScrapArrayAllocator>::ConstructItems<AvoidActorInfo const &>(unsigned int, unsigned int, AvoidActorInfo const &);
template void BSTArray<AvoidActorInfo, BSTArrayHeapAllocator>::ConstructItems<AvoidActorInfo const &>(unsigned int, unsigned int, AvoidActorInfo const &);
template unsigned int Find<AvoidActorInfo, bool (AvoidActorInfo const &, unsigned int), BSScrapArrayAllocator, unsigned int>(BSTArray<AvoidActorInfo, BSScrapArrayAllocator> const &, unsigned int const &, unsigned int, bool (&)(AvoidActorInfo const &, unsigned int));
template IMovementQueryPathingState const * IMovementControllerRegisterInterface::GetInterface<IMovementQueryPathingState const>();
template bool BSPathingStreamRead::Read<BSTArray<AvoidActorInfo, BSTArrayHeapAllocator>>(BSTArray<AvoidActorInfo, BSTArrayHeapAllocator> &);
template bool BSPathingStreamRead::Read<MovementAvoidancePriority>(MovementAvoidancePriority &);
template bool BSPathingStreamRead::ReadEnum<MovementAgentActorAvoider::STATE>(MovementAgentActorAvoider::STATE &);
template bool BSPathingStreamWrite::Write<BSTArray<AvoidActorInfo, BSTArrayHeapAllocator>>(BSTArray<AvoidActorInfo, BSTArrayHeapAllocator> const &);
template bool BSPathingStreamWrite::Write<MovementAvoidancePriority>(MovementAvoidancePriority const &);
template AutoRegisterCreator<MovementAgentActorAvoider, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementAgentActorAvoider, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterMovementAgentCreator<MovementAgentActorAvoider>::AutoRegisterMovementAgentCreator(BSFixedString const &, unsigned char);
template BSScrapArray<AvoidActorInfo>::BSScrapArray(unsigned int);
template BSTArray<AvoidActorInfo, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<AvoidActorInfo, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<AvoidActorInfo>::BSTArrayConstIterator(AvoidActorInfo const *);
template BSTDerivedCreator<MovementAgentActorAvoider, MovementAgent>::BSTDerivedCreator();
template BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::Page **&);
template AutoRegisterCreator<MovementAgentActorAvoider, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<MovementAgentActorAvoider, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory();
template AutoRegisterMovementAgentCreator<MovementAgentActorAvoider>::~AutoRegisterMovementAgentCreator();
template BSTArray<AvoidActorInfo, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<AvoidActorInfo, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<AvoidActorInfo>::~BSTArrayConstIterator();
template BSTDerivedCreator<MovementAgentActorAvoider, MovementAgent>::~BSTDerivedCreator();
template bool BSTArrayConstIterator<AvoidActorInfo>::operator!=(BSTArrayConstIterator<AvoidActorInfo> const &) const;
template AvoidActorInfo & BSTArray<AvoidActorInfo, BSScrapArrayAllocator>::operator[](unsigned int);
template AvoidActorInfo const & BSTArray<AvoidActorInfo, BSScrapArrayAllocator>::operator[](unsigned int) const;
template AvoidActorInfo & BSTArray<AvoidActorInfo, BSTArrayHeapAllocator>::operator[](unsigned int);
template AvoidActorInfo const & BSTArray<AvoidActorInfo, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template AvoidActorInfo const & BSTArrayConstIterator<AvoidActorInfo>::operator*() const;
template BSTArrayConstIterator<AvoidActorInfo> & BSTArrayConstIterator<AvoidActorInfo>::operator++();
template unsigned int BSTArray<AvoidActorInfo, BSScrapArrayAllocator>::Add(AvoidActorInfo const &);
template unsigned int BSTArray<AvoidActorInfo, BSTArrayHeapAllocator>::Add(AvoidActorInfo const &);
template unsigned int BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::Add(VelocityObstacle::ObstacleMovingSphere const &);
template unsigned int BSTArray<AvoidActorInfo, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<AvoidActorInfo, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<AvoidActorInfo, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<AvoidActorInfo, BSTArrayHeapAllocator>::Clear(bool);
template MovementAgent * BSTDerivedCreator<MovementAgentActorAvoider, MovementAgent>::Create() const;
template void BSTDerivedCreator<MovementAgentActorAvoider, MovementAgent>::Destroy(MovementAgent const *) const;
template void BSTArray<AvoidActorInfo, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<AvoidActorInfo, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<AvoidActorInfo, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template unsigned int BSTArray<AvoidActorInfo, BSScrapArrayAllocator>::QAllocSize() const;
template unsigned int BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template bool BSPathingStream::Trait<AvoidActorInfo>::Read(BSPathingStreamRead &, AvoidActorInfo &);
template bool BSPathingStream::Trait<BSTArray<AvoidActorInfo, BSTArrayHeapAllocator>>::Read(BSPathingStreamRead &, BSTArray<AvoidActorInfo, BSTArrayHeapAllocator> &);
template bool BSPathingStream::Trait<MovementAvoidancePriority>::Read(BSPathingStreamRead &, MovementAvoidancePriority &);
template void * BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>::Reserve();
template bool BSTArray<AvoidActorInfo, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<AvoidActorInfo, BSScrapArrayAllocator>::SetSize(unsigned int);
template bool BSTArray<AvoidActorInfo, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSPathingStream::Trait<AvoidActorInfo>::Write(BSPathingStreamWrite &, AvoidActorInfo const &);
template bool BSPathingStream::Trait<BSTArray<AvoidActorInfo, BSTArrayHeapAllocator>>::Write(BSPathingStreamWrite &, BSTArray<AvoidActorInfo, BSTArrayHeapAllocator> const &);
template bool BSPathingStream::Trait<MovementAvoidancePriority>::Write(BSPathingStreamWrite &, MovementAvoidancePriority const &);
template BSTArrayConstIterator<AvoidActorInfo> BSTArray<AvoidActorInfo, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<AvoidActorInfo> BSTArray<AvoidActorInfo, BSTArrayHeapAllocator>::end() const;

#ifdef BETAVERSION
template bool BSTArray<AvoidActorInfo, BSTArrayHeapAllocator>::CopyTo<AvoidActorInfo, BSScrapArrayAllocator>(BSTArray<AvoidActorInfo, BSScrapArrayAllocator> &) const;
#endif

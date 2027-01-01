// The inline functions and templates of headers that the original's compiler wrote out for MovementPlannerAgentNavmeshBounds.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace VelocityObstacle { class __declspec(dllexport) Polygon; }
namespace VelocityObstacle { class __declspec(dllexport) ObstaclePolygon; }

#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstsmallarray.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bspathingstreamhelper.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/movementnavmeshboundsmanager.h"
#include "bspathfinding/movementplanneragentnavmeshbounds.h"
#include "bspathfinding/movementplanneragentnavmeshbounds.local.h"
#include "bspathfinding/velocityobstacle.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

template void BSTSmallArray<VelocityObstacle::ObstaclePolygon, 4>::Adopt<4>(BSTSmallArray<VelocityObstacle::ObstaclePolygon, 4> &);
template void BSTSmallArrayHeapAllocator<672>::Adopt<672>(BSTSmallArrayHeapAllocator<672> &, unsigned int, unsigned int);
template bool BSTArray<VelocityObstacle::ObstaclePolygon, BSTSmallArrayHeapAllocator<672>>::AppendTo<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>(BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32> &) const;
template bool BSPathingStreamRead::Read<BSTSmallArray<VelocityObstacle::ObstaclePolygon, 4>>(BSTSmallArray<VelocityObstacle::ObstaclePolygon, 4> &);
template bool BSPathingStreamRead::ReadEnum<MovementPlannerAgentNavmeshBounds::OBSTACLE_STATE>(MovementPlannerAgentNavmeshBounds::OBSTACLE_STATE &);
template bool BSPathingStreamWrite::Write<BSTSmallArray<VelocityObstacle::ObstaclePolygon, 4>>(BSTSmallArray<VelocityObstacle::ObstaclePolygon, 4> const &);
template bool BSPathingStreamWrite::WriteEnum<MovementPlannerAgentNavmeshBounds::OBSTACLE_STATE>(MovementPlannerAgentNavmeshBounds::OBSTACLE_STATE);
template AutoRegisterCreator<MovementPlannerAgentNavmeshBounds, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentNavmeshBounds, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterMovementAgentCreator<MovementPlannerAgentNavmeshBounds>::AutoRegisterMovementAgentCreator(BSFixedString const &, unsigned char);
template BSScrapArray<NiPoint3A>::BSScrapArray(unsigned int);
template BSTArray<NiPoint3A, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<VelocityObstacle::ObstaclePolygon, BSTSmallArrayHeapAllocator<672>>::BSTArray();
template BSTArrayConstIterator<VelocityObstacle::ObstaclePolygon>::BSTArrayConstIterator(VelocityObstacle::ObstaclePolygon const *);
template BSTDerivedCreator<MovementPlannerAgentNavmeshBounds, MovementAgent>::BSTDerivedCreator();
template BSTSmallArray<VelocityObstacle::ObstaclePolygon, 4>::BSTSmallArray();
template BSTSmallArrayHeapAllocator<672>::BSTSmallArrayHeapAllocator();
template BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::Page **&);
template AutoRegisterCreator<MovementPlannerAgentNavmeshBounds, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentNavmeshBounds, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory();
template AutoRegisterMovementAgentCreator<MovementPlannerAgentNavmeshBounds>::~AutoRegisterMovementAgentCreator();
template BSTArray<NiPoint3A, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<VelocityObstacle::ObstaclePolygon>::~BSTArrayConstIterator();
template BSTDerivedCreator<MovementPlannerAgentNavmeshBounds, MovementAgent>::~BSTDerivedCreator();
template BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, ::BSTSmartPointerIntrusiveRefCount>::operator=(NavmeshBoundsBuildObstacleOperation *);
template bool BSTArrayConstIterator<VelocityObstacle::ObstaclePolygon>::operator!=(BSTArrayConstIterator<VelocityObstacle::ObstaclePolygon> const &) const;
template NiPoint3 const & BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<120>>::operator[](unsigned int) const;
template NiPoint3A & BSTArray<NiPoint3A, BSScrapArrayAllocator>::operator[](unsigned int);
template VelocityObstacle::ObstaclePolygon & BSTArray<VelocityObstacle::ObstaclePolygon, BSTSmallArrayHeapAllocator<672>>::operator[](unsigned int);
template VelocityObstacle::ObstaclePolygon const & BSTArray<VelocityObstacle::ObstaclePolygon, BSTSmallArrayHeapAllocator<672>>::operator[](unsigned int) const;
template VelocityObstacle::ObstaclePolygon const & BSTArrayConstIterator<VelocityObstacle::ObstaclePolygon>::operator*() const;
template BSTArrayConstIterator<VelocityObstacle::ObstaclePolygon> & BSTArrayConstIterator<VelocityObstacle::ObstaclePolygon>::operator++();
template unsigned int BSTArray<NiPoint3A, BSScrapArrayAllocator>::Add();
template unsigned int BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::Add(VelocityObstacle::ObstaclePolygon const &);
template unsigned int BSTArray<NiPoint3A, BSScrapArrayAllocator>::AddUninitialized();
template bool BSTSmallArrayHeapAllocator<672>::Allocate(unsigned int, unsigned int);
template void BSTArray<NiPoint3A, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<NiPoint3A, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<VelocityObstacle::ObstaclePolygon, BSTSmallArrayHeapAllocator<672>>::ConstructDefaultItems(unsigned int, unsigned int);
template MovementAgent * BSTDerivedCreator<MovementPlannerAgentNavmeshBounds, MovementAgent>::Create() const;
template void BSTDerivedCreator<MovementPlannerAgentNavmeshBounds, MovementAgent>::Destroy(MovementAgent const *) const;
template void BSTArray<NiPoint3A, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<NiPoint3A, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template unsigned int BSTSmallArrayHeapAllocator<672>::QAllocSize() const;
template void const * BSTSmallArrayHeapAllocator<672>::QBuffer() const;
template unsigned int BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template bool BSPathingStream::Trait<BSTArray<VelocityObstacle::ObstaclePolygon, BSTSmallArrayHeapAllocator<672>>>::Read(BSPathingStreamRead &, BSTArray<VelocityObstacle::ObstaclePolygon, BSTSmallArrayHeapAllocator<672>> &);
template bool BSPathingStream::Trait<BSTSmallArray<VelocityObstacle::ObstaclePolygon, 4>>::Read(BSPathingStreamRead &, BSTSmallArray<VelocityObstacle::ObstaclePolygon, 4> &);
template bool BSPathingStream::Trait<VelocityObstacle::ObstaclePolygon>::Read(BSPathingStreamRead &, VelocityObstacle::ObstaclePolygon &);
template bool BSTSmallArrayHeapAllocator<672>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template void * BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32>::Reserve();
template bool BSTArray<VelocityObstacle::ObstaclePolygon, BSTSmallArrayHeapAllocator<672>>::SetSize(unsigned int);
template bool BSPathingStream::Trait<BSTArray<VelocityObstacle::ObstaclePolygon, BSTSmallArrayHeapAllocator<672>>>::Write(BSPathingStreamWrite &, BSTArray<VelocityObstacle::ObstaclePolygon, BSTSmallArrayHeapAllocator<672>> const &);
template bool BSPathingStream::Trait<BSTSmallArray<VelocityObstacle::ObstaclePolygon, 4>>::Write(BSPathingStreamWrite &, BSTSmallArray<VelocityObstacle::ObstaclePolygon, 4> const &);
template bool BSPathingStream::Trait<VelocityObstacle::ObstaclePolygon>::Write(BSPathingStreamWrite &, VelocityObstacle::ObstaclePolygon const &);
template BSTArrayConstIterator<VelocityObstacle::ObstaclePolygon> BSTArray<VelocityObstacle::ObstaclePolygon, BSTSmallArrayHeapAllocator<672>>::begin() const;
template BSTArrayConstIterator<VelocityObstacle::ObstaclePolygon> BSTArray<VelocityObstacle::ObstaclePolygon, BSTSmallArrayHeapAllocator<672>>::end() const;

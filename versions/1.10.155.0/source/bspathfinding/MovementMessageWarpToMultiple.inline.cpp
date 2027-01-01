// The inline functions and templates of headers that the original's compiler wrote out for MovementMessageWarpToMultiple.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bspathingstreamhelper.h"
#include "bspathfinding/bstpathingfactory.h"
#include "bspathfinding/movementmessage.h"
#include "bspathfinding/movementmessagewarptolocation.h"
#include "bspathfinding/movementmessagewarptomultiple.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

template unsigned int BSTArray<MovementMessageWarpToLocation, BSTArrayHeapAllocator>::Add<BSPathingLocation const &, NiPoint3 const &>(BSPathingLocation const &, NiPoint3 const &);
template void BSTArray<MovementMessageWarpToLocation, BSTArrayHeapAllocator>::ConstructItems<BSPathingLocation const &, NiPoint3 const &>(unsigned int, unsigned int, BSPathingLocation const &, NiPoint3 const &);
template bool BSPathingStreamRead::Read<BSTArray<MovementMessageWarpToLocation, BSTArrayHeapAllocator>>(BSTArray<MovementMessageWarpToLocation, BSTArrayHeapAllocator> &);
template bool BSPathingStreamWrite::Write<BSTArray<MovementMessageWarpToLocation, BSTArrayHeapAllocator>>(BSTArray<MovementMessageWarpToLocation, BSTArrayHeapAllocator> const &);
template AutoRegisterCreator<MovementMessageWarpToMultiple, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterCreator<MovementMessageWarpToMultiple, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementMessageWarpToMultiple, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterFactory<BSTDerivedCreator<MovementMessageWarpToMultiple, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>(unsigned int const &);
template AutoRegisterPathing<MovementMessageWarpToMultiple, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterPathing<MovementMessageWarpToMultiple, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>(unsigned int);
template BSTArray<MovementMessageWarpToLocation, BSTArrayHeapAllocator>::BSTArray();
template BSTDerivedCreator<MovementMessageWarpToMultiple, MovementMessage>::BSTDerivedCreator();
template AutoRegisterCreator<MovementMessageWarpToMultiple, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterCreator<MovementMessageWarpToMultiple, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>();
template AutoRegisterFactory<BSTDerivedCreator<MovementMessageWarpToMultiple, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterFactory<BSTDerivedCreator<MovementMessageWarpToMultiple, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>();
template AutoRegisterPathing<MovementMessageWarpToMultiple, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterPathing<MovementMessageWarpToMultiple, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>();
template BSTArray<MovementMessageWarpToLocation, BSTArrayHeapAllocator>::~BSTArray();
template BSTDerivedCreator<MovementMessageWarpToMultiple, MovementMessage>::~BSTDerivedCreator();
template MovementMessageWarpToLocation & BSTArray<MovementMessageWarpToLocation, BSTArrayHeapAllocator>::operator[](unsigned int);
template unsigned int BSTArray<MovementMessageWarpToLocation, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<MovementMessageWarpToLocation, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<MovementMessageWarpToLocation, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTDerivedCreator<MovementMessageWarpToMultiple, MovementMessage>::Destroy(MovementMessage const *) const;
template void BSTArray<MovementMessageWarpToLocation, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSPathingStream::Trait<BSTArray<MovementMessageWarpToLocation, BSTArrayHeapAllocator>>::Read(BSPathingStreamRead &, BSTArray<MovementMessageWarpToLocation, BSTArrayHeapAllocator> &);
template bool BSPathingStream::Trait<MovementMessageWarpToLocation>::Read(BSPathingStreamRead &, MovementMessageWarpToLocation &);
template bool BSTArray<MovementMessageWarpToLocation, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSPathingStream::Trait<BSTArray<MovementMessageWarpToLocation, BSTArrayHeapAllocator>>::Write(BSPathingStreamWrite &, BSTArray<MovementMessageWarpToLocation, BSTArrayHeapAllocator> const &);
template bool BSPathingStream::Trait<MovementMessageWarpToLocation>::Write(BSPathingStreamWrite &, MovementMessageWarpToLocation const &);

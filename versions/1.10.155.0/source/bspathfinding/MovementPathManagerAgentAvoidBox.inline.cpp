// The inline functions and templates of headers that the original's compiler wrote out for MovementPathManagerAgentAvoidBox.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bststatichashmap.h"
#include "bspathfinding/bspathingdoor.h"
#include "bspathfinding/bspathinglockdata.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bstpathingfactory.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementavoidboxmanager.h"
#include "bspathfinding/movementmessage.h"
#include "bspathfinding/movementmessageactivatedoor.h"
#include "bspathfinding/movementpathmanageragentavoidbox.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"

template BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<MovementMessageActivateDoor, BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>::operator!=<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<BSPathingLockData> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSPathingLockData> const *, 64, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingLockData> const *, BSTScatterTableDefaultKVStorage>>, 64>>::GetAt<IBSTCreator<BSPathingLockData> const *>(BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingLockData> const *, BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, IBSTCreator<BSPathingLockData> const *&) const;
template bool BSPathingStreamRead::ReadEnum<MovementPathManagerAgentAvoidBox::STATE>(MovementPathManagerAgentAvoidBox::STATE &);
template bool BSPathingStreamWrite::WriteEnum<MovementPathManagerAgentAvoidBox::STATE>(MovementPathManagerAgentAvoidBox::STATE);
template AutoRegisterCreator<MovementPathManagerAgentAvoidBox, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator<MovementPathManagerAgentAvoidBox, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerAgentAvoidBox, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerAgentAvoidBox, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>(BSFixedString const &);
template AutoRegisterMovementAgentCreator<MovementPathManagerAgentAvoidBox>::AutoRegisterMovementAgentCreator(BSFixedString const &, unsigned char);
template BSTDerivedCreator<MovementPathManagerAgentAvoidBox, MovementAgent>::BSTDerivedCreator();
template BSTSmartPointer<MovementMessageActivateDoor, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(MovementMessageActivateDoor *);
template AutoRegisterCreator<MovementPathManagerAgentAvoidBox, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator<MovementPathManagerAgentAvoidBox, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>();
template AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerAgentAvoidBox, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerAgentAvoidBox, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>();
template AutoRegisterMovementAgentCreator<MovementPathManagerAgentAvoidBox>::~AutoRegisterMovementAgentCreator();
template BSTDerivedCreator<MovementPathManagerAgentAvoidBox, MovementAgent>::~BSTDerivedCreator();
template BSTSmartPointer<MovementMessageActivateDoor, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount>::operator=(BSPathingLockData *);
template BSPathingLockData * BSTCreateFactoryManager<unsigned int, BSPathingLockData, 64>::Create(unsigned int const &);
template MovementAgent * BSTDerivedCreator<MovementPathManagerAgentAvoidBox, MovementAgent>::Create() const;
template void BSTDerivedCreator<MovementPathManagerAgentAvoidBox, MovementAgent>::Destroy(MovementAgent const *) const;
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, IBSTCreator<BSPathingLockData> const *, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSPathingLockData> const *, 64, BSTScatterTableDefaultHashPolicy>::ScatterTableType<unsigned int, IBSTCreator<BSPathingLockData> const *>>>::GetAt(unsigned int const &, IBSTCreator<BSPathingLockData> const *&) const;
template BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingLockData> const *, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<BSPathingLockData> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSPathingLockData> const *, 64, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingLockData> const *, BSTScatterTableDefaultKVStorage>>, 64>>::GetAt(BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingLockData> const *, BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, IBSTCreator<BSPathingLockData> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSPathingLockData> const *, 64, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingLockData> const *, BSTScatterTableDefaultKVStorage>>, 64>>::GetAtImpl(unsigned int const &, IBSTCreator<BSPathingLockData> const *&) const;
template IBSTCreator<BSPathingLockData> const * BSTFactoryManager<unsigned int, IBSTCreator<BSPathingLockData>, 64, BSTSingletonImplicit>::GetFactory(unsigned int const &);
template BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingLockData> const *, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<BSPathingLockData> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSPathingLockData> const *, 64, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingLockData> const *, BSTScatterTableDefaultKVStorage>>, 64>>::HashToEntry(BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingLockData> const *, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template bool BSTSingletonSDMBase<BSTSDMTraits<MovementAvoidBoxManager, BSTSingletonSDMOpStaticBuffer<MovementAvoidBoxManager>>>::QInitialized();
template bool BSTPathingFactoryManager<BSPathingLockData, BSTSmartPointerIntrusiveRefCount, 64>::Read(BSPathingStreamRead &, BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> &);
template void BSTSmartPointerIntrusiveRefCount<MovementMessageActivateDoor>::Release(MovementMessageActivateDoor *);
template bool BSTPathingFactoryManager<BSPathingLockData, BSTSmartPointerIntrusiveRefCount, 64>::Write(BSPathingStreamWrite &, BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> const &);

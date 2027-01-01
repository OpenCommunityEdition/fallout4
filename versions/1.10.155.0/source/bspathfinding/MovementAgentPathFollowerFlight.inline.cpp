// The inline functions and templates of headers that the original's compiler wrote out for MovementAgentPathFollowerFlight.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) IMovementQueryFlight;

#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/imovementqueryflight.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementagentpathfollowerflight.h"
#include "bspathfinding/movementmessage.h"
#include "bspathfinding/movementmessagewarptolocation.h"
#include "bspathfinding/movementmodifiers.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

template BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<MovementMessageWarpToLocation, BSTSmartPointerIntrusiveRefCount> const &);
template bool BSPathingStreamRead::ReadEnum<MovementAgentPathFollowerFlight::PATH_FOLLOWER_STATE>(MovementAgentPathFollowerFlight::PATH_FOLLOWER_STATE &);
template bool BSPathingStreamWrite::WriteEnum<MovementAgentPathFollowerFlight::PATH_FOLLOWER_STATE>(MovementAgentPathFollowerFlight::PATH_FOLLOWER_STATE);
template AutoRegisterCreator<MovementAgentPathFollowerFlight, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator<MovementAgentPathFollowerFlight, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementAgentPathFollowerFlight, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory<BSTDerivedCreator<MovementAgentPathFollowerFlight, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>(BSFixedString const &);
template AutoRegisterMovementAgentCreator<MovementAgentPathFollowerFlight>::AutoRegisterMovementAgentCreator(BSFixedString const &, unsigned char);
template BSTDerivedCreator<MovementAgentPathFollowerFlight, MovementAgent>::BSTDerivedCreator();
template BSTSmartPointer<MovementMessageWarpToLocation, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(MovementMessageWarpToLocation *);
template WeightedModifier<NiPoint3>::WeightedModifier(NiPoint3 const &);
template AutoRegisterCreator<MovementAgentPathFollowerFlight, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator<MovementAgentPathFollowerFlight, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>();
template AutoRegisterFactory<BSTDerivedCreator<MovementAgentPathFollowerFlight, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory<BSTDerivedCreator<MovementAgentPathFollowerFlight, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>();
template AutoRegisterMovementAgentCreator<MovementAgentPathFollowerFlight>::~AutoRegisterMovementAgentCreator();
template BSTDerivedCreator<MovementAgentPathFollowerFlight, MovementAgent>::~BSTDerivedCreator();
template BSTSmartPointer<MovementMessageWarpToLocation, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template MovementMessageWarpToLocation * BSTSmartPointerIntrusiveRefCount<MovementMessageWarpToLocation>::Acquire(MovementMessageWarpToLocation *);
template MovementAgent * BSTDerivedCreator<MovementAgentPathFollowerFlight, MovementAgent>::Create() const;
template void BSTDerivedCreator<MovementAgentPathFollowerFlight, MovementAgent>::Destroy(MovementAgent const *) const;
template void BSTSmartPointerIntrusiveRefCount<MovementMessageWarpToLocation>::Release(MovementMessageWarpToLocation *);

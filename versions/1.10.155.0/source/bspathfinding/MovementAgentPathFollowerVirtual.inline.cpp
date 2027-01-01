// The inline functions and templates of headers that the original's compiler wrote out for MovementAgentPathFollowerVirtual.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSPathingActorAttributes;

#include "bspathfinding/bspathingactorattributes.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementagentpathfollowervirtual.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"

template bool BSPathingStreamRead::ReadEnum<MovementAgentPathFollowerVirtual::PATH_FOLLOWER_STATE>(MovementAgentPathFollowerVirtual::PATH_FOLLOWER_STATE &);
template bool BSPathingStreamWrite::WriteEnum<MovementAgentPathFollowerVirtual::PATH_FOLLOWER_STATE>(MovementAgentPathFollowerVirtual::PATH_FOLLOWER_STATE);
template AutoRegisterCreator<MovementAgentPathFollowerVirtual, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator<MovementAgentPathFollowerVirtual, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementAgentPathFollowerVirtual, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory<BSTDerivedCreator<MovementAgentPathFollowerVirtual, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>(BSFixedString const &);
template AutoRegisterMovementAgentCreator<MovementAgentPathFollowerVirtual>::AutoRegisterMovementAgentCreator(BSFixedString const &, unsigned char);
template BSTDerivedCreator<MovementAgentPathFollowerVirtual, MovementAgent>::BSTDerivedCreator();
template AutoRegisterCreator<MovementAgentPathFollowerVirtual, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator<MovementAgentPathFollowerVirtual, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>();
template AutoRegisterFactory<BSTDerivedCreator<MovementAgentPathFollowerVirtual, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory<BSTDerivedCreator<MovementAgentPathFollowerVirtual, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>();
template AutoRegisterMovementAgentCreator<MovementAgentPathFollowerVirtual>::~AutoRegisterMovementAgentCreator();
template BSTDerivedCreator<MovementAgentPathFollowerVirtual, MovementAgent>::~BSTDerivedCreator();
template MovementAgent * BSTDerivedCreator<MovementAgentPathFollowerVirtual, MovementAgent>::Create() const;
template void BSTDerivedCreator<MovementAgentPathFollowerVirtual, MovementAgent>::Destroy(MovementAgent const *) const;

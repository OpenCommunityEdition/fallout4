// The inline functions and templates of headers that the original's compiler wrote out for MovementPlannerAgentWarp.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) IMovementSetWarp;
class __declspec(dllexport) MovementPlannerAgentWarp;
class __declspec(dllexport) BSVirtualPathingNode;
class __declspec(dllexport) BSPathingActorAttributes;
class __declspec(dllexport) BSPathingRequest;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/bspathingactorattributes.h"
#include "bspathfinding/bspathingavoidnode.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bsvirtualpathingnode.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/movementmessage.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/movement/movementplanneragentwarp.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

template bool BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount>::operator==<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template bool BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount>::operator!=<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template unsigned int BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::Add<NiPoint3 const &, float, float, BSPathingAvoidNode::AVOID_NODE_TYPE>(NiPoint3 const &, float, float, BSPathingAvoidNode::AVOID_NODE_TYPE);
template void BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::ConstructItems<NiPoint3 const &, float, float, BSPathingAvoidNode::AVOID_NODE_TYPE>(unsigned int, unsigned int, NiPoint3 const &, float, float, BSPathingAvoidNode::AVOID_NODE_TYPE);
template bool BSPathingStreamRead::ReadEnum<MovementPlannerAgentWarp::STATE>(MovementPlannerAgentWarp::STATE &);
template bool BSPathingStreamWrite::WriteEnum<MovementPlannerAgentWarp::STATE>(MovementPlannerAgentWarp::STATE);
template AutoRegisterCreator<MovementPlannerAgentWarp, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterMovementAgentCreator<MovementPlannerAgentWarp>::AutoRegisterMovementAgentCreator(BSFixedString const &, unsigned char);
template BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>::BSTDerivedCreator();
template AutoRegisterCreator<MovementPlannerAgentWarp, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory();
template AutoRegisterMovementAgentCreator<MovementPlannerAgentWarp>::~AutoRegisterMovementAgentCreator();
template BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>::~BSTDerivedCreator();
template BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount> &&);
template BSVirtualPathingNode const & BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112>>::operator[](unsigned int) const;
template BSPathingRequest & BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template MovementAgent * BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>::Create() const;
template void BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>::Destroy(MovementAgent const *) const;

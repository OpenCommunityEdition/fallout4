// The inline functions and templates of headers that the original's compiler wrote out for MovementPathManagerAgentStaticAvoider.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) MovementErrorTracker;

#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bspathfinding/bspathingavoidnode.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bspathingstreamhelper.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementerror.h"
#include "bspathfinding/movementmessage.h"
#include "bspathfinding/movementmessageblocked.h"
#include "bspathfinding/movementpathmanageragentstaticavoider.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"

template BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<MovementMessageBlocked, BSTSmartPointerIntrusiveRefCount> const &);
template bool BSPathingStreamRead::Read<BSTSmallArray<BSPathingAvoidNode, 1>>(BSTSmallArray<BSPathingAvoidNode, 1> &);
template bool BSPathingStreamRead::ReadEnum<MovementPathManagerAgentStaticAvoider::STATE>(MovementPathManagerAgentStaticAvoider::STATE &);
template bool BSPathingStreamWrite::Write<BSTSmallArray<BSPathingAvoidNode, 1>>(BSTSmallArray<BSPathingAvoidNode, 1> const &);
template bool BSPathingStreamWrite::WriteEnum<MovementPathManagerAgentStaticAvoider::STATE>(MovementPathManagerAgentStaticAvoider::STATE);
template AutoRegisterCreator<MovementPathManagerAgentStaticAvoider, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator<MovementPathManagerAgentStaticAvoider, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerAgentStaticAvoider, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerAgentStaticAvoider, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>(BSFixedString const &);
template AutoRegisterMovementAgentCreator<MovementPathManagerAgentStaticAvoider>::AutoRegisterMovementAgentCreator(BSFixedString const &, unsigned char);
template BSTArray<BSPathingAvoidNode, BSTSmallArrayHeapAllocator<36>>::BSTArray<BSPathingAvoidNode, BSTSmallArrayHeapAllocator<36>>();
template BSTDerivedCreator<MovementPathManagerAgentStaticAvoider, MovementAgent>::BSTDerivedCreator();
template BSTSmallArray<BSPathingAvoidNode, 1>::BSTSmallArray();
template AutoRegisterCreator<MovementPathManagerAgentStaticAvoider, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator<MovementPathManagerAgentStaticAvoider, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>();
template AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerAgentStaticAvoider, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerAgentStaticAvoider, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>();
template AutoRegisterMovementAgentCreator<MovementPathManagerAgentStaticAvoider>::~AutoRegisterMovementAgentCreator();
template BSTArray<BSPathingAvoidNode, BSTSmallArrayHeapAllocator<36>>::~BSTArray<BSPathingAvoidNode, BSTSmallArrayHeapAllocator<36>>();
template BSTDerivedCreator<MovementPathManagerAgentStaticAvoider, MovementAgent>::~BSTDerivedCreator();
template BSPathingAvoidNode & BSTArray<BSPathingAvoidNode, BSTSmallArrayHeapAllocator<36>>::operator[](unsigned int);
template BSPathingAvoidNode const & BSTArray<BSPathingAvoidNode, BSTSmallArrayHeapAllocator<36>>::operator[](unsigned int) const;
template unsigned int BSTArray<BSPathingAvoidNode, BSTSmallArrayHeapAllocator<36>>::AddUninitialized();
template void BSTArray<BSPathingAvoidNode, BSTSmallArrayHeapAllocator<36>>::Clear(bool);
template MovementAgent * BSTDerivedCreator<MovementPathManagerAgentStaticAvoider, MovementAgent>::Create() const;
template void BSTDerivedCreator<MovementPathManagerAgentStaticAvoider, MovementAgent>::Destroy(MovementAgent const *) const;
template void BSTArray<BSPathingAvoidNode, BSTSmallArrayHeapAllocator<36>>::DestructItems(unsigned int, unsigned int);
template bool BSPathingStream::Trait<BSTArray<BSPathingAvoidNode, BSTSmallArrayHeapAllocator<36>>>::Read(BSPathingStreamRead &, BSTArray<BSPathingAvoidNode, BSTSmallArrayHeapAllocator<36>> &);
template bool BSPathingStream::Trait<BSTSmallArray<BSPathingAvoidNode, 1>>::Read(BSPathingStreamRead &, BSTSmallArray<BSPathingAvoidNode, 1> &);
template bool BSPathingStream::Trait<BSPathingAvoidNode>::Read(BSPathingStreamRead &, BSPathingAvoidNode &);
template bool BSPathingStream::Trait<BSTArray<BSPathingAvoidNode, BSTSmallArrayHeapAllocator<36>>>::Write(BSPathingStreamWrite &, BSTArray<BSPathingAvoidNode, BSTSmallArrayHeapAllocator<36>> const &);
template bool BSPathingStream::Trait<BSTSmallArray<BSPathingAvoidNode, 1>>::Write(BSPathingStreamWrite &, BSTSmallArray<BSPathingAvoidNode, 1> const &);
template bool BSPathingStream::Trait<BSPathingAvoidNode>::Write(BSPathingStreamWrite &, BSPathingAvoidNode const &);

#ifdef BETAVERSION
template MovementErrorFrame const & BSTArray<MovementErrorFrame, BSTArrayHeapAllocator>::operator[](unsigned int) const;
#endif

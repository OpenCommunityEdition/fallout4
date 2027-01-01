// The inline functions and templates of headers that the original's compiler wrote out for MovementControllerNPC.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) IMovementDirectControl;
class __declspec(dllexport) IMovementMessageInterface;
class __declspec(dllexport) IMovementMotionDrivenControl;
class __declspec(dllexport) IMovementPlannerDirectControl;
class __declspec(dllexport) IMovementQueryAnimDeltas;
class __declspec(dllexport) IMovementSelectIdle;
class __declspec(dllexport) MovementControllerAI;
class __declspec(dllexport) IMovementSetSprinting;
class __declspec(dllexport) MovementCorrection;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bststatichashmap.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bspathingstreamhelper.h"
#include "bspathfinding/bstpathingfactory.h"
#include "bspathfinding/idleselectionmovementdata.h"
#include "bspathfinding/imovementmessageinterface.h"
#include "bspathfinding/imovementmotiondrivencontrol.h"
#include "bspathfinding/imovementqueryanimdeltas.h"
#include "bspathfinding/imovementquerytweener.h"
#include "bspathfinding/imovementselectidle.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementarbiter.h"
#include "bspathfinding/movementcontrollerai.h"
#include "bspathfinding/movementcorrection.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/movementmessage.h"
#include "bspathfinding/movementmessageplayidle.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstpointerandflags.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aiprocess.h"
#include "game/ai/movement/imovementdirectcontrol.h"
#include "game/ai/movement/imovementplannerdirectcontrol.h"
#include "game/ai/movement/movementcontrollernpc.h"
#include "game/ai/movement/movementcontrollernpc.local.h"
#include "game/ai/movement/movementcontrollernpcsetdescriptions.h"
#include "game/ai/movement/movementhandleragentsprintactiontrigger.h"
#include "shared/misc/lipsynchanimdb.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

// A constructor that is a template, used for an object of the same type, cannot be named in an explicit instantiation.
template <class Object>
Object EmitCopy(const Object &aOther) {
    return aOther;
}

template BSTArray<OptWarpToMessage, BSScrapArrayAllocator>::BSTArray(BSTArray<OptWarpToMessage, BSTArrayHeapAllocator> const &);
template BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::BSTArray(BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> const &);
template BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> EmitCopy<BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount>>(const BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> &);
template void BSTArray<OptWarpToMessage, BSScrapArrayAllocator>::ConstructItems<OptWarpToMessage const &>(unsigned int, unsigned int, OptWarpToMessage const &);
template void BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::ConstructItems<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount> const &>(unsigned int, unsigned int, BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ConstructItems<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount> const &>(unsigned int, unsigned int, BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount> const &);
template void MovementControllerAI::ForEachAgent<SaveAgent>(SaveAgent const &) const;
template void MovementControllerAI::ForEachArbiter<SaveArbiter>(SaveArbiter &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<MovementAgent> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementAgent> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementAgent> const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::GetAt<IBSTCreator<MovementAgent> const *>(BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementAgent> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, IBSTCreator<MovementAgent> const *&) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::GetAt<IBSTCreator<MovementArbiter> const *>(BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, IBSTCreator<MovementArbiter> const *&) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<MovementMessage> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<MovementMessage> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<MovementMessage> const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::GetAt<IBSTCreator<MovementMessage> const *>(BSTScatterTableEntry<unsigned int, IBSTCreator<MovementMessage> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, IBSTCreator<MovementMessage> const *&) const;
template IMovementQueryTweener * MovementControllerAI::GetInterface<IMovementQueryTweener>();
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, IBSTCreator<MovementMessage> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<MovementMessage> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<MovementMessage> const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::KillTable<void (unsigned int const &, IBSTCreator<MovementMessage> const *const &)>(void (&)(unsigned int const &, IBSTCreator<MovementMessage> const *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::KillTable<void (BSFixedString const &, IBSTCreator<MovementArbiter> const *const &)>(void (&)(BSFixedString const &, IBSTCreator<MovementArbiter> const *const &), bool);
template bool BSPathingStreamRead::Read<BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>>(BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> &);
template bool BSPathingStreamRead::ReadEnum<MovementControllerNPC::MOVEMENT_TYPE>(MovementControllerNPC::MOVEMENT_TYPE &);
template bool BSPathingStreamWrite::Write<BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>>(BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator> const &);
template bool BSPathingStreamWrite::Write<BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>>(BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> const &);
template bool BSPathingStreamWrite::WriteEnum<MovementControllerNPC::MOVEMENT_TYPE>(MovementControllerNPC::MOVEMENT_TYPE);
template BSScrapArray<OptWarpToMessage>::BSScrapArray();
template BSScrapArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>>::BSScrapArray();
template BSTArray<OptWarpToMessage, BSScrapArrayAllocator>::BSTArray();
template BSTArray<OptWarpToMessage, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<OptWarpToMessage>::BSTArrayConstIterator(OptWarpToMessage const *);
template BSTArrayConstIterator<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount> const *);
template BSTArrayConstIterator<MovementControllerAI::ActiveAgentSmartPtr>::BSTArrayConstIterator(MovementControllerAI::ActiveAgentSmartPtr const *);
template BSTArrayConstIterator<MovementControllerAI::ActiveArbiterSmartPtr>::BSTArrayConstIterator(MovementControllerAI::ActiveArbiterSmartPtr const *);
template BSTFactoryManager<unsigned int, IBSTCreator<MovementMessage>, 64, ::BSTSingletonImplicit>::BSTFactoryManager();
template BSTFactoryManager<BSFixedString, IBSTCreator<MovementArbiter>, 32, ::BSTSingletonImplicit>::BSTFactoryManager();
template BSTHashMap<unsigned int, IBSTCreator<MovementMessage> const *, BSTStaticHashMapBase<unsigned int, IBSTCreator<MovementMessage> const *, 64, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType>::BSTHashMap();
template BSTHashMap<BSFixedString, IBSTCreator<MovementArbiter> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, IBSTCreator<MovementMessage> const *, BSTStaticHashMapBase<unsigned int, IBSTCreator<MovementMessage> const *, 64, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<unsigned int, IBSTCreator<MovementMessage> const *>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, IBSTCreator<MovementArbiter> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<MovementArbiter> const *>>>::BSTHashMapBase();
template BSTObjectArena<IdleResultMovementData, BSTObjectArenaScrapAlignAlloc<16>, 32>::BSTObjectArena();
template BSTScatterTable<unsigned int, IBSTCreator<MovementMessage> const *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, BSTStaticHashMapBase<unsigned int, IBSTCreator<MovementMessage> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator, 64>::BSTScatterTable();
template BSTScatterTable<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator, 32>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, IBSTCreator<MovementMessage> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<MovementMessage> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<MovementMessage> const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::BSTScatterTableBase();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<MovementMessage> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<MovementMessage> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<MovementMessage> const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::BSTScatterTableKernel();
template BSTSingletonImplicit<BSTFactoryManager<unsigned int, IBSTCreator<MovementMessage>, 64, ::BSTSingletonImplicit>>::BSTSingletonImplicit();
template BSTSingletonImplicit<BSTFactoryManager<BSFixedString, IBSTCreator<MovementArbiter>, 32, ::BSTSingletonImplicit>>::BSTSingletonImplicit();
template BSTSmartPointer<MovementAgent, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<MovementArbiter, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<MovementMessagePlayIdle, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTStaticHashMap<unsigned int, IBSTCreator<MovementMessage> const *, 64, ::BSTScatterTableDefaultHashPolicy>::BSTStaticHashMap();
template BSTStaticHashMap<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, ::BSTScatterTableDefaultHashPolicy>::BSTStaticHashMap();
template BSTStaticHashMapBase<unsigned int, IBSTCreator<MovementMessage> const *, 64, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<unsigned int, IBSTCreator<MovementMessage> const *>::ScatterTableType();
template BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<MovementArbiter> const *>::ScatterTableType();
template BSTObjectArena<IdleResultMovementData, BSTObjectArenaScrapAlignAlloc<16>, 32>::Page::Page(BSTObjectArena<IdleResultMovementData, BSTObjectArenaScrapAlignAlloc<16>, 32>::Page **&);
template BSTArray<OptWarpToMessage, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<OptWarpToMessage, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<OptWarpToMessage>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<MovementControllerAI::ActiveAgentSmartPtr>::~BSTArrayConstIterator();
template BSTArrayConstIterator<MovementControllerAI::ActiveArbiterSmartPtr>::~BSTArrayConstIterator();
template BSTFactoryManager<unsigned int, IBSTCreator<MovementMessage>, 64, ::BSTSingletonImplicit>::~BSTFactoryManager();
template BSTFactoryManager<BSFixedString, IBSTCreator<MovementArbiter>, 32, ::BSTSingletonImplicit>::~BSTFactoryManager();
template BSTHashMap<unsigned int, IBSTCreator<MovementMessage> const *, BSTStaticHashMapBase<unsigned int, IBSTCreator<MovementMessage> const *, 64, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType>::~BSTHashMap();
template BSTHashMap<BSFixedString, IBSTCreator<MovementArbiter> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, IBSTCreator<MovementMessage> const *, BSTStaticHashMapBase<unsigned int, IBSTCreator<MovementMessage> const *, 64, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<unsigned int, IBSTCreator<MovementMessage> const *>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, IBSTCreator<MovementArbiter> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<MovementArbiter> const *>>>::~BSTHashMapBase();
template BSTObjectArena<IdleResultMovementData, BSTObjectArenaScrapAlignAlloc<16>, 32>::~BSTObjectArena();
template BSTScatterTable<unsigned int, IBSTCreator<MovementMessage> const *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, BSTStaticHashMapBase<unsigned int, IBSTCreator<MovementMessage> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator, 64>::~BSTScatterTable();
template BSTScatterTable<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator, 32>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, IBSTCreator<MovementMessage> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<MovementMessage> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<MovementMessage> const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::~BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<MovementArbiter> const *>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableEntry<unsigned int, IBSTCreator<MovementMessage> const *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<MovementMessage> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<MovementMessage> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<MovementMessage> const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::~BSTScatterTableKernel();
template BSTSingletonImplicit<BSTFactoryManager<unsigned int, IBSTCreator<MovementMessage>, 64, ::BSTSingletonImplicit>>::~BSTSingletonImplicit();
template BSTSingletonImplicit<BSTFactoryManager<BSFixedString, IBSTCreator<MovementArbiter>, 32, ::BSTSingletonImplicit>>::~BSTSingletonImplicit();
template BSTSmartPointer<MovementAgent, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<MovementArbiter, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<MovementMessagePlayIdle, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTStaticHashMap<unsigned int, IBSTCreator<MovementMessage> const *, 64, ::BSTScatterTableDefaultHashPolicy>::~BSTStaticHashMap();
template BSTStaticHashMap<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, ::BSTScatterTableDefaultHashPolicy>::~BSTStaticHashMap();
template BSTStaticHashMapBase<unsigned int, IBSTCreator<MovementMessage> const *, 64, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<unsigned int, IBSTCreator<MovementMessage> const *>::~ScatterTableType();
template BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<MovementArbiter> const *>::~ScatterTableType();
template BSTSmartPointer<MovementAgent, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<MovementAgent, ::BSTSmartPointerIntrusiveRefCount>::operator=(MovementAgent *);
template BSTSmartPointer<MovementArbiter, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<MovementArbiter, ::BSTSmartPointerIntrusiveRefCount>::operator=(MovementArbiter *);
template BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>::operator=(MovementMessage *);
template BSTSmartPointer<MovementMessagePlayIdle, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<MovementMessagePlayIdle, ::BSTSmartPointerIntrusiveRefCount>::operator=(MovementMessagePlayIdle *);
template bool BSTSmartPointer<MovementAgent, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<MovementArbiter, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<MovementMessagePlayIdle, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<MovementMessagePlayIdle, ::BSTSmartPointerIntrusiveRefCount>::operator==(MovementMessagePlayIdle const *) const;
template bool BSTArrayConstIterator<OptWarpToMessage>::operator!=(BSTArrayConstIterator<OptWarpToMessage> const &) const;
template bool BSTArrayConstIterator<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>>::operator!=(BSTArrayConstIterator<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>> const &) const;
template bool BSTArrayConstIterator<MovementControllerAI::ActiveAgentSmartPtr>::operator!=(BSTArrayConstIterator<MovementControllerAI::ActiveAgentSmartPtr> const &) const;
template bool BSTArrayConstIterator<MovementControllerAI::ActiveArbiterSmartPtr>::operator!=(BSTArrayConstIterator<MovementControllerAI::ActiveArbiterSmartPtr> const &) const;
template bool BSTSmartPointer<MovementMessagePlayIdle, ::BSTSmartPointerIntrusiveRefCount>::operator!=(MovementMessagePlayIdle const *) const;
template OptWarpToMessage & BSTArray<OptWarpToMessage, BSScrapArrayAllocator>::operator[](unsigned int);
template OptWarpToMessage const & BSTArray<OptWarpToMessage, BSScrapArrayAllocator>::operator[](unsigned int) const;
template OptWarpToMessage & BSTArray<OptWarpToMessage, BSTArrayHeapAllocator>::operator[](unsigned int);
template OptWarpToMessage const & BSTArray<OptWarpToMessage, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount> & BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::operator[](unsigned int);
template BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount> const & BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount> & BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount> const & BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template struct EmitConversion<BSTPointerAndFlags<BSTSmartPointer<MovementAgent, ::BSTSmartPointerIntrusiveRefCount>, 1>, MovementAgent *>;
template struct EmitConversion<BSTPointerAndFlags<BSTSmartPointer<MovementArbiter, ::BSTSmartPointerIntrusiveRefCount>, 1>, MovementArbiter *>;
template MovementAgent * BSTSmartPointer<MovementAgent, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template MovementArbiter * BSTSmartPointer<MovementArbiter, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template MovementMessagePlayIdle * BSTSmartPointer<MovementMessagePlayIdle, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template OptWarpToMessage const & BSTArrayConstIterator<OptWarpToMessage>::operator*() const;
template BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount> const & BSTArrayConstIterator<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>>::operator*() const;
template MovementControllerAI::ActiveAgentSmartPtr const & BSTArrayConstIterator<MovementControllerAI::ActiveAgentSmartPtr>::operator*() const;
template MovementControllerAI::ActiveArbiterSmartPtr const & BSTArrayConstIterator<MovementControllerAI::ActiveArbiterSmartPtr>::operator*() const;
template MovementMessage & BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template MovementMessagePlayIdle & BSTSmartPointer<MovementMessagePlayIdle, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template BSTArrayConstIterator<OptWarpToMessage> & BSTArrayConstIterator<OptWarpToMessage>::operator++();
template BSTArrayConstIterator<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>> & BSTArrayConstIterator<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>>::operator++();
template BSTArrayConstIterator<MovementControllerAI::ActiveAgentSmartPtr> & BSTArrayConstIterator<MovementControllerAI::ActiveAgentSmartPtr>::operator++();
template BSTArrayConstIterator<MovementControllerAI::ActiveArbiterSmartPtr> & BSTArrayConstIterator<MovementControllerAI::ActiveArbiterSmartPtr>::operator++();
template MovementAgent * BSTSmartPointerIntrusiveRefCount<MovementAgent>::Acquire(MovementAgent *);
template MovementArbiter * BSTSmartPointerIntrusiveRefCount<MovementArbiter>::Acquire(MovementArbiter *);
template MovementMessage * BSTSmartPointerIntrusiveRefCount<MovementMessage>::Acquire(MovementMessage *);
template MovementMessagePlayIdle * BSTSmartPointerIntrusiveRefCount<MovementMessagePlayIdle>::Acquire(MovementMessagePlayIdle *);
template unsigned int BSTArray<OptWarpToMessage, BSScrapArrayAllocator>::Add(OptWarpToMessage const &);
template unsigned int BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::Add(BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Add(BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int BSTObjectArena<IdleResultMovementData, BSTObjectArenaScrapAlignAlloc<16>, 32>::Add(IdleResultMovementData const &);
template unsigned int BSTArray<OptWarpToMessage, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<OptWarpToMessage, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<OptWarpToMessage, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<OptWarpToMessage, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTObjectArena<IdleResultMovementData, BSTObjectArenaScrapAlignAlloc<16>, 32>::Clear(bool);
template void BSTObjectArena<IdleResultMovementData, BSTObjectArenaScrapAlignAlloc<16>, 32>::ClearFront(bool);
template void BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template MovementMessage * BSTCreateFactoryManager<unsigned int, MovementMessage, 64>::Create(unsigned int const &);
template MovementAgent * BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>::Create(BSFixedString const &);
template MovementArbiter * BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>::Create(BSFixedString const &);
template void StaticAllocator<BSTScatterTableEntry<unsigned int, IBSTCreator<MovementMessage> const *, ::BSTScatterTableDefaultKVStorage>, 64>::Deallocate(BSTScatterTableEntry<unsigned int, IBSTCreator<MovementMessage> const *, ::BSTScatterTableDefaultKVStorage> *) const;
template void StaticAllocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage>, 32>::Deallocate(BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<MovementMessage> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<MovementMessage> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<MovementMessage> const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::DestructEntry(BSTScatterTableEntry<unsigned int, IBSTCreator<MovementMessage> const *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::DestructEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<OptWarpToMessage, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<OptWarpToMessage, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, IBSTCreator<MovementMessage> const *, BSTStaticHashMapBase<unsigned int, IBSTCreator<MovementMessage> const *, 64, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<unsigned int, IBSTCreator<MovementMessage> const *>>>::GetAt(unsigned int const &, IBSTCreator<MovementMessage> const *&) const;
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, IBSTCreator<MovementAgent> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementAgent> const *, 64, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<MovementAgent> const *>>>::GetAt(BSFixedString const &, IBSTCreator<MovementAgent> const *&) const;
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, IBSTCreator<MovementArbiter> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<MovementArbiter> const *>>>::GetAt(BSFixedString const &, IBSTCreator<MovementArbiter> const *&) const;
template BSTScatterTableEntry<unsigned int, IBSTCreator<MovementMessage> const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<MovementMessage> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<MovementMessage> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<MovementMessage> const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::GetAt(BSTScatterTableEntry<unsigned int, IBSTCreator<MovementMessage> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementAgent> const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<MovementAgent> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementAgent> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementAgent> const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::GetAt(BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementAgent> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &) const;
template BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::GetAt(BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, IBSTCreator<MovementMessage> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<MovementMessage> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<MovementMessage> const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::GetAtImpl(unsigned int const &, IBSTCreator<MovementMessage> const *&) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<MovementAgent> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementAgent> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementAgent> const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::GetAtImpl(BSFixedString const &, IBSTCreator<MovementAgent> const *&) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::GetAtImpl(BSFixedString const &, IBSTCreator<MovementArbiter> const *&) const;
template IBSTCreator<MovementMessage> const * BSTFactoryManager<unsigned int, IBSTCreator<MovementMessage>, 64, ::BSTSingletonImplicit>::GetFactory(unsigned int const &);
template IBSTCreator<MovementAgent> const * BSTFactoryManager<BSFixedString, IBSTCreator<MovementAgent>, 64, ::BSTSingletonImplicit>::GetFactory(BSFixedString const &);
template IBSTCreator<MovementArbiter> const * BSTFactoryManager<BSFixedString, IBSTCreator<MovementArbiter>, 32, ::BSTSingletonImplicit>::GetFactory(BSFixedString const &);
template struct Emit<MovementAgent * (*)(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount> &), &GetPtr>;
template BSTScatterTableEntry<unsigned int, IBSTCreator<MovementMessage> const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<MovementMessage> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<MovementMessage> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<MovementMessage> const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::HashToEntry(BSTScatterTableEntry<unsigned int, IBSTCreator<MovementMessage> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementAgent> const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<MovementAgent> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementAgent> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementAgent> const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::HashToEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementAgent> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::HashToEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<MovementMessage> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<MovementMessage> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<MovementMessage> const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::HashToIndex(unsigned int) const;
template bool BSTArray<OptWarpToMessage, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<MovementMessage> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<MovementMessage> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<MovementMessage> const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::NoOpFunctor(unsigned int const &, IBSTCreator<MovementMessage> const *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::NoOpFunctor(BSFixedString const &, IBSTCreator<MovementArbiter> const *const &);
template char const * BSTObjectArena<IdleResultMovementData, BSTObjectArenaScrapAlignAlloc<16>, 32>::PageEnd(BSTObjectArena<IdleResultMovementData, BSTObjectArenaScrapAlignAlloc<16>, 32>::Page const *);
template unsigned int BSTArray<OptWarpToMessage, BSScrapArrayAllocator>::QAllocSize() const;
template unsigned int BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::QAllocSize() const;
template bool BSTObjectArena<IdleResultMovementData, BSTObjectArenaScrapAlignAlloc<16>, 32>::QEmpty() const;
template ActiveSetForAnimationDrivenAllowControlsRotationActorDescription & BSTSingletonExplicit<ActiveSetForAnimationDrivenAllowControlsRotationActorDescription>::QInstance();
template ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription & BSTSingletonExplicit<ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription>::QInstance();
template ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription & BSTSingletonExplicit<ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription>::QInstance();
template ActiveSetForDirectControlActorDescription & BSTSingletonExplicit<ActiveSetForDirectControlActorDescription>::QInstance();
template ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription & BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription>::QInstance();
template ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription & BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription>::QInstance();
template ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription & BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription>::QInstance();
template ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription & BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription>::QInstance();
template ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription & BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription>::QInstance();
template ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription & BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription>::QInstance();
template ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription & BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription>::QInstance();
template ActiveSetForMotionDrivenActorDescription & BSTSingletonExplicit<ActiveSetForMotionDrivenActorDescription>::QInstance();
template ActiveSetForMotionDrivenControlsActorDescription & BSTSingletonExplicit<ActiveSetForMotionDrivenControlsActorDescription>::QInstance();
template ActiveSetForMotionDrivenControlsWithTweenerActorDescription & BSTSingletonExplicit<ActiveSetForMotionDrivenControlsWithTweenerActorDescription>::QInstance();
template ActiveSetForMotionDrivenFlightActorDescription & BSTSingletonExplicit<ActiveSetForMotionDrivenFlightActorDescription>::QInstance();
template ActiveSetForMotionDrivenFlightLowActorDescription & BSTSingletonExplicit<ActiveSetForMotionDrivenFlightLowActorDescription>::QInstance();
template ActiveSetForMotionDrivenLandLowActorDescription & BSTSingletonExplicit<ActiveSetForMotionDrivenLandLowActorDescription>::QInstance();
template ActiveSetForNodeFollowingActorDescription & BSTSingletonExplicit<ActiveSetForNodeFollowingActorDescription>::QInstance();
template ActiveSetForPlannerDirectControlActorDescription & BSTSingletonExplicit<ActiveSetForPlannerDirectControlActorDescription>::QInstance();
template ActiveSetForStaticPathDescription & BSTSingletonExplicit<ActiveSetForStaticPathDescription>::QInstance();
template LoadedSetForHighActorDescription & BSTSingletonExplicit<LoadedSetForHighActorDescription>::QInstance();
template LoadedSetForHighActorWithFlightDescription & BSTSingletonExplicit<LoadedSetForHighActorWithFlightDescription>::QInstance();
template LoadedSetForLowActorDescription & BSTSingletonExplicit<LoadedSetForLowActorDescription>::QInstance();
template LoadedSetForLowActorWithFlightDescription & BSTSingletonExplicit<LoadedSetForLowActorWithFlightDescription>::QInstance();
template BSTFactoryManager<unsigned int, IBSTCreator<MovementMessage>, 64, ::BSTSingletonImplicit> & BSTSingletonImplicit<BSTFactoryManager<unsigned int, IBSTCreator<MovementMessage>, 64, ::BSTSingletonImplicit>>::QInstance();
template BSTFactoryManager<BSFixedString, IBSTCreator<MovementArbiter>, 32, ::BSTSingletonImplicit> & BSTSingletonImplicit<BSTFactoryManager<BSFixedString, IBSTCreator<MovementArbiter>, 32, ::BSTSingletonImplicit>>::QInstance();
template unsigned int const & BSTScatterTableDefaultKVStorage<unsigned int, IBSTCreator<MovementMessage> const *>::QKey() const;
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<MovementArbiter> const *>::QKey() const;
template unsigned int const & BSTScatterTableEntry<unsigned int, IBSTCreator<MovementMessage> const *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned int BSTObjectArena<IdleResultMovementData, BSTObjectArenaScrapAlignAlloc<16>, 32>::QSize() const;
template BSTScatterTableEntry<unsigned int, IBSTCreator<MovementMessage> const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<MovementMessage> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<MovementMessage> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<MovementMessage> const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::QTerminatorAddr();
template BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<MovementArbiter> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::QTerminatorAddr();
template IBSTCreator<MovementMessage> const *const & BSTScatterTableDefaultKVStorage<unsigned int, IBSTCreator<MovementMessage> const *>::QValue() const;
template IBSTCreator<MovementArbiter> const *const & BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<MovementArbiter> const *>::QValue() const;
template IBSTCreator<MovementMessage> const *const & BSTScatterTableEntry<unsigned int, IBSTCreator<MovementMessage> const *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template IBSTCreator<MovementArbiter> const *const & BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementArbiter> const *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template bool BSTPathingFactoryManager<MovementMessage, ::BSTSmartPointerIntrusiveRefCount, 64>::Read(BSPathingStreamRead &, BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount> &);
template bool BSPathingStream::Trait<BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>>::Read(BSPathingStreamRead &, BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> &);
template void BSTSmartPointerIntrusiveRefCount<MovementAgent>::Release(MovementAgent *);
template void BSTSmartPointerIntrusiveRefCount<MovementArbiter>::Release(MovementArbiter *);
template void BSTSmartPointerIntrusiveRefCount<MovementMessagePlayIdle>::Release(MovementMessagePlayIdle *);
template void BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTObjectArena<IdleResultMovementData, BSTObjectArenaScrapAlignAlloc<16>, 32>::RemoveHeadPage(bool);
template void * BSTObjectArena<IdleResultMovementData, BSTObjectArenaScrapAlignAlloc<16>, 32>::Reserve();
template bool BSTArray<OptWarpToMessage, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<OptWarpToMessage, BSScrapArrayAllocator>::SetSize(unsigned int);
template bool BSTArray<OptWarpToMessage, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::SetSize(unsigned int);
template bool BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTPathingFactoryManager<MovementMessage, ::BSTSmartPointerIntrusiveRefCount, 64>::Write(BSPathingStreamWrite &, BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSPathingStream::Trait<BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>>::Write(BSPathingStreamWrite &, BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator> const &);
template bool BSPathingStream::Trait<BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>>::Write(BSPathingStreamWrite &, BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> const &);
template BSTArrayConstIterator<OptWarpToMessage> BSTArray<OptWarpToMessage, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<MovementControllerAI::ActiveAgentSmartPtr> BSTArray<MovementControllerAI::ActiveAgentSmartPtr, BSTSmallArrayHeapAllocator<8>>::begin() const;
template BSTArrayConstIterator<MovementControllerAI::ActiveArbiterSmartPtr> BSTArray<MovementControllerAI::ActiveArbiterSmartPtr, BSTSmallArrayHeapAllocator<16>>::begin() const;
template BSTArrayConstIterator<OptWarpToMessage> BSTArray<OptWarpToMessage, BSTArrayHeapAllocator>::end() const;
template BSTArrayConstIterator<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::end() const;
template BSTArrayConstIterator<MovementControllerAI::ActiveAgentSmartPtr> BSTArray<MovementControllerAI::ActiveAgentSmartPtr, BSTSmallArrayHeapAllocator<8>>::end() const;
template BSTArrayConstIterator<MovementControllerAI::ActiveArbiterSmartPtr> BSTArray<MovementControllerAI::ActiveArbiterSmartPtr, BSTSmallArrayHeapAllocator<16>>::end() const;

#ifdef BETAVERSION
template bool BSTArray<OptWarpToMessage, BSTArrayHeapAllocator>::CopyTo<OptWarpToMessage, BSScrapArrayAllocator>(BSTArray<OptWarpToMessage, BSScrapArrayAllocator> &) const;
template bool BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::CopyTo<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>(BSTArray<BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator> &) const;
template bool BSPathingStreamRead::Read<BSTArray<OptWarpToMessage, BSTArrayHeapAllocator>>(BSTArray<OptWarpToMessage, BSTArrayHeapAllocator> &);
template bool BSPathingStreamWrite::Write<BSTArray<OptWarpToMessage, BSScrapArrayAllocator>>(BSTArray<OptWarpToMessage, BSScrapArrayAllocator> const &);
template bool BSPathingStreamWrite::Write<BSTArray<OptWarpToMessage, BSTArrayHeapAllocator>>(BSTArray<OptWarpToMessage, BSTArrayHeapAllocator> const &);
#endif

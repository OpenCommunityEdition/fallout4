// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureFollow.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProcedureFollow;
class __declspec(dllexport) BGSProcedureFollowTo;
class __declspec(dllexport) BSPathingRequest;
class __declspec(dllexport) BSPathingGoal;
class __declspec(dllexport) ActorState;
class __declspec(dllexport) TESObjectCELL;
class __declspec(dllexport) DetectionState;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoreutils.h"
#include "bscore/bstarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/bspathingcell.h"
#include "bspathfinding/bspathinggoal.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/imovementparameters.h"
#include "bspathfinding/imovementquerypathfollowing.h"
#include "bspathfinding/movementcontrollerai.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actorstate.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/combatgroup.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/detection/detectionstate.h"
#include "game/ai/movement/movementcontrollernpc.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "shared/ai/bgspackagedataref.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgsprocedurefollow.h"
#include "shared/ai/bgsprocedurefollow.local.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/iaitarget.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/iprocedure.h"
#include "shared/ai/iproceduretreeitem.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#include "shared/tesforms/world/tesobjectcell.h"

template bool BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount>::operator==<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template bool BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount>::operator!=<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template bool BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator!=<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template void BSSwap<BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount>>(BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount> &, BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount> &);
template IMovementQueryPathFollowing * MovementControllerAI::GetInterface<IMovementQueryPathFollowing>();
template bool BSPathingStreamRead::Read<BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount>>(BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> &);
template bool BSPathingStreamWrite::Write<BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount>>(BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount> && std::move<BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount> &>(BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount> &);
template AutoRegisterCreator<BGSProcedureFollow, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterCreator<BGSProcedureFollowTo, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFollow, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFollowTo, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle, BGSPackageDataRef>::BGSPackageDataTypeCheck();
template BGSProcedureTyped<BGSProcedureBase, kProcedureFollowParamTypes>::BGSProcedureTyped();
template BGSProcedureTyped<BGSProcedureBase, kProcedureFollowToParamTypes>::BGSProcedureTyped();
template BSTDerivedCreator<BGSProcedureFollow, IProcedure>::BSTDerivedCreator();
template BSTDerivedCreator<BGSProcedureFollowTo, IProcedure>::BSTDerivedCreator();
template BSTSmartPointer<MovementControllerNPC, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<MovementControllerNPC, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount> &&);
template AutoRegisterCreator<BGSProcedureFollow, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterCreator<BGSProcedureFollowTo, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFollow, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFollowTo, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle, BGSPackageDataRef>::~BGSPackageDataTypeCheck();
template BGSProcedureTyped<BGSProcedureBase, kProcedureFollowParamTypes>::~BGSProcedureTyped();
template BGSProcedureTyped<BGSProcedureBase, kProcedureFollowToParamTypes>::~BGSProcedureTyped();
template BSTDerivedCreator<BGSProcedureFollow, IProcedure>::~BSTDerivedCreator();
template BSTDerivedCreator<BGSProcedureFollowTo, IProcedure>::~BSTDerivedCreator();
template BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount> &&);
template bool BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator==(BSPathingRequest const *) const;
template bool BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount>::operator==(BSPathingSolution const *) const;
template bool BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount>::operator==(IMovementParameters const *) const;
template bool BSTSmartPointer<MovementControllerNPC, ::BSTSmartPointerIntrusiveRefCount>::operator==(MovementControllerNPC const *) const;
template bool BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator!=(BSPathingRequest const *) const;
template bool BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount>::operator!=(BSPathingSolution const *) const;
template bool BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount>::operator!=(IMovementParameters const *) const;
template bool BSTSmartPointer<MovementControllerNPC, ::BSTSmartPointerIntrusiveRefCount>::operator!=(MovementControllerNPC const *) const;
template IMovementParameters * BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template IProcedure * BSTDerivedCreator<BGSProcedureFollow, IProcedure>::Create() const;
template IProcedure * BSTDerivedCreator<BGSProcedureFollowTo, IProcedure>::Create() const;
template void BSTDerivedCreator<BGSProcedureFollow, IProcedure>::Destroy(IProcedure const *) const;
template void BSTDerivedCreator<BGSProcedureFollowTo, IProcedure>::Destroy(IProcedure const *) const;
template CombatMember const & BSTArray<CombatMember, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template CombatGroup *const & NiTArray<CombatGroup *, NiTMallocInterface<CombatGroup *>>::GetAt(unsigned int) const;
template BSFixedString const & BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle, BGSPackageDataRef>::GetDefaultTypeName() const;
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureFollowParamTypes>::GetParamRequired(unsigned int) const;
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureFollowToParamTypes>::GetParamRequired(unsigned int) const;
template unsigned int NiTArray<CombatGroup *, NiTMallocInterface<CombatGroup *>>::GetSize() const;
template BSFixedString const & BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle, BGSPackageDataRef>::GetTypeName() const;
template char const * BGSProcedureTyped<BGSProcedureBase, kProcedureFollowParamTypes>::QExpectedParamName(unsigned int) const;
template char const * BGSProcedureTyped<BGSProcedureBase, kProcedureFollowToParamTypes>::QExpectedParamName(unsigned int) const;
template IPackageDataTypeCheck const & BGSProcedureTyped<BGSProcedureBase, kProcedureFollowParamTypes>::QExpectedParamType(unsigned int) const;
template IPackageDataTypeCheck const & BGSProcedureTyped<BGSProcedureBase, kProcedureFollowToParamTypes>::QExpectedParamType(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureFollowParamTypes>::QExpectedParamTypeName(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureFollowToParamTypes>::QExpectedParamTypeName(unsigned int) const;
template BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle, BGSPackageDataRef> const * BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle, BGSPackageDataRef>::QInstanceS();
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureFollowParamTypes>::QType() const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureFollowToParamTypes>::QType() const;
template BSFixedString const & BGSTypedItem<BGSProcedureFollowExecState, IProcedureTreeExecState>::QType() const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureFollowParamTypes>::QTypeS();
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureFollowToParamTypes>::QTypeS();

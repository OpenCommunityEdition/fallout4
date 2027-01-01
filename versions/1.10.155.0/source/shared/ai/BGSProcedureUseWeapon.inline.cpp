// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureUseWeapon.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProcedureUseWeapon;
class __declspec(dllexport) EquippedItem;
class __declspec(dllexport) BGSEquipIndex;
class __declspec(dllexport) ActorState;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/actorstate.h"
#include "game/ai/aiprocess.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/bgsattackdata.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgsprocedureuseweapon.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/iprocedure.h"
#include "shared/ai/iproceduretreeitem.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/misc/bgsinteractionutils.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgsequipindex.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/bgsloadedreferencecollection.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template unsigned int BSTArray<BSTTuple<NiPointer<BGSAttackData>, float>, BSScrapArrayAllocator>::Add<NiPointer<BGSAttackData>, float>(NiPointer<BGSAttackData>, float);
template void BSTArray<BSTTuple<NiPointer<BGSAttackData>, float>, BSScrapArrayAllocator>::ConstructItems<NiPointer<BGSAttackData>, float>(unsigned int, unsigned int, NiPointer<BGSAttackData>, float);
template AutoRegisterCreator<BGSProcedureUseWeapon, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseWeapon, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template BGSProcedureTyped<BGSProcedureBase, kProcedureUseWeaponParamTypes>::BGSProcedureTyped();
template BSScrapArray<BSTTuple<NiPointer<BGSAttackData>, float>>::BSScrapArray(unsigned int);
template BSTArray<BSTTuple<NiPointer<BGSAttackData>, float>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTDerivedCreator<BGSProcedureUseWeapon, IProcedure>::BSTDerivedCreator();
template BSTTuple<NiPointer<BGSAttackData>, float>::BSTTuple(NiPointer<BGSAttackData> const &, float const &);
template NiPointer<EquippedItemData>::NiPointer();
template AutoRegisterCreator<BGSProcedureUseWeapon, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseWeapon, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template BGSProcedureTyped<BGSProcedureBase, kProcedureUseWeaponParamTypes>::~BGSProcedureTyped();
template BSTArray<BSTTuple<NiPointer<BGSAttackData>, float>, BSScrapArrayAllocator>::~BSTArray();
template BSTDerivedCreator<BGSProcedureUseWeapon, IProcedure>::~BSTDerivedCreator();
template BSTEventSink<WeaponFiredEvent>::~BSTEventSink();
template BSTTuple<NiPointer<BGSAttackData>, float>::~BSTTuple();
template NiPointer<EquippedItemData> & NiPointer<EquippedItemData>::operator=(NiPointer<EquippedItemData> const &);
template BSTTuple<NiPointer<BGSAttackData>, float> & BSTArray<BSTTuple<NiPointer<BGSAttackData>, float>, BSScrapArrayAllocator>::operator[](unsigned int);
template InteractionUtils::InteractionCombatData const & BSTArray<InteractionUtils::InteractionCombatData, BSScrapArrayAllocator>::operator[](unsigned int) const;
template unsigned int BSTArray<BSTTuple<NiPointer<BGSAttackData>, float>, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<BSTTuple<NiPointer<BGSAttackData>, float>, BSScrapArrayAllocator>::Clear(bool);
template IProcedure * BSTDerivedCreator<BGSProcedureUseWeapon, IProcedure>::Create() const;
template void BSTDerivedCreator<BGSProcedureUseWeapon, IProcedure>::Destroy(IProcedure const *) const;
template void BSTArray<BSTTuple<NiPointer<BGSAttackData>, float>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureUseWeaponParamTypes>::GetParamRequired(unsigned int) const;
template bool BSTArray<BSTTuple<NiPointer<BGSAttackData>, float>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTArray<BSTTuple<NiPointer<BGSAttackData>, float>, BSScrapArrayAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template char const * BGSProcedureTyped<BGSProcedureBase, kProcedureUseWeaponParamTypes>::QExpectedParamName(unsigned int) const;
template IPackageDataTypeCheck const & BGSProcedureTyped<BGSProcedureBase, kProcedureUseWeaponParamTypes>::QExpectedParamType(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureUseWeaponParamTypes>::QExpectedParamTypeName(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureUseWeaponParamTypes>::QType() const;
template BSFixedString const & BGSTypedItem<BGSProcedureUseWeaponExecState, IProcedureTreeExecState>::QType() const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureUseWeaponParamTypes>::QTypeS();
template void BSTArray<BSTTuple<NiPointer<BGSAttackData>, float>, BSScrapArrayAllocator>::RemoveFast(unsigned int, unsigned int);

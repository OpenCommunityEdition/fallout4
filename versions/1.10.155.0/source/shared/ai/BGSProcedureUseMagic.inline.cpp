// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureUseMagic.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProcedureUseMagic;
class __declspec(dllexport) GetObjectbyPackObjTypeFunctor;
class __declspec(dllexport) Actor;
class __declspec(dllexport) MagicCaster;
class __declspec(dllexport) BGSEquipSlot;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscoreutils.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsattachtechniques.h"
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
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/magic/magiccaster.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgsprocedureusemagic.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/iprocedure.h"
#include "shared/ai/iproceduretreeitem.h"
#include "shared/ai/package.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/magic/magicitem.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/world/bgsloadedreferencecollection.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

template bool BGSObjectInstance::operator==<MagicItem>(MagicItem *) const;
template void BSSwap<int>(int &, int &);
template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<GetObjectbyPackObjTypeFunctor>(GetObjectbyPackObjTypeFunctor &) const;
template void BGSInventoryList::ForEach<GetObjectbyPackObjTypeFunctor>(GetObjectbyPackObjTypeFunctor &) const;
template void TESObjectREFR::ForEachInventoryItem<GetObjectbyPackObjTypeFunctor>(GetObjectbyPackObjTypeFunctor &, bool) const;
template bool BGSLoadGameBuffer::LoadFormID<MagicItem>(MagicItem *&);
template AutoRegisterCreator<BGSProcedureUseMagic, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseMagic, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template BGSProcedureTyped<BGSProcedureBase, kProcedureUseMagicParamTypes>::BGSProcedureTyped();
template BSTDerivedCreator<BGSProcedureUseMagic, IProcedure>::BSTDerivedCreator();
template AutoRegisterCreator<BGSProcedureUseMagic, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseMagic, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template BGSProcedureTyped<BGSProcedureBase, kProcedureUseMagicParamTypes>::~BGSProcedureTyped();
template BSTDerivedCreator<BGSProcedureUseMagic, IProcedure>::~BSTDerivedCreator();
template BSTEventSink<TESSpellCastEvent>::~BSTEventSink();
template IProcedure * BSTDerivedCreator<BGSProcedureUseMagic, IProcedure>::Create() const;
template void BSTDerivedCreator<BGSProcedureUseMagic, IProcedure>::Destroy(IProcedure const *) const;
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureUseMagicParamTypes>::GetParamRequired(unsigned int) const;
template char const * BGSProcedureTyped<BGSProcedureBase, kProcedureUseMagicParamTypes>::QExpectedParamName(unsigned int) const;
template IPackageDataTypeCheck const & BGSProcedureTyped<BGSProcedureBase, kProcedureUseMagicParamTypes>::QExpectedParamType(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureUseMagicParamTypes>::QExpectedParamTypeName(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureUseMagicParamTypes>::QType() const;
template BSFixedString const & BGSTypedItem<BGSProcedureUseMagicExecState, IProcedureTreeExecState>::QType() const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureUseMagicParamTypes>::QTypeS();

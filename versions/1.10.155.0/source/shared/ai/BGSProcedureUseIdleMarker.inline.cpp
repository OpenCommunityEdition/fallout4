// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureUseIdleMarker.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProcedureUseIdleMarker;
class __declspec(dllexport) BGSIdleCollection;
class __declspec(dllexport) AITimeStamp;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/aiprocess.h"
#include "game/ai/aitimer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/ai/bgsprocedureuseidlemarker.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/iprocedure.h"
#include "shared/ai/iproceduretreeitem.h"
#include "shared/formcomponents/bgsidlecollection.h"
#include "shared/tesforms/character/tesidleform.h"

template bool BGSLoadGameBuffer::LoadFormID<TESIdleForm>(TESIdleForm *&);
template AutoRegisterCreator<BGSProcedureUseIdleMarker, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseIdleMarker, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template BSScrapArray<TESIdleForm *>::BSScrapArray(unsigned int, unsigned int);
template BSTArray<TESIdleForm *, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);
template BSTDerivedCreator<BGSProcedureUseIdleMarker, IProcedure>::BSTDerivedCreator();
template AutoRegisterCreator<BGSProcedureUseIdleMarker, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseIdleMarker, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template BSTArray<TESIdleForm *, BSScrapArrayAllocator>::~BSTArray();
template BSTDerivedCreator<BGSProcedureUseIdleMarker, IProcedure>::~BSTDerivedCreator();
template TESIdleForm *& BSTArray<TESIdleForm *, BSScrapArrayAllocator>::operator[](unsigned int);
template void BSTArray<TESIdleForm *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<TESIdleForm *, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template IProcedure * BSTDerivedCreator<BGSProcedureUseIdleMarker, IProcedure>::Create() const;
template void BSTDerivedCreator<BGSProcedureUseIdleMarker, IProcedure>::Destroy(IProcedure const *) const;
template void BSTArray<TESIdleForm *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<TESIdleForm *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<TESIdleForm *, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);
template BSFixedString const & BGSTypedItem<BGSProcedureUseIdleMarkerExecState, IProcedureTreeExecState>::QType() const;

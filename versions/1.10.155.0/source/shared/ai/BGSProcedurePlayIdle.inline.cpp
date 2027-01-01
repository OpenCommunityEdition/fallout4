// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedurePlayIdle.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ActionOutput;
class __declspec(dllexport) BGSProcedurePlayIdle;
class __declspec(dllexport) BSScrapArrayAllocator;
class __declspec(dllexport) BGSActionData;
class __declspec(dllexport) ActionInput;
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) Actor;
class __declspec(dllexport) BSTArrayBase;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/bgspackagedata.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgsprocedureplayidle.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/iprocedure.h"
#include "shared/ai/iproceduretreeitem.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsactiondata.h"
#include "shared/tesforms/character/bgsaction.h"
#include "shared/tesforms/character/tesidleform.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

template BGSPackageDataTargetSelector * BSBetaDyncast<BGSPackageDataTargetSelector *, IPackageData *>(IPackageData *);
template BGSAction * GetFormAsTypeChecked<BGSAction>(TESForm *);
template BGSPackageDataTargetSelector * BGSProcedureBase::GetParam<BGSPackageDataTargetSelector>(BGSProcessContext &, unsigned int) const;
template bool BGSLoadGameBuffer::LoadFormID<TESIdleForm const>(TESIdleForm const *&);
template void Shuffle<unsigned int, BSScrapArrayAllocator>(BSTArray<unsigned int, BSScrapArrayAllocator> &);
template AutoRegisterCreator<BGSProcedurePlayIdle, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePlayIdle, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template BGSPackageDataTypeCheck<BGSPackageDataTargetSelector, BGSPackageDataTargetSelector>::BGSPackageDataTypeCheck();
template BSScrapArray<unsigned int>::BSScrapArray(unsigned int, unsigned int);
template BSTArray<unsigned int, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);
template BSTArrayConstIterator<unsigned int>::BSTArrayConstIterator(unsigned int const *);
template BSTArrayIterator<unsigned int>::BSTArrayIterator(unsigned int *);
template BSTDerivedCreator<BGSProcedurePlayIdle, IProcedure>::BSTDerivedCreator();
template AutoRegisterCreator<BGSProcedurePlayIdle, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePlayIdle, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template BGSPackageDataTypeCheck<BGSPackageDataTargetSelector, BGSPackageDataTargetSelector>::~BGSPackageDataTypeCheck();
template BSTArray<unsigned int, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<unsigned int>::~BSTArrayConstIterator();
template BSTArrayIterator<unsigned int>::~BSTArrayIterator();
template BSTDerivedCreator<BGSProcedurePlayIdle, IProcedure>::~BSTDerivedCreator();
template BSTEventSink<TESPickNewIdleEvent>::~BSTEventSink();
template bool NiPointer<TESObjectREFR>::operator==(NiPointer<TESObjectREFR> const &) const;
template bool BSTArrayConstIterator<unsigned int>::operator!=(BSTArrayConstIterator<unsigned int> const &) const;
template unsigned int & BSTArray<unsigned int, BSScrapArrayAllocator>::operator[](unsigned int);
template unsigned int & BSTArrayIterator<unsigned int>::operator*() const;
template BSTArrayIterator<unsigned int> & BSTArrayIterator<unsigned int>::operator++();
template void BSTArray<unsigned int, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<unsigned int, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template IProcedure * BSTDerivedCreator<BGSProcedurePlayIdle, IProcedure>::Create() const;
template void BSTDerivedCreator<BGSProcedurePlayIdle, IProcedure>::Destroy(IProcedure const *) const;
template void BSTArray<unsigned int, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool NiTFlags<unsigned int, Actor>::GetBit(unsigned int) const;
template BSFixedString const & BGSPackageDataTypeCheck<BGSPackageDataTargetSelector, BGSPackageDataTargetSelector>::GetDefaultTypeName() const;
template BSFixedString const & BGSPackageDataTypeCheck<BGSPackageDataTargetSelector, BGSPackageDataTargetSelector>::GetTypeName() const;
template bool BSTArray<unsigned int, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<unsigned int, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);
template BGSPackageDataTypeCheck<BGSPackageDataTargetSelector, BGSPackageDataTargetSelector> const * BGSPackageDataTypeCheck<BGSPackageDataTargetSelector, BGSPackageDataTargetSelector>::QInstanceS();
template BSFixedString const & BGSTypedItem<BGSProcedurePlayIdleExecState, IProcedureTreeExecState>::QType() const;
template void BSTArray<unsigned int, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
template BSTArrayIterator<unsigned int> BSTArray<unsigned int, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<unsigned int> BSTArray<unsigned int, BSScrapArrayAllocator>::end();

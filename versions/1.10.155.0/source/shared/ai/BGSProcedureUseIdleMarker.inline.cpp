// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureUseIdleMarker.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProcedureUseIdleMarker;
class __declspec(dllexport) BGSIdleCollection;
class __declspec(dllexport) AITimeStamp;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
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
#include "game/ai/aiprocess.h"
#include "game/ai/aitimer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgsprocedureuseidlemarker.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/iprocedure.h"
#include "shared/ai/iproceduretreeitem.h"
#include "shared/formcomponents/bgsidlecollection.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/tesidleform.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template bool BGSLoadGameBuffer::LoadFormID<TESIdleForm>(TESIdleForm *&);
template AutoRegisterCreator<BGSProcedureUseIdleMarker, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseIdleMarker, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template BGSProcedureTyped<BGSProcedureBase, kProcedureUseIdleMarkerParamTypes>::BGSProcedureTyped();
template BSScrapArray<TESIdleForm *>::BSScrapArray(unsigned int, unsigned int);
template BSTArray<TESIdleForm *, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);
template BSTDerivedCreator<BGSProcedureUseIdleMarker, IProcedure>::BSTDerivedCreator();
template AutoRegisterCreator<BGSProcedureUseIdleMarker, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseIdleMarker, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template BGSProcedureTyped<BGSProcedureBase, kProcedureUseIdleMarkerParamTypes>::~BGSProcedureTyped();
template BSTArray<TESIdleForm *, BSScrapArrayAllocator>::~BSTArray();
template BSTDerivedCreator<BGSProcedureUseIdleMarker, IProcedure>::~BSTDerivedCreator();
template TESIdleForm *& BSTArray<TESIdleForm *, BSScrapArrayAllocator>::operator[](unsigned int);
template struct Emit<float (*)(float), &BSAngleWrap>;
template struct Emit<float (*)(float), &BSAngleWrapAndAbs>;
template void BSTArray<TESIdleForm *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<TESIdleForm *, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template IProcedure * BSTDerivedCreator<BGSProcedureUseIdleMarker, IProcedure>::Create() const;
template void BSTDerivedCreator<BGSProcedureUseIdleMarker, IProcedure>::Destroy(IProcedure const *) const;
template void BSTArray<TESIdleForm *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureUseIdleMarkerParamTypes>::GetParamRequired(unsigned int) const;
template bool BSTArray<TESIdleForm *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<TESIdleForm *, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);
template char const * BGSProcedureTyped<BGSProcedureBase, kProcedureUseIdleMarkerParamTypes>::QExpectedParamName(unsigned int) const;
template IPackageDataTypeCheck const & BGSProcedureTyped<BGSProcedureBase, kProcedureUseIdleMarkerParamTypes>::QExpectedParamType(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureUseIdleMarkerParamTypes>::QExpectedParamTypeName(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureUseIdleMarkerParamTypes>::QType() const;
template BSFixedString const & BGSTypedItem<BGSProcedureUseIdleMarkerExecState, IProcedureTreeExecState>::QType() const;

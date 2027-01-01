// The inline functions and templates of headers that the original's compiler wrote out for CombatCoverUtilities.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatCoverData;
class __declspec(dllexport) CombatCoverEdge;
class __declspec(dllexport) CombatCoverEdgeSegment;
class __declspec(dllexport) CombatCoverLocation;
class __declspec(dllexport) CombatCoverSearchResult;
class __declspec(dllexport) CombatRange;
class __declspec(dllexport) CombatCoverSearch;
class __declspec(dllexport) CombatPathingSearchArea;
class __declspec(dllexport) CombatPathingGoalPolicyFindCover;
class __declspec(dllexport) CombatCoverSearchDebugData;
class __declspec(dllexport) CombatEnterCoverPathController;
class __declspec(dllexport) CombatMantlePathController;
class __declspec(dllexport) CombatNavmeshCoverEdge;
class __declspec(dllexport) NiSystemDesc;
class __declspec(dllexport) CombatPathingGoalPolicy;
class __declspec(dllexport) CombatCoverSearchData;
class __declspec(dllexport) BSNavmeshCoverEdge;
class __declspec(dllexport) CombatCoverEdgeLocation;
class __declspec(dllexport) CombatPathingTweener;
class __declspec(dllexport) CombatController;
class __declspec(dllexport) CombatNavmeshSearchNode;

#include <new>
#include <xmmintrin.h>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkcollisionquery.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/astarnode.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bsnavmeshcoveredge.h"
#include "bspathfinding/bsnavmeshhandles.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bspathingdoor.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bspathingstreamhelper.h"
#include "bspathfinding/bstpathingfactory.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatcoveredpath.h"
#include "game/ai/combat/combatcovermap.h"
#include "game/ai/combat/combatcoverutilities.h"
#include "game/ai/combat/combatcoverutilities.local.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpath.h"
#include "game/ai/combat/combatpathbuilder.h"
#include "game/ai/combat/combatpathingpolicy.h"
#include "game/ai/combat/combatpathingrequest.h"
#include "game/ai/combat/combatpathingrequestgeneric.h"
#include "game/ai/combat/combatpathutilities.h"
#include "game/ai/combat/combatsharedpath.h"
#include "game/ai/combat/combatsharedpath.inl"
#include "game/ai/combat/combattunnelpath.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nisystem/nisystemdesc.h"
#include "shared/ai/actordefshared.h"
#include "shared/misc/lipsynchanimdb.h"
#ifdef BETAVERSION
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "game/ai/aitimer.h"
#include "shared/misc/handletypes.h"
#endif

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

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
template BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, ::BSTSmartPointerIntrusiveRefCount> &&);
template BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int BSTArray<BSTTuple<unsigned char, float>, BSTSmallArrayHeapAllocator<512>>::Add<unsigned char, float>(unsigned char, float);
template unsigned int BSTArray<BSTTuple<bhkCollisionQueryResultHandle, float>, BSTArrayHeapAllocator>::Add<bhkCollisionQueryResultHandle, float>(bhkCollisionQueryResultHandle, float);
template void AllocateSufficient<BSTTuple<bhkCollisionQueryResultHandle, float>, BSTArrayHeapAllocator>(BSTArray<BSTTuple<bhkCollisionQueryResultHandle, float>, BSTArrayHeapAllocator> &, unsigned int);
template void BSTArray<CombatCoverEdge, BSTArrayHeapAllocator>::ConstructItems<CombatCoverEdge const &>(unsigned int, unsigned int, CombatCoverEdge const &);
template void BSTArray<CombatCoverEdgeSegment, BSTSmallArrayHeapAllocator<384>>::ConstructItems<CombatCoverEdgeSegment const &>(unsigned int, unsigned int, CombatCoverEdgeSegment const &);
template void BSTArray<CombatCoverEdgeSegment, BSTArrayHeapAllocator>::ConstructItems<CombatCoverEdgeSegment const &>(unsigned int, unsigned int, CombatCoverEdgeSegment const &);
template void BSTArray<BSTTuple<unsigned char, float>, BSTSmallArrayHeapAllocator<512>>::ConstructItems<unsigned char, float>(unsigned int, unsigned int, unsigned char, float);
template void BSTArray<BSTTuple<bhkCollisionQueryResultHandle, float>, BSTArrayHeapAllocator>::ConstructItems<bhkCollisionQueryResultHandle, float>(unsigned int, unsigned int, bhkCollisionQueryResultHandle, float);
template CombatPathBuilder * CombatPathBuilderUtilities::CreateBuilder<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>>(CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard> *, BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatPathBuilder * CombatPathBuilderUtilities::CreateBuilder<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>(CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard> *, BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatPathBuilder * CombatPathBuilderUtilities::CreateBuilder<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>(CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard> *, BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool CombatBlackboard::Get<NiPointer<CombatCoverLocation>>(CombatBlackboardKey<NiPointer<CombatCoverLocation>> const &, NiPointer<CombatCoverLocation> &) const;
template unsigned int CombatPathBuilderUtilities::GetBuilderType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard> const>(CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard> const *);
template unsigned int CombatPathBuilderUtilities::GetBuilderType<CombatPathingGoalPolicyFindCover>();
template unsigned int CombatPathBuilderUtilities::GetBuilderType<CombatPathingGoalPolicyStandard>();
template CombatPathingGoalPolicyFindCover * CombatNavmeshSearch::GetGoalPolicy<CombatPathingGoalPolicyFindCover>();
template NiPointer<CombatCoverLocation> * CombatBehaviorStack::GetObjectA<NiPointer<CombatCoverLocation>>(unsigned int) const;
template unsigned int CombatBehaviorStack::GetObjectSize<NiPointer<CombatCoverLocation>>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<NiPointer<CombatCoverLocation>>();
template CombatPathingSearchPolicyStandard * CombatNavmeshSearch::GetSearchPolicy<CombatPathingSearchPolicyStandard>();
template NiPointer<CombatCoverLocation> CombatBlackboard::GetValue<NiPointer<CombatCoverLocation>>(CombatBlackboardKey<NiPointer<CombatCoverLocation>> const &) const;
template bool CombatBlackboard::HasData<NiPointer<CombatCoverLocation>>(CombatBlackboardKey<NiPointer<CombatCoverLocation>> const &) const;
template void CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load<CombatCoverSearchResult>(BGSLoadGameBuffer *, CombatCoverSearchResult *&);
template void CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load<CombatPathingDebugData>(BGSLoadGameBuffer *, NiPointer<CombatPathingDebugData> &);
template void CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load<CombatPathingSearchArea>(BGSLoadGameBuffer *, NiPointer<CombatPathingSearchArea> &);
template void CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load<CombatPathingTweener>(BGSLoadGameBuffer *, NiPointer<CombatPathingTweener> &);
template void CombatBlackboardUtilities::LoadObject<NiPointer<CombatCoverLocation>>(BGSLoadGameBuffer *, NiPointer<CombatCoverLocation> &);
template bool CombatBlackboardUtilities::MergeObjects<NiPointer<CombatCoverLocation>>(NiPointer<CombatCoverLocation> &, NiPointer<CombatCoverLocation> const &);
template bool BSPathingStreamRead::Read<BSNavmeshInfo *>(BSNavmeshInfo *&);
template bool BSPathingStreamRead::Read<BSNavmeshEdgeHandle>(BSNavmeshEdgeHandle &);
template bool BSPathingStreamRead::Read<BSNavmeshTriHandle>(BSNavmeshTriHandle &);
template void CombatBlackboard::Remove<NiPointer<CombatCoverLocation>>(CombatBlackboardKey<NiPointer<CombatCoverLocation>> const &);
template void CombatBlackboardUtilities::SaveObject<NiPointer<CombatCoverLocation>>(BGSSaveGameBuffer *, NiPointer<CombatCoverLocation> &);
template void CombatBlackboard::Set<NiPointer<CombatCoverLocation>>(CombatBlackboardKey<NiPointer<CombatCoverLocation>> const &, NiPointer<CombatCoverLocation> const &);
template void CombatBlackboard::Set<NiPointer<CombatCoverLocation>, CombatCoverLocation *>(CombatBlackboardKey<NiPointer<CombatCoverLocation>> const &, CombatCoverLocation *const &);
template bool BSPathingStreamWrite::Write<BSNavmeshInfo *>(BSNavmeshInfo *const &);
template bool BSPathingStreamWrite::Write<BSNavmeshEdgeHandle>(BSNavmeshEdgeHandle const &);
template bool BSPathingStreamWrite::Write<BSNavmeshTriHandle>(BSNavmeshTriHandle const &);
template AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>::AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>::AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>::AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>::AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatCoverLocation>::AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatCoverSearch>::AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatCoverSearchDebugData>::AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatCoverSearchResult>::AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatEnterCoverPathController>::AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatMantlePathController>::AutoRegisterCombatObject();
template AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard, CombatPathDestinationNone>::AutoRegisterCombatPathingRequestGeneric();
template AutoRegisterCombatPathingRequestGenericPath<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard, CombatPathDestinationNone>::AutoRegisterCombatPathingRequestGenericPath();
template AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatCoverLocation, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatCoverSearch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatCoverSearchDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatCoverSearchResult, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatEnterCoverPathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatMantlePathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatCoverLocation, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatCoverSearch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatCoverSearchDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatCoverSearchResult, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatEnterCoverPathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatMantlePathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory(unsigned int);
template AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, BSPathingRequest, 64>::AutoRegisterSmartPtrDerivedPathingType(unsigned int);
template BSTArray<float, BSTSmallArrayHeapAllocator<24>>::BSTArray();
template BSTArray<float, BSTSmallArrayHeapAllocator<128>>::BSTArray();
template BSTArray<BSTTuple<unsigned char, float>, BSTSmallArrayHeapAllocator<512>>::BSTArray();
template BSTArray<BSTTuple<bhkCollisionQueryResultHandle, float>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<CombatCoverSearchDebugData::EdgeData, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<CombatCoverEdge, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<CombatCoverEdge, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<CombatCoverEdgeLocation, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<CombatCoverEdgeLocation, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<CombatCoverEdgeSegment, BSTSmallArrayHeapAllocator<384>>::BSTArray();
template BSTArray<CombatCoverEdgeSegment, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<CombatCoverEdgeSegment, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<CoverSegment, BSTSmallArrayHeapAllocator<384>>::BSTArray();
template BSTArray<NiPoint3, BSTArrayHeapAllocator>::BSTArray(BSTArray<NiPoint3, BSTArrayHeapAllocator> const &);
template BSTArrayConstIterator<BSTTuple<bhkCollisionQueryResultHandle, float>>::BSTArrayConstIterator(BSTTuple<bhkCollisionQueryResultHandle, float> const *);
template BSTArrayConstIterator<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount> const *);
template BSTArrayConstIterator<CombatCoverEdgeSegment>::BSTArrayConstIterator(CombatCoverEdgeSegment const *);
template BSTArrayConstIterator<CoverSegment>::BSTArrayConstIterator(CoverSegment const *);
template BSTArrayIterator<BSTTuple<bhkCollisionQueryResultHandle, float>>::BSTArrayIterator(BSTTuple<bhkCollisionQueryResultHandle, float> *);
template BSTArrayIterator<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayIterator(BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount> *);
template BSTArrayIterator<CombatCoverEdgeSegment>::BSTArrayIterator(CombatCoverEdgeSegment *);
template BSTArrayIterator<CoverSegment>::BSTArrayIterator(CoverSegment *);
template BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, BSPathingRequest>::BSTDerivedCreator();
template BSTDerivedCreator<CombatCoverLocation, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatCoverSearch, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatCoverSearchDebugData, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatCoverSearchResult, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatEnterCoverPathController, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatMantlePathController, CombatObjectBase>::BSTDerivedCreator();
template BSTSmallArray<float, 6>::BSTSmallArray();
template BSTSmallArray<float, 32>::BSTSmallArray();
template BSTSmallArray<BSTTuple<unsigned char, float>, 64>::BSTSmallArray();
template BSTSmallArray<CombatCoverEdgeSegment, 16>::BSTSmallArray();
template BSTSmallArray<CoverSegment, 32>::BSTSmallArray();
template BSTSmartPointer<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard> *);
template BSTTuple<unsigned char, float>::BSTTuple(unsigned char const &, float const &);
template BSTTuple<bhkCollisionQueryResultHandle, float>::BSTTuple(bhkCollisionQueryResultHandle const &, float const &);
template CombatBlackboardKey<NiPointer<CombatCoverLocation>>::CombatBlackboardKey(char const *);
template CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>::CombatBlackboardMember(char const *);
template CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::CombatNavmeshSearchTunnel(CombatPathBuilder *, BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::CombatPathBuilderT(BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &, BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>>::CombatPathRequest();
template CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::CombatPathRequestGeneric();
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT();
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT();
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT();
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT();
template CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::CombatPathingRequestGeneric(CombatPathingGoalPolicyFindCover const &, CombatPathingSearchPolicyStandard const &);
template CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::CombatPathingRequestGeneric();
template EqualFunctor<unsigned char>::EqualFunctor(unsigned char);
template GreaterOrEqualFunctor<unsigned char>::GreaterOrEqualFunctor(unsigned char);
template GreaterOrEqualFunctor<float>::GreaterOrEqualFunctor(float);
template NiPointer<CombatAimController>::NiPointer(NiPointer<CombatAimController> const &);
template NiPointer<CombatCoverLocation>::NiPointer(NiPointer<CombatCoverLocation> const &);
template NiPointer<CombatCoverLocation>::NiPointer(CombatCoverLocation *);
template NiPointer<CombatPathingDebugData>::NiPointer();
template NiPointer<CombatPathingSearchArea>::NiPointer();
template NiPointer<CombatPathingTweener>::NiPointer();
template AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatCoverLocation>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatCoverSearch>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatCoverSearchDebugData>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatCoverSearchResult>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatEnterCoverPathController>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatMantlePathController>::~AutoRegisterCombatObject();
template AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard, CombatPathDestinationNone>::~AutoRegisterCombatPathingRequestGeneric();
template AutoRegisterCombatPathingRequestGenericPath<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard, CombatPathDestinationNone>::~AutoRegisterCombatPathingRequestGenericPath();
template AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatCoverLocation, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatCoverSearch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatCoverSearchDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatCoverSearchResult, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatEnterCoverPathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatMantlePathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatCoverLocation, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatCoverSearch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatCoverSearchDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatCoverSearchResult, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatEnterCoverPathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatMantlePathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>::~AutoRegisterPathBuilderFactory();
template AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, BSPathingRequest, 64>::~AutoRegisterSmartPtrDerivedPathingType();
template BSTArray<float, BSTSmallArrayHeapAllocator<24>>::~BSTArray();
template BSTArray<float, BSTSmallArrayHeapAllocator<128>>::~BSTArray();
template BSTArray<BSTTuple<unsigned char, float>, BSTSmallArrayHeapAllocator<512>>::~BSTArray();
template BSTArray<BSTTuple<bhkCollisionQueryResultHandle, float>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<CombatCoverSearchDebugData::EdgeData, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<CombatCoverEdge, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<CombatCoverEdgeLocation, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<CombatCoverEdgeSegment, BSTSmallArrayHeapAllocator<384>>::~BSTArray();
template BSTArray<CombatCoverEdgeSegment, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<CoverSegment, BSTSmallArrayHeapAllocator<384>>::~BSTArray();
template BSTArrayConstIterator<BSTTuple<bhkCollisionQueryResultHandle, float>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<CombatCoverEdgeSegment>::~BSTArrayConstIterator();
template BSTArrayConstIterator<CoverSegment>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTTuple<bhkCollisionQueryResultHandle, float>>::~BSTArrayIterator();
template BSTArrayIterator<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayIterator();
template BSTArrayIterator<CombatCoverEdgeSegment>::~BSTArrayIterator();
template BSTArrayIterator<CoverSegment>::~BSTArrayIterator();
template BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, BSPathingRequest>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatCoverLocation, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatCoverSearch, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatCoverSearchDebugData, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatCoverSearchResult, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatEnterCoverPathController, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatMantlePathController, CombatObjectBase>::~BSTDerivedCreator();
template BSTSmartPointer<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template CombatBlackboardKey<NiPointer<CombatCoverLocation>>::~CombatBlackboardKey();
template CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>::~CombatBlackboardMember();
template CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::~CombatNavmeshSearchT();
template CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::~CombatNavmeshSearchT();
template CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::~CombatNavmeshSearchTunnel();
template CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::~CombatPathBuilderT();
template CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>>::~CombatPathRequest();
template CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::~CombatPathRequestGeneric();
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::~CombatPathT();
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::~CombatPathT();
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::~CombatPathT();
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::~CombatPathT();
template CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::~CombatPathingRequestGeneric();
template NiPointer<CombatPathingDebugData>::~NiPointer();
template NiPointer<CombatPathingSearchArea>::~NiPointer();
template NiPointer<CombatPathingTweener>::~NiPointer();
template NiPointer<CombatCoverLocation> & NiPointer<CombatCoverLocation>::operator=(NiPointer<CombatCoverLocation> const &);
template NiPointer<CombatPathingDebugData> & NiPointer<CombatPathingDebugData>::operator=(CombatPathingDebugData *);
template NiPointer<CombatPathingTweener> & NiPointer<CombatPathingTweener>::operator=(CombatPathingTweener *);
template bool BSTArrayConstIterator<BSTTuple<bhkCollisionQueryResultHandle, float>>::operator!=(BSTArrayConstIterator<BSTTuple<bhkCollisionQueryResultHandle, float>> const &) const;
template bool BSTArrayConstIterator<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>>::operator!=(BSTArrayConstIterator<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> const &) const;
template bool BSTArrayConstIterator<CombatCoverEdgeSegment>::operator!=(BSTArrayConstIterator<CombatCoverEdgeSegment> const &) const;
template bool BSTArrayConstIterator<CoverSegment>::operator!=(BSTArrayConstIterator<CoverSegment> const &) const;
template bool NiPointer<CombatCoverLocation>::operator!=(CombatCoverLocation *) const;
template float & BSTArray<float, BSTSmallArrayHeapAllocator<24>>::operator[](unsigned int);
template BSTTuple<bhkCollisionQueryResultHandle, float> & BSTArray<BSTTuple<bhkCollisionQueryResultHandle, float>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<bhkCollisionQueryResultHandle, float> const & BSTArray<BSTTuple<bhkCollisionQueryResultHandle, float>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template CombatCoverSearchDebugData::EdgeData & BSTArray<CombatCoverSearchDebugData::EdgeData, BSTArrayHeapAllocator>::operator[](unsigned int);
template CombatCoverSearchDebugData::EdgeData const & BSTArray<CombatCoverSearchDebugData::EdgeData, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template struct EmitConversion<NiPointer<CombatPathingDebugData>, CombatPathingDebugData *>;
template struct EmitConversion<NiPointer<CombatPathingTweener>, CombatPathingTweener *>;
template CombatPathingTweener * NiPointer<CombatPathingTweener>::operator->() const;
template BSTTuple<bhkCollisionQueryResultHandle, float> & BSTArrayIterator<BSTTuple<bhkCollisionQueryResultHandle, float>>::operator*() const;
template BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount> & BSTArrayIterator<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>>::operator*() const;
template CombatCoverEdgeSegment & BSTArrayIterator<CombatCoverEdgeSegment>::operator*() const;
template CoverSegment & BSTArrayIterator<CoverSegment>::operator*() const;
template CombatCoverLocation & NiPointer<CombatCoverLocation>::operator*() const;
template BSTArrayIterator<BSTTuple<bhkCollisionQueryResultHandle, float>> & BSTArrayIterator<BSTTuple<bhkCollisionQueryResultHandle, float>>::operator++();
template BSTArrayIterator<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> & BSTArrayIterator<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>>::operator++();
template BSTArrayIterator<CombatCoverEdgeSegment> & BSTArrayIterator<CombatCoverEdgeSegment>::operator++();
template BSTArrayIterator<CoverSegment> & BSTArrayIterator<CoverSegment>::operator++();
template bool EqualFunctor<unsigned char>::operator()(unsigned char) const;
template bool GreaterOrEqualFunctor<unsigned char>::operator()(unsigned char) const;
template bool GreaterOrEqualFunctor<float>::operator()(float) const;
template CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard> * BSTSmartPointerIntrusiveRefCount<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>>::Acquire(CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard> *);
template CombatPathingDebugData * NiPointer<CombatPathingDebugData>::Acquire(CombatPathingDebugData *);
template CombatPathingTweener * NiPointer<CombatPathingTweener>::Acquire(CombatPathingTweener *);
template unsigned int BSTArray<CombatCoverEdge, BSTArrayHeapAllocator>::Add(CombatCoverEdge const &);
template unsigned int BSTArray<CombatCoverEdgeSegment, BSTSmallArrayHeapAllocator<384>>::Add(CombatCoverEdgeSegment const &);
template unsigned int BSTArray<CombatCoverEdgeSegment, BSTArrayHeapAllocator>::Add(CombatCoverEdgeSegment const &);
template void CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::AddStartNodes(BSScrapArray<BSFastNavmeshTriLocation> const &);
template void CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::AddStartNodes(BSScrapArray<BSFastNavmeshTriLocation> const &);
template unsigned int BSTArray<BSTTuple<unsigned char, float>, BSTSmallArrayHeapAllocator<512>>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<bhkCollisionQueryResultHandle, float>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<CombatConnectedCoverLocation, BSTSmallArrayHeapAllocator<256>>::AddUninitialized();
template unsigned int BSTArray<CombatCoverEdge, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<CombatCoverEdgeLocation, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<CombatCoverEdgeSegment, BSTSmallArrayHeapAllocator<384>>::AddUninitialized();
template unsigned int BSTArray<CombatCoverEdgeSegment, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<CoverSegment, BSTSmallArrayHeapAllocator<384>>::AddUninitialized();
template struct Emit<unsigned char (*)(unsigned char, unsigned char), &BSMAX>;
template bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>>::Build(CombatPath *);
template bool AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>::BuildPath(BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &, BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount>) const;
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::BuildPath();
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::BuildPath();
template bool CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::BuildPath();
template bool CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::BuildPath();
template void BSTArray<BSTTuple<unsigned char, float>, BSTSmallArrayHeapAllocator<512>>::Clear(bool);
template void BSTArray<BSTTuple<bhkCollisionQueryResultHandle, float>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<CombatCoverSearchDebugData::EdgeData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<CombatCoverEdgeSegment, BSTSmallArrayHeapAllocator<384>>::Clear(bool);
template void BSTArray<CoverSegment, BSTSmallArrayHeapAllocator<384>>::Clear(bool);
template CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard> * CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>>::CloneRequest();
template CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard> * CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::CloneRequest();
template CombatPathingRequest * CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CloneRequest();
template CombatPathingRequest * CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CloneRequest();
template CombatPathingRequest * CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CloneRequest();
template CombatPathingRequest * CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CloneRequest();
template void BSTArray<CombatCoverSearchDebugData::EdgeData, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::CopyTo(BSPathingRequest *) const;
template CombatObjectBase * BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::Create() const;
template CombatObjectBase * BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::Create() const;
template CombatObjectBase * BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::Create() const;
template CombatObjectBase * BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::Create() const;
template BSPathingRequest * BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, BSPathingRequest>::Create() const;
template CombatObjectBase * BSTDerivedCreator<CombatCoverLocation, CombatObjectBase>::Create() const;
template CombatObjectBase * BSTDerivedCreator<CombatCoverSearch, CombatObjectBase>::Create() const;
template CombatObjectBase * BSTDerivedCreator<CombatCoverSearchDebugData, CombatObjectBase>::Create() const;
template CombatObjectBase * BSTDerivedCreator<CombatCoverSearchResult, CombatObjectBase>::Create() const;
template CombatPathBuilder * CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::CreateBuilder(BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatNavmeshSearch * CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::CreateNavmeshSearch();
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::CreateNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> const *, CombatNavmeshSearchNode const &, BSFastNavmeshEdgeHandle const &);
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::CreateNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> const *, CombatNavmeshSearchNode const &, BSFastNavmeshEdgeHandle const &);
template void CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>::CreateObject(void *, void *) const;
template void CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>::CreateObject(void *) const;
template CombatPathingRequest * CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::CreateRequest();
template CombatPathingRequest * CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CreateRequest();
template CombatPathingRequest * CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CreateRequest();
template CombatPathingRequest * CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CreateRequest();
template CombatPathingRequest * CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CreateRequest();
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, BSPathingRequest>::Destroy(BSPathingRequest const *) const;
template void BSTDerivedCreator<CombatCoverLocation, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatCoverSearch, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatCoverSearchDebugData, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatCoverSearchResult, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatEnterCoverPathController, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatMantlePathController, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>::DestroyObject(void *) const;
template void BSTArray<BSTTuple<unsigned char, float>, BSTSmallArrayHeapAllocator<512>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<bhkCollisionQueryResultHandle, float>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatCoverSearchDebugData::EdgeData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatCoverEdgeSegment, BSTSmallArrayHeapAllocator<384>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CoverSegment, BSTSmallArrayHeapAllocator<384>>::DestructItems(unsigned int, unsigned int);
template void CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::FinishSearch();
template void CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::FinishSearch();
template void CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::FinishedBuilding(CombatPathBuilder *);
template BSTTuple<unsigned char, float> const & BSTArray<BSTTuple<unsigned char, float>, BSTSmallArrayHeapAllocator<512>>::GetAt(unsigned int) const;
template CombatCoverEdge const & BSTArray<CombatCoverEdge, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template CombatCoverEdgeLocation const & BSTArray<CombatCoverEdgeLocation, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template CombatCoverEdgeSegment const & BSTArray<CombatCoverEdgeSegment, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template unsigned int CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::GetBuilderType() const;
template unsigned int CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::GetClassType();
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetClassType();
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetClassType();
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetClassType();
template unsigned int CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetClassType();
template unsigned int CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::GetClassType();
template CombatPathingGoalPolicy * CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::GetGoalPolicy(unsigned int);
template CombatPathingGoalPolicy * CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::GetGoalPolicy(unsigned int);
template CombatCoverEdge & BSTArray<CombatCoverEdge, BSTArrayHeapAllocator>::GetLast();
template CombatCoverEdgeLocation & BSTArray<CombatCoverEdgeLocation, BSTArrayHeapAllocator>::GetLast();
template CombatCoverEdgeSegment & BSTArray<CombatCoverEdgeSegment, BSTArrayHeapAllocator>::GetLast();
template unsigned int CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>::GetObjectSize() const;
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetObjectType() const;
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetObjectType() const;
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetObjectType() const;
template unsigned int CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetObjectType() const;
template void * CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathDestination(unsigned int);
template void * CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathDestination(unsigned int);
template void * CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathDestination(unsigned int);
template void * CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathDestination(unsigned int);
template void * CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathRequest(unsigned int);
template void * CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathRequest(unsigned int);
template void * CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathRequest(unsigned int);
template void * CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathRequest(unsigned int);
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathType() const;
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathType() const;
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathType() const;
template unsigned int CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathType() const;
template BSPathingRequest * CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>>::GetPathingRequest() const;
template BSPathingRequest * CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathingRequest() const;
template BSPathingRequest * CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathingRequest() const;
template BSPathingRequest * CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathingRequest() const;
template BSPathingRequest * CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathingRequest() const;
template CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard> * CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>>::GetRequest() const;
template CombatPathingRequest * CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequest() const;
template CombatPathingRequest * CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequest() const;
template CombatPathingRequest * CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequest() const;
template CombatPathingRequest * CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequest() const;
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequestType() const;
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequestType() const;
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequestType() const;
template unsigned int CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequestType() const;
template CombatPathingSearchPolicy * CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::GetSearchPolicy(unsigned int);
template CombatPathingSearchPolicy * CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::GetSearchPolicy(unsigned int);
template unsigned int CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::GetType() const;
template bool BSTArray<CombatCoverEdge, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<CombatCoverEdgeLocation, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<CombatCoverEdgeSegment, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::IsGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> const *);
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::IsGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> const *);
template struct Emit<bool (*)(ACTOR_STANCE), &IsLowCoverStance>;
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>>::LoadGame(BGSLoadGameBuffer *);
template void CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>::LoadObject(BGSLoadGameBuffer *, void *) const;
template void CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>::MergeObjects(void *, void const *) const;
template struct Emit<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > (CombatCoverSearchData::*)() const, &CombatCoverSearchData::QActor>;
template unsigned int BSTArray<BSTTuple<bhkCollisionQueryResultHandle, float>, BSTArrayHeapAllocator>::QAllocSize() const;
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> & CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::QCurrentNode() const;
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> & CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::QCurrentNode() const;
template CombatPathingGoalPolicyFindCover & CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::QGoalPolicy();
template CombatPathingGoalPolicyFindCover & CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::QGoalPolicy();
template CombatPathingGoalPolicyFindCover & CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::QGoalPolicy();
template CombatCoverMap & BSTSingletonSDM<CombatCoverMap, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template CombatCoverMap & BSTSingletonSDMBase<BSTSDMTraits<CombatCoverMap, BSTSingletonSDMOpStaticBuffer<CombatCoverMap>>>::QInstance();
template CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> & CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::QSearchPolicy();
template CombatPathingSearchPolicyStandard & CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::QSearchPolicy();
template CombatPathingSearchPolicyStandard & CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::QSearchPolicy();
template struct Emit<const BSTArray<NiPoint3, BSTArrayHeapAllocator> & (CombatCoverSearchData::*)() const, &CombatCoverSearchData::QSecondaryThreatArray>;
template bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>>::Queue(CombatPath *);
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::QueueRequest();
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::QueueRequest();
template bool CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::QueueRequest();
template bool CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::QueueRequest();
template struct Emit<bool (*)(BSPathingStreamRead &, BSNavmeshInfo *&), &BSPathingStream::Trait<BSNavmeshInfo *>::Read>;
template struct Emit<bool (*)(BSPathingStreamRead &, BSNavmeshEdgeHandle &), &BSPathingStream::Trait<BSNavmeshEdgeHandle>::Read>;
template struct Emit<bool (*)(BSPathingStreamRead &, BSNavmeshTriHandle &), &BSPathingStream::Trait<BSNavmeshTriHandle>::Read>;
template void BSTSmartPointerIntrusiveRefCount<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>>::Release(CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard> *);
template void NiPointer<CombatPathingDebugData>::Release(CombatPathingDebugData *);
template void NiPointer<CombatPathingTweener>::Release(CombatPathingTweener *);
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>>::SaveGame(BGSSaveGameBuffer *) const;
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer *) const;
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer *) const;
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer *) const;
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer *) const;
template void CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>::SaveObject(BGSSaveGameBuffer *, void *) const;
template bool BSTArray<BSTTuple<bhkCollisionQueryResultHandle, float>, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>>::SetRequest(CombatPathingRequest *);
template bool BSTArray<CombatCoverSearchDebugData::EdgeData, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupDestination();
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupDestination();
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupDestination();
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupDestination();
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>>::SetupRequest(CombatPath *);
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupRequest();
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupRequest();
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupRequest();
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupRequest();
template bool CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::SetupSearch(CombatNavmeshSearch *);
template bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>>::Start(CombatPath *);
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::StartRequest();
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::StartRequest();
template bool CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::StartRequest();
template bool CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::StartRequest();
template bool GreaterOrEqualFunctor<unsigned char>::TestRange(unsigned char, unsigned char) const;
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::UpdateDestination();
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::UpdateDestination();
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::UpdateDestination();
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::UpdateDestination();
template struct Emit<bool (*)(BSPathingStreamWrite &, const BSNavmeshInfo *), &BSPathingStream::Trait<BSNavmeshInfo *>::Write>;
template struct Emit<bool (*)(BSPathingStreamWrite &, const BSNavmeshEdgeHandle &), &BSPathingStream::Trait<BSNavmeshEdgeHandle>::Write>;
template struct Emit<bool (*)(BSPathingStreamWrite &, const BSNavmeshTriHandle &), &BSPathingStream::Trait<BSNavmeshTriHandle>::Write>;
template BSTArrayIterator<float> BSTArray<float, BSTSmallArrayHeapAllocator<128>>::begin();
template BSTArrayIterator<BSTTuple<bhkCollisionQueryResultHandle, float>> BSTArray<BSTTuple<bhkCollisionQueryResultHandle, float>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<CombatCoverEdgeSegment> BSTArray<CombatCoverEdgeSegment, BSTSmallArrayHeapAllocator<384>>::begin();
template BSTArrayIterator<CoverSegment> BSTArray<CoverSegment, BSTSmallArrayHeapAllocator<384>>::begin();
template BSTArrayIterator<float> BSTArray<float, BSTSmallArrayHeapAllocator<128>>::end();
template BSTArrayIterator<BSTTuple<bhkCollisionQueryResultHandle, float>> BSTArray<BSTTuple<bhkCollisionQueryResultHandle, float>, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::end();
template BSTArrayIterator<CombatCoverEdgeSegment> BSTArray<CombatCoverEdgeSegment, BSTSmallArrayHeapAllocator<384>>::end();
template BSTArrayIterator<CoverSegment> BSTArray<CoverSegment, BSTSmallArrayHeapAllocator<384>>::end();

#ifdef BETAVERSION
template unsigned int BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator>::Add<float, NiPointer<CombatCoverSearchDebugData>>(float, NiPointer<CombatCoverSearchDebugData>);
template void BSTArray<NiPointer<CombatCoverSearchDebugData>, BSScrapArrayAllocator>::ConstructItems<NiPointer<CombatCoverSearchDebugData> const &>(unsigned int, unsigned int, NiPointer<CombatCoverSearchDebugData> const &);
template void BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator>::ConstructItems<float, NiPointer<CombatCoverSearchDebugData>>(unsigned int, unsigned int, float, NiPointer<CombatCoverSearchDebugData>);
template void CombatBlackboardUtilities::DisplayDebugText<NiPointer<CombatCoverLocation>>(CombatDebugText const &, NiPointer<CombatCoverLocation> const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *const &, BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *const &, BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template HandleDetail::AsKeyStorage<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *>::AsKeyStorage(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *const &);
template BSScrapArray<NiPointer<CombatCoverSearchDebugData>>::BSScrapArray();
template BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NiPointer<CombatCoverSearchDebugData>, BSScrapArrayAllocator>::BSTArray();
template BSTScatterTableDefaultKVStorage<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *>::BSTScatterTableDefaultKVStorage(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *const &);
template BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *const &);
template BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>::BSTTuple(AITimeStamp const &, NiPointer<CombatCoverSearchDebugData> const &);
template HandleDetail::AsKeyStorage<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *>::~AsKeyStorage();
template BSScrapArray<NiPointer<CombatCoverSearchDebugData>>::~BSScrapArray();
template BSTArray<NiPointer<CombatCoverSearchDebugData>, BSScrapArrayAllocator>::~BSTArray();
template BSTScatterTableDefaultKVStorage<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *>::~BSTScatterTableDefaultKVStorage();
template BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>::~BSTTuple();
template NiPointer<CombatPathingSearchArea> & NiPointer<CombatPathingSearchArea>::operator=(NiPointer<CombatPathingSearchArea> const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *const &);
template unsigned int BSTArray<NiPointer<CombatCoverSearchDebugData>, BSScrapArrayAllocator>::Add(NiPointer<CombatCoverSearchDebugData> const &);
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::AddGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> &, NiPoint3 const &, unsigned short);
template unsigned int BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<CombatCoverSearchDebugData::EdgeData, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPointer<CombatCoverSearchDebugData>, BSScrapArrayAllocator>::AddUninitialized();
template BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<CombatCoverSearchDebugData>, BSScrapArrayAllocator>::Clear(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *const &);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<CombatCoverSearchDebugData>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>::DisplayDebugText(CombatDebugText const &, void *) const;
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::DisplayDestinationDebugText(CombatDebugText const &) const;
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::DisplayDestinationDebugText(CombatDebugText const &) const;
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::DisplayDestinationDebugText(CombatDebugText const &) const;
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::DisplayDestinationDebugText(CombatDebugText const &) const;
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::DisplayRequestDebugText(CombatDebugText const &) const;
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::DisplayRequestDebugText(CombatDebugText const &) const;
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::DisplayRequestDebugText(CombatDebugText const &) const;
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::DisplayRequestDebugText(CombatDebugText const &) const;
template BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *);
template char const * CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::GetRequestType();
template BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template struct Emit<const NiPointer<CombatPathingSearchArea> & (CombatCoverSearch::*)() const, &CombatCoverSearch::QSearchArea>;
template void BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template CombatNavmeshSearch::STATE CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::Search();
template CombatNavmeshSearch::STATE CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::Search();
template CombatNavmeshSearch::STATE CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::Search();
template bool BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, BSTDefaultScatterTable<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *>>>::SetAt(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void HandleDetail::AsKeyStorage<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *>::SetValue(BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *const &);
template void BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>::SetValue(BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator> *const &);
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) CombatCoverSearchDebugData::EdgeData(); }
#pragma inline_depth()

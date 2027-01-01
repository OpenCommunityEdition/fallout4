// The inline functions and templates of headers that the original's compiler wrote out for CombatUtilities.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace CombatMathUtilities { class __declspec(dllexport) Box; }
namespace CombatMathUtilities { class __declspec(dllexport) Line; }
namespace CombatMathUtilities { class __declspec(dllexport) Plane; }
class __declspec(dllexport) hkReferencedObject;
class __declspec(dllexport) CombatRange;
class __declspec(dllexport) TESShout;
class __declspec(dllexport) ActorState;
class __declspec(dllexport) BGSAttackData;
class __declspec(dllexport) bhkPickData;
class __declspec(dllexport) bhkCharacterController;
class __declspec(dllexport) BGSEncounterZone;
struct __declspec(dllexport) FindTriangleForLocationFilterCheckDeltaZ;
class __declspec(dllexport) CombatInventory;
class __declspec(dllexport) TESObjectWEAP;

#include <xmmintrin.h>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhkworld.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/ai/actorstate.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatinventory.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatpathingrequest.h"
#include "game/ai/combat/combatutilities.h"
#include "game/ai/combat/combatutilities.local.h"
#include "game/ai/detection/detectiondefs.h"
#include "game/ai/detection/detectionstate.h"
#include "game/ai/movement/staticavoidnodemanager.h"
#include "gamebryo/corelibs/nimain/nimath.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "shared/ai/bgsattackdata.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/gameplay/tesshout.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/bgsencounterzone.h"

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
template struct EmitConversion<BGSObjectInstance, TESShout *>;
template unsigned int BSTArray<BSTTuple<BSFastNavmeshEdgeHandle, float>, BSScrapArrayAllocator>::Add<BSFastNavmeshEdgeHandle, float>(BSFastNavmeshEdgeHandle, float);
template unsigned int BSTArray<BSTTuple<CombatMathUtilities::LineSegment, float>, BSScrapArrayAllocator>::Add<CombatMathUtilities::LineSegment, float>(CombatMathUtilities::LineSegment, float);
template void BSTArray<BSTTuple<BSFastNavmeshEdgeHandle, float>, BSScrapArrayAllocator>::ConstructItems<BSFastNavmeshEdgeHandle, float>(unsigned int, unsigned int, BSFastNavmeshEdgeHandle, float);
template void BSTArray<BSTTuple<CombatMathUtilities::LineSegment, float>, BSScrapArrayAllocator>::ConstructItems<CombatMathUtilities::LineSegment, float>(unsigned int, unsigned int, CombatMathUtilities::LineSegment, float);
template CombatMathUtilities::SweptShape<CombatMathUtilities::Sphere> CombatMathUtilities::CreateMovingShape<CombatMathUtilities::Sphere>(CombatMathUtilities::Sphere const &, NiPoint3 const &);
template BSContainer::ForEachResult BSTArray<EquippedItem, BSTArrayHeapAllocator>::ForEach<CheckMagicFunctor>(CheckMagicFunctor &) const;
template BSContainer::ForEachResult AIProcess::ForEachEquippedItem<CheckMagicFunctor>(CheckMagicFunctor &) const;
template BSScrapArray<BSTTuple<BSFastNavmeshEdgeHandle, float>>::BSScrapArray(unsigned int);
template BSScrapArray<BSTTuple<CombatMathUtilities::LineSegment, float>>::BSScrapArray(unsigned int);
template BSTArray<BSTTuple<BSFastNavmeshEdgeHandle, float>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSTTuple<CombatMathUtilities::LineSegment, float>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArrayConstIterator<BSTTuple<BSFastNavmeshEdgeHandle, float>>::BSTArrayConstIterator(BSTTuple<BSFastNavmeshEdgeHandle, float> const *);
template BSTArrayConstIterator<BSTTuple<CombatMathUtilities::LineSegment, float>>::BSTArrayConstIterator(BSTTuple<CombatMathUtilities::LineSegment, float> const *);
template BSTArrayIterator<BSTTuple<BSFastNavmeshEdgeHandle, float>>::BSTArrayIterator(BSTTuple<BSFastNavmeshEdgeHandle, float> *);
template BSTArrayIterator<BSTTuple<CombatMathUtilities::LineSegment, float>>::BSTArrayIterator(BSTTuple<CombatMathUtilities::LineSegment, float> *);
template BSTTuple<BSFastNavmeshEdgeHandle, float>::BSTTuple(BSFastNavmeshEdgeHandle const &, float const &);
template BSTTuple<CombatMathUtilities::LineSegment, float>::BSTTuple(CombatMathUtilities::LineSegment const &, float const &);
template NiPointer<DetectionState>::NiPointer(DetectionState *);
template BSTArray<BSTTuple<BSFastNavmeshEdgeHandle, float>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTTuple<CombatMathUtilities::LineSegment, float>, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTTuple<BSFastNavmeshEdgeHandle, float>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTTuple<CombatMathUtilities::LineSegment, float>>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTTuple<BSFastNavmeshEdgeHandle, float>>::~BSTArrayIterator();
template BSTArrayIterator<BSTTuple<CombatMathUtilities::LineSegment, float>>::~BSTArrayIterator();
template bool BSTArrayConstIterator<BSTTuple<BSFastNavmeshEdgeHandle, float>>::operator!=(BSTArrayConstIterator<BSTTuple<BSFastNavmeshEdgeHandle, float>> const &) const;
template bool BSTArrayConstIterator<BSTTuple<CombatMathUtilities::LineSegment, float>>::operator!=(BSTArrayConstIterator<BSTTuple<CombatMathUtilities::LineSegment, float>> const &) const;
template BSTTuple<CombatMathUtilities::LineSegment, float> & BSTArray<BSTTuple<CombatMathUtilities::LineSegment, float>, BSScrapArrayAllocator>::operator[](unsigned int);
template BSFastNavmeshEdgeHandle const & BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSTTuple<BSFastNavmeshEdgeHandle, float> & BSTArrayIterator<BSTTuple<BSFastNavmeshEdgeHandle, float>>::operator*() const;
template BSTTuple<CombatMathUtilities::LineSegment, float> & BSTArrayIterator<BSTTuple<CombatMathUtilities::LineSegment, float>>::operator*() const;
template BSTArrayIterator<BSTTuple<BSFastNavmeshEdgeHandle, float>> & BSTArrayIterator<BSTTuple<BSFastNavmeshEdgeHandle, float>>::operator++();
template BSTArrayIterator<BSTTuple<CombatMathUtilities::LineSegment, float>> & BSTArrayIterator<BSTTuple<CombatMathUtilities::LineSegment, float>>::operator++();
template unsigned int BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::Add(BSFastNavmeshEdgeHandle &&);
template unsigned int BSTArray<BSTTuple<BSFastNavmeshEdgeHandle, float>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<CombatMathUtilities::LineSegment, float>, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<BSTTuple<BSFastNavmeshEdgeHandle, float>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTTuple<CombatMathUtilities::LineSegment, float>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTTuple<BSFastNavmeshEdgeHandle, float>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<CombatMathUtilities::LineSegment, float>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template BSFastNavmeshEdgeHandle const & BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::GetAt(unsigned int) const;
template struct Emit<float (*)(DETECTION_PRIORITY), &GetDetectionPriorityThreshold>;
template bool BSTArray<BSTTuple<BSFastNavmeshEdgeHandle, float>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTTuple<CombatMathUtilities::LineSegment, float>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTArray<BSTTuple<CombatMathUtilities::LineSegment, float>, BSScrapArrayAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template struct Emit<float (*)(float), &NiATan>;
template void BSTArray<BSTTuple<CombatMathUtilities::LineSegment, float>, BSScrapArrayAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<BSTTuple<BSFastNavmeshEdgeHandle, float>> BSTArray<BSTTuple<BSFastNavmeshEdgeHandle, float>, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BSTTuple<CombatMathUtilities::LineSegment, float>> BSTArray<BSTTuple<CombatMathUtilities::LineSegment, float>, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BSTTuple<BSFastNavmeshEdgeHandle, float>> BSTArray<BSTTuple<BSFastNavmeshEdgeHandle, float>, BSScrapArrayAllocator>::end();
template BSTArrayIterator<BSTTuple<CombatMathUtilities::LineSegment, float>> BSTArray<BSTTuple<CombatMathUtilities::LineSegment, float>, BSScrapArrayAllocator>::end();

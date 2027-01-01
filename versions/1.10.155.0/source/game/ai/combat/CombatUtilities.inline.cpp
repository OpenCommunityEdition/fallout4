// The inline functions and templates of headers that the original's compiler wrote out for CombatUtilities.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace CombatMathUtilities { class __declspec(dllexport) Line; }
namespace CombatMathUtilities { class __declspec(dllexport) Plane; }
class __declspec(dllexport) hkReferencedObject;
class __declspec(dllexport) CombatRange;
class __declspec(dllexport) BGSAttackData;
struct __declspec(dllexport) FindTriangleForLocationFilterCheckDeltaZ;
class __declspec(dllexport) CombatInventory;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsttuple.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bspathfind.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatinventory.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/detection/detectionstate.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "shared/ai/bgsattackdata.h"

template unsigned int BSTArray<BSTTuple<BSFastNavmeshEdgeHandle, float>, BSScrapArrayAllocator>::Add<BSFastNavmeshEdgeHandle, float>(BSFastNavmeshEdgeHandle, float);
template unsigned int BSTArray<BSTTuple<CombatMathUtilities::LineSegment, float>, BSScrapArrayAllocator>::Add<CombatMathUtilities::LineSegment, float>(CombatMathUtilities::LineSegment, float);
template void BSTArray<BSTTuple<BSFastNavmeshEdgeHandle, float>, BSScrapArrayAllocator>::ConstructItems<BSFastNavmeshEdgeHandle, float>(unsigned int, unsigned int, BSFastNavmeshEdgeHandle, float);
template void BSTArray<BSTTuple<CombatMathUtilities::LineSegment, float>, BSScrapArrayAllocator>::ConstructItems<CombatMathUtilities::LineSegment, float>(unsigned int, unsigned int, CombatMathUtilities::LineSegment, float);
template CombatMathUtilities::SweptShape<CombatMathUtilities::Sphere> CombatMathUtilities::CreateMovingShape<CombatMathUtilities::Sphere>(CombatMathUtilities::Sphere const &, NiPoint3 const &);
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
template BSTArray<BSTTuple<BSFastNavmeshEdgeHandle, float>, BSScrapArrayAllocator>::~BSTArray<BSTTuple<BSFastNavmeshEdgeHandle, float>, BSScrapArrayAllocator>();
template BSTArray<BSTTuple<CombatMathUtilities::LineSegment, float>, BSScrapArrayAllocator>::~BSTArray<BSTTuple<CombatMathUtilities::LineSegment, float>, BSScrapArrayAllocator>();
template BSTArrayConstIterator<BSTTuple<BSFastNavmeshEdgeHandle, float>>::~BSTArrayConstIterator<BSTTuple<BSFastNavmeshEdgeHandle, float>>();
template BSTArrayConstIterator<BSTTuple<CombatMathUtilities::LineSegment, float>>::~BSTArrayConstIterator<BSTTuple<CombatMathUtilities::LineSegment, float>>();
template BSTArrayIterator<BSTTuple<BSFastNavmeshEdgeHandle, float>>::~BSTArrayIterator<BSTTuple<BSFastNavmeshEdgeHandle, float>>();
template BSTArrayIterator<BSTTuple<CombatMathUtilities::LineSegment, float>>::~BSTArrayIterator<BSTTuple<CombatMathUtilities::LineSegment, float>>();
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
template bool BSTArray<BSTTuple<BSFastNavmeshEdgeHandle, float>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTTuple<CombatMathUtilities::LineSegment, float>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTArray<BSTTuple<CombatMathUtilities::LineSegment, float>, BSScrapArrayAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTTuple<CombatMathUtilities::LineSegment, float>, BSScrapArrayAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<BSTTuple<BSFastNavmeshEdgeHandle, float>> BSTArray<BSTTuple<BSFastNavmeshEdgeHandle, float>, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BSTTuple<CombatMathUtilities::LineSegment, float>> BSTArray<BSTTuple<CombatMathUtilities::LineSegment, float>, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BSTTuple<BSFastNavmeshEdgeHandle, float>> BSTArray<BSTTuple<BSFastNavmeshEdgeHandle, float>, BSScrapArrayAllocator>::end();
template BSTArrayIterator<BSTTuple<CombatMathUtilities::LineSegment, float>> BSTArray<BSTTuple<CombatMathUtilities::LineSegment, float>, BSScrapArrayAllocator>::end();

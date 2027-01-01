// The inline functions and templates of headers that the original's compiler wrote out for CombatPathingRequest.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) BSNavmeshTriLocation;
namespace CombatMathUtilities { class __declspec(dllexport) ShapeCollection; }
#ifdef BETAVERSION
struct __declspec(dllexport) BSNavmeshTriHandle;
#endif

#include "bscore/bstarray.h"
#include "bscore/bsttuple.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bsnavmeshhandles.h"
#include "bspathfinding/bspathingstart.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bspathingstreamhelper.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatmathutilities.h"
#ifdef BETAVERSION
#include "bscore/bstsmallarray.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void CombatMathUtilities::ShapeCollection::AddShape<CombatMathUtilities::GenericShape>(CombatMathUtilities::GenericShape const &, unsigned short);
template void CombatMathUtilities::ShapeCollection::AddShape<CombatMathUtilities::GenericShape>(CombatMathUtilities::GenericShape const &, unsigned short, CombatFlagsT<char>);
template bool BSPathingStreamRead::Read<BSNavmeshTriLocation>(BSNavmeshTriLocation &);
template BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>>, BSTArrayHeapAllocator>::BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>>, BSTArrayHeapAllocator>();
template BSTArray<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSNavmeshEdgeHandle, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSNavmeshTriLocation, BSTArrayHeapAllocator>::BSTArray();
template BSTTuple<unsigned char, unsigned char>::BSTTuple();
template BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>>::BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>>();
template BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>::BSTTuple();
template BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>>, BSTArrayHeapAllocator>::~BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>>, BSTArrayHeapAllocator>();
template BSTArray<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSNavmeshEdgeHandle, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSNavmeshTriLocation, BSTArrayHeapAllocator>::~BSTArray();
template BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>> & BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation> & BSTArray<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSFastNavmeshTriLocation const & BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSNavmeshEdgeHandle & BSTArray<BSNavmeshEdgeHandle, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSNavmeshTriLocation & BSTArray<BSNavmeshTriLocation, BSTArrayHeapAllocator>::operator[](unsigned int);
template void BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSNavmeshEdgeHandle, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSNavmeshTriLocation, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSNavmeshEdgeHandle, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSNavmeshTriLocation, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSNavmeshEdgeHandle, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSNavmeshTriLocation, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template struct Emit<bool (*)(BSPathingStreamRead &, BSNavmeshTriLocation &), &BSPathingStream::Trait<BSNavmeshTriLocation>::Read>;
template bool BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSNavmeshEdgeHandle, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSNavmeshTriLocation, BSTArrayHeapAllocator>::SetSize(unsigned int);
template BSTArrayConstIterator<BSPathingStart> BSTArray<BSPathingStart, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSPathingStart> BSTArray<BSPathingStart, BSTArrayHeapAllocator>::end() const;

#ifdef BETAVERSION
template bool BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>::AppendTo<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>(BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>> &) const;
template BSTTuple<unsigned char, unsigned char> && std::move<BSTTuple<unsigned char, unsigned char> &>(BSTTuple<unsigned char, unsigned char> &);
template BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>> && std::move<BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>> &>(BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>> &);
template BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation> && std::move<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation> &>(BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation> &);
template BSNavmeshEdgeHandle && std::move<BSNavmeshEdgeHandle &>(BSNavmeshEdgeHandle &);
template BSNavmeshTriLocation && std::move<BSNavmeshTriLocation &>(BSNavmeshTriLocation &);
template BSTTuple<unsigned char, unsigned char>::BSTTuple(unsigned char const &, unsigned char const &);
template BSTTuple<unsigned char, unsigned char>::BSTTuple(BSTTuple<unsigned char, unsigned char> const &);
template BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>>::BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>>(BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation> const &, BSTTuple<unsigned char, unsigned char> const &);
template BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>::BSTTuple(BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation> const &);
template BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>::BSTTuple(BSNavmeshTriLocation const &, BSNavmeshTriLocation const &);
template BSTTuple<unsigned char, unsigned char> & BSTTuple<unsigned char, unsigned char>::operator=(BSTTuple<unsigned char, unsigned char> &&);
template BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>> & BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>>::operator=(BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>> &&);
template BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation> & BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>::operator=(BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation> &&);
template BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>> const & BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation> const & BSTArray<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template unsigned int BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>>, BSTArrayHeapAllocator>::Add();
template unsigned int BSTArray<BSNavmeshEdgeHandle, BSTArrayHeapAllocator>::Add(BSNavmeshEdgeHandle &&);
template unsigned int BSTArray<BSNavmeshTriLocation, BSTArrayHeapAllocator>::Add(BSNavmeshTriLocation &&);
template unsigned int BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSNavmeshEdgeHandle, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSNavmeshTriLocation, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTTuple<unsigned char, unsigned char>::Set(BSTTuple<unsigned char, unsigned char> &&);
template void BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>>::Set(BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>> &&);
template void BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>::Set(BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation> &&);
template bool BSTArray<BSNavmeshEdgeHandle, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSNavmeshTriLocation, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
#endif

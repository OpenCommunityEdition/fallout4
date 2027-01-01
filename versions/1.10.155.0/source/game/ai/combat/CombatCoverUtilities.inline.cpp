// The inline functions and templates of headers that the original's compiler wrote out for CombatCoverUtilities.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatRange;
class __declspec(dllexport) NiSystemDesc;
class __declspec(dllexport) CombatController;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkcollisionquery.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bspathfinding/bsnavmeshcoveredge.h"
#include "bspathfinding/bsnavmeshhandles.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bspathingdoor.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bspathingstreamhelper.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatmathutilities.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nisystem/nisystemdesc.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int BSTArray<BSTTuple<unsigned char, float>, BSTSmallArrayHeapAllocator<512>>::Add<unsigned char, float>(unsigned char, float);
template unsigned int BSTArray<BSTTuple<bhkCollisionQueryResultHandle, float>, BSTArrayHeapAllocator>::Add<bhkCollisionQueryResultHandle, float>(bhkCollisionQueryResultHandle, float);
template void AllocateSufficient<BSTTuple<bhkCollisionQueryResultHandle, float>, BSTArrayHeapAllocator>(BSTArray<BSTTuple<bhkCollisionQueryResultHandle, float>, BSTArrayHeapAllocator> &, unsigned int);
template void BSTArray<BSTTuple<unsigned char, float>, BSTSmallArrayHeapAllocator<512>>::ConstructItems<unsigned char, float>(unsigned int, unsigned int, unsigned char, float);
template void BSTArray<BSTTuple<bhkCollisionQueryResultHandle, float>, BSTArrayHeapAllocator>::ConstructItems<bhkCollisionQueryResultHandle, float>(unsigned int, unsigned int, bhkCollisionQueryResultHandle, float);
template bool BSPathingStreamRead::Read<BSNavmeshInfo *>(BSNavmeshInfo *&);
template bool BSPathingStreamRead::Read<BSNavmeshEdgeHandle>(BSNavmeshEdgeHandle &);
template bool BSPathingStreamRead::Read<BSNavmeshTriHandle>(BSNavmeshTriHandle &);
template BSTArray<float, BSTSmallArrayHeapAllocator<24>>::BSTArray();
template BSTArray<float, BSTSmallArrayHeapAllocator<128>>::BSTArray();
template BSTArray<BSTTuple<unsigned char, float>, BSTSmallArrayHeapAllocator<512>>::BSTArray();
template BSTArray<BSTTuple<bhkCollisionQueryResultHandle, float>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NiPoint3, BSTArrayHeapAllocator>::BSTArray(BSTArray<NiPoint3, BSTArrayHeapAllocator> const &);
template BSTArrayConstIterator<BSTTuple<bhkCollisionQueryResultHandle, float>>::BSTArrayConstIterator(BSTTuple<bhkCollisionQueryResultHandle, float> const *);
template BSTArrayConstIterator<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount> const *);
template BSTArrayIterator<BSTTuple<bhkCollisionQueryResultHandle, float>>::BSTArrayIterator(BSTTuple<bhkCollisionQueryResultHandle, float> *);
template BSTArrayIterator<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayIterator(BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount> *);
template BSTSmallArray<float, 6>::BSTSmallArray();
template BSTSmallArray<float, 32>::BSTSmallArray();
template BSTSmallArray<BSTTuple<unsigned char, float>, 64>::BSTSmallArray();
template BSTTuple<unsigned char, float>::BSTTuple(unsigned char const &, float const &);
template BSTTuple<bhkCollisionQueryResultHandle, float>::BSTTuple(bhkCollisionQueryResultHandle const &, float const &);
template NiPointer<CombatAimController>::NiPointer(NiPointer<CombatAimController> const &);
template BSTArray<float, BSTSmallArrayHeapAllocator<24>>::~BSTArray();
template BSTArray<float, BSTSmallArrayHeapAllocator<128>>::~BSTArray();
template BSTArray<BSTTuple<unsigned char, float>, BSTSmallArrayHeapAllocator<512>>::~BSTArray();
template BSTArray<BSTTuple<bhkCollisionQueryResultHandle, float>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTTuple<bhkCollisionQueryResultHandle, float>>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTTuple<bhkCollisionQueryResultHandle, float>>::~BSTArrayIterator();
template BSTArrayIterator<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayIterator();
template bool BSTArrayConstIterator<BSTTuple<bhkCollisionQueryResultHandle, float>>::operator!=(BSTArrayConstIterator<BSTTuple<bhkCollisionQueryResultHandle, float>> const &) const;
template bool BSTArrayConstIterator<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>>::operator!=(BSTArrayConstIterator<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> const &) const;
template float & BSTArray<float, BSTSmallArrayHeapAllocator<24>>::operator[](unsigned int);
template BSTTuple<bhkCollisionQueryResultHandle, float> & BSTArray<BSTTuple<bhkCollisionQueryResultHandle, float>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<bhkCollisionQueryResultHandle, float> const & BSTArray<BSTTuple<bhkCollisionQueryResultHandle, float>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template unsigned int BSTArray<BSTTuple<unsigned char, float>, BSTSmallArrayHeapAllocator<512>>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<bhkCollisionQueryResultHandle, float>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTTuple<unsigned char, float>, BSTSmallArrayHeapAllocator<512>>::Clear(bool);
template void BSTArray<BSTTuple<bhkCollisionQueryResultHandle, float>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<unsigned char, float>, BSTSmallArrayHeapAllocator<512>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<bhkCollisionQueryResultHandle, float>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTTuple<unsigned char, float> const & BSTArray<BSTTuple<unsigned char, float>, BSTSmallArrayHeapAllocator<512>>::GetAt(unsigned int) const;
template unsigned int BSTArray<BSTTuple<bhkCollisionQueryResultHandle, float>, BSTArrayHeapAllocator>::QAllocSize() const;
template struct Emit<bool (*)(BSPathingStreamRead &, BSNavmeshInfo *&), &BSPathingStream::Trait<BSNavmeshInfo *>::Read>;
template struct Emit<bool (*)(BSPathingStreamRead &, BSNavmeshEdgeHandle &), &BSPathingStream::Trait<BSNavmeshEdgeHandle>::Read>;
template struct Emit<bool (*)(BSPathingStreamRead &, BSNavmeshTriHandle &), &BSPathingStream::Trait<BSNavmeshTriHandle>::Read>;
template bool BSTArray<BSTTuple<bhkCollisionQueryResultHandle, float>, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template BSTArrayIterator<float> BSTArray<float, BSTSmallArrayHeapAllocator<128>>::begin();
template BSTArrayIterator<BSTTuple<bhkCollisionQueryResultHandle, float>> BSTArray<BSTTuple<bhkCollisionQueryResultHandle, float>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<float> BSTArray<float, BSTSmallArrayHeapAllocator<128>>::end();
template BSTArrayIterator<BSTTuple<bhkCollisionQueryResultHandle, float>> BSTArray<BSTTuple<bhkCollisionQueryResultHandle, float>, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::end();

// The inline functions and templates of headers that the original's compiler wrote out for CombatCoverUtilities.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatRange;
class __declspec(dllexport) NiSystemDesc;
class __declspec(dllexport) CombatController;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bspathfinding/bsnavmeshhandles.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bspathingdoor.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bspathingstreamhelper.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatdefs.h"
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
template void BSTArray<BSTTuple<unsigned char, float>, BSTSmallArrayHeapAllocator<512>>::ConstructItems<unsigned char, float>(unsigned int, unsigned int, unsigned char, float);
template bool BSPathingStreamRead::Read<BSNavmeshInfo *>(BSNavmeshInfo *&);
template bool BSPathingStreamRead::Read<BSNavmeshEdgeHandle>(BSNavmeshEdgeHandle &);
template bool BSPathingStreamRead::Read<BSNavmeshTriHandle>(BSNavmeshTriHandle &);
template BSTArray<float, BSTSmallArrayHeapAllocator<24>>::BSTArray<float, BSTSmallArrayHeapAllocator<24>>();
template BSTArray<float, BSTSmallArrayHeapAllocator<128>>::BSTArray<float, BSTSmallArrayHeapAllocator<128>>();
template BSTArray<BSTTuple<unsigned char, float>, BSTSmallArrayHeapAllocator<512>>::BSTArray<BSTTuple<unsigned char, float>, BSTSmallArrayHeapAllocator<512>>();
template BSTArray<NiPoint3, BSTArrayHeapAllocator>::BSTArray(BSTArray<NiPoint3, BSTArrayHeapAllocator> const &);
template BSTArrayConstIterator<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> const *);
template BSTArrayIterator<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>>::BSTArrayIterator(BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> *);
template BSTSmallArray<float, 6>::BSTSmallArray();
template BSTSmallArray<float, 32>::BSTSmallArray();
template BSTSmallArray<BSTTuple<unsigned char, float>, 64>::BSTSmallArray();
template BSTTuple<unsigned char, float>::BSTTuple(unsigned char const &, float const &);
template NiPointer<CombatAimController>::NiPointer(NiPointer<CombatAimController> const &);
template BSTArray<float, BSTSmallArrayHeapAllocator<24>>::~BSTArray<float, BSTSmallArrayHeapAllocator<24>>();
template BSTArray<float, BSTSmallArrayHeapAllocator<128>>::~BSTArray<float, BSTSmallArrayHeapAllocator<128>>();
template BSTArray<BSTTuple<unsigned char, float>, BSTSmallArrayHeapAllocator<512>>::~BSTArray<BSTTuple<unsigned char, float>, BSTSmallArrayHeapAllocator<512>>();
template BSTArrayConstIterator<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>>::~BSTArrayIterator();
template bool BSTArrayConstIterator<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>>::operator!=(BSTArrayConstIterator<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>> const &) const;
template float & BSTArray<float, BSTSmallArrayHeapAllocator<24>>::operator[](unsigned int);
template unsigned int BSTArray<BSTTuple<unsigned char, float>, BSTSmallArrayHeapAllocator<512>>::AddUninitialized();
template void BSTArray<BSTTuple<unsigned char, float>, BSTSmallArrayHeapAllocator<512>>::Clear(bool);
template void BSTArray<BSTTuple<unsigned char, float>, BSTSmallArrayHeapAllocator<512>>::DestructItems(unsigned int, unsigned int);
template BSTTuple<unsigned char, float> const & BSTArray<BSTTuple<unsigned char, float>, BSTSmallArrayHeapAllocator<512>>::GetAt(unsigned int) const;
template struct Emit<bool (*)(BSPathingStreamRead &, BSNavmeshInfo *&), &BSPathingStream::Trait<BSNavmeshInfo *>::Read>;
template struct Emit<bool (*)(BSPathingStreamRead &, BSNavmeshEdgeHandle &), &BSPathingStream::Trait<BSNavmeshEdgeHandle>::Read>;
template struct Emit<bool (*)(BSPathingStreamRead &, BSNavmeshTriHandle &), &BSPathingStream::Trait<BSNavmeshTriHandle>::Read>;
template BSTArrayIterator<float> BSTArray<float, BSTSmallArrayHeapAllocator<128>>::begin();
template BSTArrayIterator<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<float> BSTArray<float, BSTSmallArrayHeapAllocator<128>>::end();
template BSTArrayIterator<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::end();

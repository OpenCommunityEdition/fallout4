// The inline functions and templates of headers that the original's compiler wrote out for PipboyInventoryMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) PipboyInventoryData;

#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/pipboyarray.h"
#include "game/interface/pipboyinventorydata.h"
#include "game/interface/pipboyobject.h"
#include "game/interface/pipboyprimitivevalue.h"

template void PipboyArray::CopyPrimitivesTo<unsigned int>(BSTArray<unsigned int, BSTArrayHeapAllocator> &) const;
template PipboyPrimitiveValue<bool> const * PipboyArray::GetElement<PipboyPrimitiveValue<bool>>(unsigned int) const;
template PipboyPrimitiveValue<unsigned int> const * PipboyObject::GetMember<PipboyPrimitiveValue<unsigned int>>(BSFixedString const &) const;
template PipboyPrimitiveValue<bool> const * PipboyObject::GetMember<PipboyPrimitiveValue<bool>>(BSFixedString const &) const;

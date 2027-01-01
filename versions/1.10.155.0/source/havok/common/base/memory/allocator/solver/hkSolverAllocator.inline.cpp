// The inline functions and templates of headers that the original's compiler wrote out for hkSolverAllocator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkSolverAllocator;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/memory/allocator/solver/hksolverallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/memory/allocator/solver/hksolverallocator.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void hkArrayUtil::construct<hkSolverAllocator::Element>(hkSolverAllocator::Element *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkSolverAllocator::Element>(hkSolverAllocator::Element *, int, hkTrait::TraitBool<1>);
template hkArrayBase<hkSolverAllocator::Element>::hkArrayBase(hkSolverAllocator::Element *, int, int);
template hkArrayBase<hkSolverAllocator::Element>::~hkArrayBase();
template hkSolverAllocator::Element & hkArrayBase<hkSolverAllocator::Element>::operator[](int);
template void hkArrayBase<hkSolverAllocator::Element>::_setData(hkSolverAllocator::Element *, int, int, hkTrait::TraitBool<1>);
template void hkArrayBase<hkSolverAllocator::Element>::_setDataUnchecked(hkSolverAllocator::Element *, int, int);
template hkSolverAllocator::Element & hkArrayBase<hkSolverAllocator::Element>::back();
template hkSolverAllocator::Element * hkArrayBase<hkSolverAllocator::Element>::expandByUnchecked(int);
template int hkArrayBase<hkSolverAllocator::Element>::getCapacity() const;
template struct Emit<char * (hkSolverAllocator::Element::*)(), &hkSolverAllocator::Element::getEnd>;
template int hkArrayBase<hkSolverAllocator::Element>::getSize() const;
template void hkArrayBase<hkSolverAllocator::Element>::popBack(int);
template void hkArrayBase<hkSolverAllocator::Element>::removeAtAndCopy(int);
template void hkArrayBase<hkSolverAllocator::Element>::setDataUserFree(hkSolverAllocator::Element *, int, int);

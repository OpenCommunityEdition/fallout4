// The inline functions and templates of headers that the original's compiler wrote out for hkSignalSlots.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkSignal;
struct __declspec(dllexport) hkSlot;

#include "havok/common/base/types/hkptrandint.h"
#include "havok/common/base/types/hksignalslots.h"
#include "havok/source/common/base/types/hkptrandint.h"
#include "havok/source/common/base/types/hksignalslots.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template void hkPtrAndInt<hkSlot, unsigned int, 3>::operator=(hkPtrAndInt<hkSlot, unsigned int, 3> const &);
template struct EmitConversion<hkPtrAndInt<hkSlot, unsigned int, 3>, hkSlot *>;

// The inline functions and templates of headers that the original's compiler wrote out for NiTimeController.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiTimeController;

#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nimath.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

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

template void NiBinaryStreamLoad<NiTFlags<unsigned short, NiTimeController>>(NiBinaryStream &, NiTFlags<unsigned short, NiTimeController> *, unsigned int);
template void NiBinaryStreamSave<NiTFlags<unsigned short, NiTimeController>>(NiBinaryStream &, NiTFlags<unsigned short, NiTimeController> const *, unsigned int);
template void NiStreamLoadBinary<NiTFlags<unsigned short, NiTimeController>>(NiStream &, NiTFlags<unsigned short, NiTimeController> &);
template void NiStreamSaveBinary<NiTFlags<unsigned short, NiTimeController>>(NiStream &, NiTFlags<unsigned short, NiTimeController> const &);
template NiTFlags<unsigned short, NiTimeController>::NiTFlags(unsigned short const &);
template bool NiPointer<NiTimeController>::operator!=(NiTimeController *) const;
template struct EmitConversion<NiTFlags<unsigned short, NiTimeController>, unsigned short>;
template unsigned short NiTFlags<unsigned short, NiTimeController>::GetField(unsigned short, unsigned short) const;
template struct Emit<float (*)(float, float), &NiFmod>;

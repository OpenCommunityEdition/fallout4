// The inline functions and templates of headers that the original's compiler wrote out for NiLookAtInterpolator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiLookAtInterpolator;

#include "gamebryo/corelibs/nianimation/nilookatinterpolator.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template void NiBinaryStreamLoad<NiTFlags<unsigned short, NiLookAtInterpolator>>(NiBinaryStream &, NiTFlags<unsigned short, NiLookAtInterpolator> *, unsigned int);
template void NiBinaryStreamSave<NiTFlags<unsigned short, NiLookAtInterpolator>>(NiBinaryStream &, NiTFlags<unsigned short, NiLookAtInterpolator> const *, unsigned int);
template void NiStreamLoadBinary<NiTFlags<unsigned short, NiLookAtInterpolator>>(NiStream &, NiTFlags<unsigned short, NiLookAtInterpolator> &);
template void NiStreamSaveBinary<NiTFlags<unsigned short, NiLookAtInterpolator>>(NiStream &, NiTFlags<unsigned short, NiLookAtInterpolator> const &);
template NiTFlags<unsigned short, NiLookAtInterpolator>::NiTFlags(unsigned short const &);
template struct EmitConversion<NiTFlags<unsigned short, NiLookAtInterpolator>, unsigned short>;
template bool NiTFlags<unsigned short, NiLookAtInterpolator>::GetBit(unsigned short) const;
template unsigned short NiTFlags<unsigned short, NiLookAtInterpolator>::GetField(unsigned short, unsigned short) const;

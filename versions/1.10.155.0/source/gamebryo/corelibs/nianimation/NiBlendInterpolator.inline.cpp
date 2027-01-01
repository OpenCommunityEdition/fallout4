// The inline functions and templates of headers that the original's compiler wrote out for NiBlendInterpolator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiBlendInterpolator;
#ifdef BETAVERSION
class __declspec(dllexport) NiInterpolator;
#endif

#include <limits>
#include "gamebryo/corelibs/nianimation/niblendinterpolator.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#endif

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

template void NiBinaryStreamLoad<NiTFlags<unsigned char, NiBlendInterpolator>>(NiBinaryStream &, NiTFlags<unsigned char, NiBlendInterpolator> *, unsigned int);
template void NiBinaryStreamSave<NiTFlags<unsigned char, NiBlendInterpolator>>(NiBinaryStream &, NiTFlags<unsigned char, NiBlendInterpolator> const *, unsigned int);
template void NiStreamLoadBinary<char>(NiStream &, char &);
template void NiStreamLoadBinary<NiTFlags<unsigned char, NiBlendInterpolator>>(NiStream &, NiTFlags<unsigned char, NiBlendInterpolator> &);
template void NiStreamSaveBinary<char>(NiStream &, char const &);
template void NiStreamSaveBinary<NiTFlags<unsigned char, NiBlendInterpolator>>(NiStream &, NiTFlags<unsigned char, NiBlendInterpolator> const &);
template NiTFlags<unsigned char, NiBlendInterpolator>::NiTFlags(unsigned char const &);
template struct EmitConversion<NiTFlags<unsigned char, NiBlendInterpolator>, unsigned char>;
template struct Emit<float (*)(), &std::numeric_limits<float>::lowest>;
template struct Emit<float (*)(), &std::numeric_limits<float>::max>;

#ifdef BETAVERSION
template bool NiTFlags<unsigned char, NiBlendInterpolator>::GetBit(unsigned char) const;
#endif

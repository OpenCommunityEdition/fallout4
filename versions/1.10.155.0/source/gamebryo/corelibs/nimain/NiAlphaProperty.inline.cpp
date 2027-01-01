// The inline functions and templates of headers that the original's compiler wrote out for NiAlphaProperty.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiAlphaProperty;

#include "gamebryo/corelibs/nimain/nialphaproperty.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niproperty.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

template void NiBinaryStreamLoad<NiTFlags<unsigned short, NiProperty>>(NiBinaryStream &, NiTFlags<unsigned short, NiProperty> *, unsigned int);
template void NiBinaryStreamSave<NiTFlags<unsigned short, NiProperty>>(NiBinaryStream &, NiTFlags<unsigned short, NiProperty> const *, unsigned int);
template void NiStreamLoadBinary<unsigned char>(NiStream &, unsigned char &);
template void NiStreamLoadBinary<NiTFlags<unsigned short, NiProperty>>(NiStream &, NiTFlags<unsigned short, NiProperty> &);
template void NiStreamSaveBinary<unsigned char>(NiStream &, unsigned char const &);
template void NiStreamSaveBinary<NiTFlags<unsigned short, NiProperty>>(NiStream &, NiTFlags<unsigned short, NiProperty> const &);
template NiPointer<NiAlphaProperty>::NiPointer();
template unsigned short NiTFlags<unsigned short, NiProperty>::GetField(unsigned short, unsigned short) const;

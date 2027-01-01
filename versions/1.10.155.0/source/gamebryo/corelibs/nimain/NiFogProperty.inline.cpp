// The inline functions and templates of headers that the original's compiler wrote out for NiFogProperty.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiFogProperty;

#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nifogproperty.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

template void NiBinaryStreamLoad<NiTFlags<unsigned short, NiFogProperty>>(NiBinaryStream &, NiTFlags<unsigned short, NiFogProperty> *, unsigned int);
template void NiBinaryStreamSave<NiTFlags<unsigned short, NiFogProperty>>(NiBinaryStream &, NiTFlags<unsigned short, NiFogProperty> const *, unsigned int);
template void NiStreamLoadBinary<NiTFlags<unsigned short, NiFogProperty>>(NiStream &, NiTFlags<unsigned short, NiFogProperty> &);
template void NiStreamSaveBinary<NiTFlags<unsigned short, NiFogProperty>>(NiStream &, NiTFlags<unsigned short, NiFogProperty> const &);
template NiPointer<NiFogProperty>::NiPointer<NiFogProperty>();
template NiTFlags<unsigned short, NiFogProperty>::NiTFlags<unsigned short, NiFogProperty>();
template NiPointer<NiFogProperty>::~NiPointer<NiFogProperty>();
template NiPointer<NiFogProperty> & NiPointer<NiFogProperty>::operator=(NiFogProperty *);
template NiTFlags<unsigned short, NiFogProperty> & NiTFlags<unsigned short, NiFogProperty>::operator=(unsigned short const &);
template NiFogProperty * NiPointer<NiFogProperty>::Acquire(NiFogProperty *);
template bool NiTFlags<unsigned short, NiFogProperty>::GetBit(unsigned short) const;
template unsigned short NiTFlags<unsigned short, NiFogProperty>::GetField(unsigned short, unsigned short) const;
template void NiPointer<NiFogProperty>::Release(NiFogProperty *);
template void NiTFlags<unsigned short, NiFogProperty>::SetField(unsigned short, unsigned short, unsigned short);

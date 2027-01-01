// The inline functions and templates of headers that the original's compiler wrote out for NiAdditionalGeometryData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiAdditionalGeometryData;

#include <new>
#include "gamebryo/corelibs/nimain/niadditionalgeometrydata.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/nistream.h"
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

template void NiBinaryStreamLoad<NiTFlags<unsigned char, NiAdditionalGeometryData::NiAGDDataStream>>(NiBinaryStream &, NiTFlags<unsigned char, NiAdditionalGeometryData::NiAGDDataStream> *, unsigned int);
template void NiBinaryStreamSave<NiTFlags<unsigned char, NiAdditionalGeometryData::NiAGDDataStream>>(NiBinaryStream &, NiTFlags<unsigned char, NiAdditionalGeometryData::NiAGDDataStream> const *, unsigned int);
template void NiStreamLoadBinary<NiTFlags<unsigned char, NiAdditionalGeometryData::NiAGDDataStream>>(NiStream &, NiTFlags<unsigned char, NiAdditionalGeometryData::NiAGDDataStream> &);
template void NiStreamLoadBinary<void>(NiStream &, void *, unsigned int, unsigned int *, unsigned int);
template void NiStreamSaveBinary<NiTFlags<unsigned char, NiAdditionalGeometryData::NiAGDDataStream>>(NiStream &, NiTFlags<unsigned char, NiAdditionalGeometryData::NiAGDDataStream> const &);
template NiTFlags<unsigned char, NiAdditionalGeometryData::NiAGDDataStream>::NiTFlags();
template NiTFlags<unsigned char, NiAdditionalGeometryData::NiAGDDataStream> & NiTFlags<unsigned char, NiAdditionalGeometryData::NiAGDDataStream>::operator=(unsigned char const &);
template struct EmitConversion<NiTFlags<unsigned char, NiAdditionalGeometryData::NiAGDDataStream>, unsigned char>;
template struct Emit<unsigned char (NiAdditionalGeometryData::NiAGDDataStream::*)(NiGeometryData::Consistency) const, &NiAdditionalGeometryData::NiAGDDataStream::ConvertFromConsistency>;
template struct Emit<NiGeometryData::Consistency (NiAdditionalGeometryData::NiAGDDataStream::*)(unsigned char) const, &NiAdditionalGeometryData::NiAGDDataStream::ConvertToConsistency>;
template bool NiTFlags<unsigned char, NiAdditionalGeometryData::NiAGDDataStream>::GetBit(unsigned char) const;
template struct Emit<bool (NiAdditionalGeometryData::NiAGDDataStream::*)(unsigned char) const, &NiAdditionalGeometryData::NiAGDDataStream::GetBit>;
template struct Emit<NiGeometryData::Consistency (NiAdditionalGeometryData::NiAGDDataStream::*)() const, &NiAdditionalGeometryData::NiAGDDataStream::GetConsistency>;
template struct Emit<bool (NiAdditionalGeometryData::NiAGDDataStream::*)() const, &NiAdditionalGeometryData::NiAGDDataStream::GetKeep>;
template struct Emit<void (*)(NiBinaryStream &, void *, unsigned int, unsigned int *, unsigned int), &NiBinaryStreamLoad>;
template struct Emit<void (*)(NiBinaryStream &, const void *, unsigned int, unsigned int *, unsigned int), &NiBinaryStreamSave>;
template struct Emit<void (*)(NiStream &, const void *, unsigned int, unsigned int *, unsigned int), &NiStreamSaveBinary>;
template void NiTFlags<unsigned char, NiAdditionalGeometryData::NiAGDDataStream>::SetBit(bool, unsigned char);
template struct Emit<void (NiAdditionalGeometryData::NiAGDDataStream::*)(bool, unsigned char), &NiAdditionalGeometryData::NiAGDDataStream::SetBit>;
template struct Emit<void (NiAdditionalGeometryData::NiAGDDataStream::*)(NiGeometryData::Consistency), &NiAdditionalGeometryData::NiAGDDataStream::SetConsistency>;
template struct Emit<void (NiAdditionalGeometryData::NiAGDDataStream::*)(bool), &NiAdditionalGeometryData::NiAGDDataStream::SetKeep>;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) NiAdditionalGeometryData::NiAGDDataBlock(); }
#pragma inline_depth()

// The inline functions and templates of headers that the original's compiler wrote out for NiAdditionalGeometryData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiAdditionalGeometryData;

#include "gamebryo/corelibs/nimain/niadditionalgeometrydata.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

template void NiBinaryStreamLoad<NiTFlags<unsigned char, NiAdditionalGeometryData::NiAGDDataStream>>(NiBinaryStream &, NiTFlags<unsigned char, NiAdditionalGeometryData::NiAGDDataStream> *, unsigned int);
template void NiBinaryStreamSave<NiTFlags<unsigned char, NiAdditionalGeometryData::NiAGDDataStream>>(NiBinaryStream &, NiTFlags<unsigned char, NiAdditionalGeometryData::NiAGDDataStream> const *, unsigned int);
template void NiStreamLoadBinary<NiTFlags<unsigned char, NiAdditionalGeometryData::NiAGDDataStream>>(NiStream &, NiTFlags<unsigned char, NiAdditionalGeometryData::NiAGDDataStream> &);
template void NiStreamLoadBinary<void>(NiStream &, void *, unsigned int, unsigned int *, unsigned int);
template void NiStreamSaveBinary<NiTFlags<unsigned char, NiAdditionalGeometryData::NiAGDDataStream>>(NiStream &, NiTFlags<unsigned char, NiAdditionalGeometryData::NiAGDDataStream> const &);
template NiTFlags<unsigned char, NiAdditionalGeometryData::NiAGDDataStream>::NiTFlags<unsigned char, NiAdditionalGeometryData::NiAGDDataStream>();
template NiTFlags<unsigned char, NiAdditionalGeometryData::NiAGDDataStream> & NiTFlags<unsigned char, NiAdditionalGeometryData::NiAGDDataStream>::operator=(unsigned char const &);
template bool NiTFlags<unsigned char, NiAdditionalGeometryData::NiAGDDataStream>::GetBit(unsigned char) const;
template void NiTFlags<unsigned char, NiAdditionalGeometryData::NiAGDDataStream>::SetBit(bool, unsigned char);

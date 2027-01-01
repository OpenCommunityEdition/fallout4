// The inline functions and templates of headers that the original's compiler wrote out for NiLightColorController.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiLightColorController;
class __declspec(dllexport) NiLight;

#include "gamebryo/corelibs/nianimation/nilightcolorcontroller.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

template void NiBinaryStreamLoad<NiTFlags<unsigned short, NiLightColorController>>(NiBinaryStream &, NiTFlags<unsigned short, NiLightColorController> *, unsigned int);
template void NiBinaryStreamSave<NiTFlags<unsigned short, NiLightColorController>>(NiBinaryStream &, NiTFlags<unsigned short, NiLightColorController> const *, unsigned int);
template void NiStreamLoadBinary<NiTFlags<unsigned short, NiLightColorController>>(NiStream &, NiTFlags<unsigned short, NiLightColorController> &);
template void NiStreamSaveBinary<NiTFlags<unsigned short, NiLightColorController>>(NiStream &, NiTFlags<unsigned short, NiLightColorController> const &);
template NiTFlags<unsigned short, NiLightColorController>::NiTFlags();
template NiTFlags<unsigned short, NiLightColorController> & NiTFlags<unsigned short, NiLightColorController>::operator=(unsigned short const &);
template bool NiTFlags<unsigned short, NiLightColorController>::GetBit(unsigned short) const;
template void NiTFlags<unsigned short, NiLightColorController>::SetBit(bool, unsigned short);

// The inline functions and templates of headers that the original's compiler wrote out for NiLookAtController.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiLookAtController;

#include "gamebryo/corelibs/nianimation/nilookatcontroller.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

template void NiBinaryStreamLoad<NiTFlags<unsigned short, NiLookAtController>>(NiBinaryStream &, NiTFlags<unsigned short, NiLookAtController> *, unsigned int);
template void NiBinaryStreamSave<NiTFlags<unsigned short, NiLookAtController>>(NiBinaryStream &, NiTFlags<unsigned short, NiLookAtController> const *, unsigned int);
template void NiStreamLoadBinary<NiTFlags<unsigned short, NiLookAtController>>(NiStream &, NiTFlags<unsigned short, NiLookAtController> &);
template void NiStreamSaveBinary<NiTFlags<unsigned short, NiLookAtController>>(NiStream &, NiTFlags<unsigned short, NiLookAtController> const &);
template NiTFlags<unsigned short, NiLookAtController>::NiTFlags();
template NiTFlags<unsigned short, NiLookAtController> & NiTFlags<unsigned short, NiLookAtController>::operator=(unsigned short const &);
template void NiTFlags<unsigned short, NiLookAtController>::SetBit(bool, unsigned short);
template void NiTFlags<unsigned short, NiLookAtController>::SetField(unsigned short, unsigned short, unsigned short);

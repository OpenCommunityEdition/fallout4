// The inline functions and templates of headers that the original's compiler wrote out for NiPathController.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiPathController;

#include "gamebryo/corelibs/nianimation/nipathcontroller.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

template void NiBinaryStreamLoad<NiTFlags<unsigned short, NiPathController>>(NiBinaryStream &, NiTFlags<unsigned short, NiPathController> *, unsigned int);
template void NiBinaryStreamLoadEnum<NiPathController::BankDir>(NiBinaryStream &, NiPathController::BankDir *);
template void NiBinaryStreamSave<NiTFlags<unsigned short, NiPathController>>(NiBinaryStream &, NiTFlags<unsigned short, NiPathController> const *, unsigned int);
template void NiBinaryStreamSaveEnum<NiPathController::BankDir>(NiBinaryStream &, NiPathController::BankDir const &);
template void NiStreamLoadBinary<NiTFlags<unsigned short, NiPathController>>(NiStream &, NiTFlags<unsigned short, NiPathController> &);
template void NiStreamLoadEnum<NiPathController::BankDir>(NiStream &, NiPathController::BankDir &);
template void NiStreamSaveBinary<NiTFlags<unsigned short, NiPathController>>(NiStream &, NiTFlags<unsigned short, NiPathController> const &);
template void NiStreamSaveEnum<NiPathController::BankDir>(NiStream &, NiPathController::BankDir const &);
template NiTFlags<unsigned short, NiPathController>::NiTFlags();
template NiTFlags<unsigned short, NiPathController> & NiTFlags<unsigned short, NiPathController>::operator=(unsigned short const &);
template void NiTFlags<unsigned short, NiPathController>::SetBit(bool, unsigned short);

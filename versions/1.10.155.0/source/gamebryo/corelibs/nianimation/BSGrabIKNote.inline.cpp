// The inline functions and templates of headers that the original's compiler wrote out for BSGrabIKNote.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSAnimNote;
class __declspec(dllexport) BSGrabIKNote;

#include "gamebryo/corelibs/nianimation/bsanimnote.h"
#include "gamebryo/corelibs/nianimation/bsgrabiknote.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

template void NiBinaryStreamLoad<BSGrabIKNote::GRABIK_ARM>(NiBinaryStream &, BSGrabIKNote::GRABIK_ARM *, unsigned int);
template void NiBinaryStreamLoad<BSGrabIKNote::GRABIK_STATE>(NiBinaryStream &, BSGrabIKNote::GRABIK_STATE *, unsigned int);
template void NiBinaryStreamSave<BSGrabIKNote::GRABIK_ARM>(NiBinaryStream &, BSGrabIKNote::GRABIK_ARM const *, unsigned int);
template void NiBinaryStreamSave<BSGrabIKNote::GRABIK_STATE>(NiBinaryStream &, BSGrabIKNote::GRABIK_STATE const *, unsigned int);
template void NiStreamLoadBinary<BSGrabIKNote::GRABIK_ARM>(NiStream &, BSGrabIKNote::GRABIK_ARM &);
template void NiStreamLoadBinary<BSGrabIKNote::GRABIK_STATE>(NiStream &, BSGrabIKNote::GRABIK_STATE &);
template void NiStreamSaveBinary<BSGrabIKNote::GRABIK_ARM>(NiStream &, BSGrabIKNote::GRABIK_ARM const &);
template void NiStreamSaveBinary<BSGrabIKNote::GRABIK_STATE>(NiStream &, BSGrabIKNote::GRABIK_STATE const &);

// The inline functions and templates of headers that the original's compiler wrote out for BSLookIKNote.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSLookIKNote;

#include "gamebryo/corelibs/nianimation/bslookiknote.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

template void NiBinaryStreamLoad<BSLookIKNote::LOOKIK_STATE>(NiBinaryStream &, BSLookIKNote::LOOKIK_STATE *, unsigned int);
template void NiBinaryStreamSave<BSLookIKNote::LOOKIK_STATE>(NiBinaryStream &, BSLookIKNote::LOOKIK_STATE const *, unsigned int);
template void NiStreamLoadBinary<BSLookIKNote::LOOKIK_STATE>(NiStream &, BSLookIKNote::LOOKIK_STATE &);
template void NiStreamSaveBinary<BSLookIKNote::LOOKIK_STATE>(NiStream &, BSLookIKNote::LOOKIK_STATE const &);

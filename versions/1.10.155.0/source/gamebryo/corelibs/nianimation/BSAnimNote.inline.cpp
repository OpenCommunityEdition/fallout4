// The inline functions and templates of headers that the original's compiler wrote out for BSAnimNote.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSAnimNotes;

#include "gamebryo/corelibs/nianimation/bsanimnote.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

template void NiBinaryStreamLoad<BSAnimNote::AnimNoteType>(NiBinaryStream &, BSAnimNote::AnimNoteType *, unsigned int);
template void NiBinaryStreamSave<BSAnimNote::AnimNoteType>(NiBinaryStream &, BSAnimNote::AnimNoteType const *, unsigned int);
template void NiStreamLoadBinary<BSAnimNote::AnimNoteType>(NiStream &, BSAnimNote::AnimNoteType &);
template void NiStreamSaveBinary<BSAnimNote::AnimNoteType>(NiStream &, BSAnimNote::AnimNoteType const &);

#include "gamebryo/corelibs/nianimation/bsanimnote.h"
#include "gamebryo/corelibs/nianimation/nitextkey.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

NiObject * BSAnimNote::CreateClone(NiCloningProcess &__formal) {
    return this;
}

void BSAnimNote::LinkObject(NiStream &arStream) {
    NiObject::LinkObject(arStream);
}

bool BSAnimNote::RegisterStreamables(NiStream &arStream) {
    bool bResult = NiObject::RegisterStreamables(arStream);
    return bResult != false;
}

bool BSAnimNote::IsEqual(NiObject *apObject) {
    if (NiObject::IsEqual(apObject) && eType == static_cast<BSAnimNote *>(apObject)->eType
        && fTime == static_cast<BSAnimNote *>(apObject)->fTime)
        return true;
    return false;
}

bool BSAnimNote::ParseTextKey(const NiTextKey *apTextKey) {
    fTime = apTextKey->GetTime();
    return true;
}

namespace CreateNS_BSAnimNotes {

NiObject * Create() {
    return BSAnimNotes::CreateObject();
}

}  // namespace CreateNS_BSAnimNotes

BSAnimNotes::BSAnimNotes() {
    NoteA = 0;
    usNumNotes = 0;
}

NiObject * BSAnimNotes::CreateClone(NiCloningProcess &__formal) {
    return this;
}

bool BSAnimNotes::IsEqual(NiObject *apObject) {
    return NiObject::IsEqual(apObject);
}

void BSAnimNotes::SetAnimNotes(BSAnimNote **apNoteA, unsigned short ausNumNotes) {
    NoteA = apNoteA;
    usNumNotes = ausNumNotes;
}

BSAnimNote *BSAnimNotes::GetNoteAt(unsigned short ausIdx) {
    return NoteA[ausIdx];
}

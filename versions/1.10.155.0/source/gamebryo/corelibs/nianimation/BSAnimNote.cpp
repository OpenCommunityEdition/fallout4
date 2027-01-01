#include <intrin.h>
#include "bscore/bsassert.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/bsanimnote.h"
#include "gamebryo/corelibs/nianimation/nitextkey.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nitarray.h"
#endif

#undef BS_FILE
#define BS_FILE "BSAnimNote.cpp"

BSAnimNote::~BSAnimNote() {
}

NiObject *BSAnimNote::CreateClone(NiCloningProcess &) {
    return this;
}

void BSAnimNote::CopyMembers(BSAnimNote *pDest, NiCloningProcess &arCloneData) {
    NiObject::CopyMembers(pDest, arCloneData);
    pDest->eType = eType;
    pDest->fTime = fTime;
}

void BSAnimNote::LoadBinary(NiStream &arStream) {
    NiObject::LoadBinary(arStream);
    NiStreamLoadBinary(arStream, eType);
    NiStreamLoadBinary(arStream, fTime);
}

void BSAnimNote::LinkObject(NiStream &arStream) {
    NiObject::LinkObject(arStream);
}

bool BSAnimNote::RegisterStreamables(NiStream &arStream) {
    bool bResult = NiObject::RegisterStreamables(arStream);
    return bResult != false;
}

void BSAnimNote::SaveBinary(NiStream &arStream) {
    NiObject::SaveBinary(arStream);
    NiStreamSaveBinary(arStream, eType);
    NiStreamSaveBinary(arStream, fTime);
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

NiObject *BSAnimNotes::CreateObject() {
    AutoMemContext tempMemContext5(MC_GB_ANIMATION, false, __FILE__, __LINE__);
    return new BSAnimNotes;
}

namespace CreateNS_BSAnimNotes {

NiObject *Create() {
    return BSAnimNotes::CreateObject();
}

}  // namespace CreateNS_BSAnimNotes

BSAnimNotes::BSAnimNotes() {
    NoteA = 0;
    usNumNotes = 0;
}

BSAnimNotes::~BSAnimNotes() {
    for (unsigned int ui = 0; ui < usNumNotes; ++ui) {
        BSAnimNote *note = NoteA[ui];
        if (note)
            delete note;
    }
    BSAnimNote **data = NoteA;
    delete[] data;
}

NiObject *BSAnimNotes::CreateClone(NiCloningProcess &) {
    return this;
}

void BSAnimNotes::CopyMembers(BSAnimNotes *pDest, NiCloningProcess &arCloneData) {
    NiObject::CopyMembers(pDest, arCloneData);
}

void BSAnimNotes::LinkObject(NiStream &arStream) {
    NiObject::LinkObject(arStream);
    for (int i = 0; i < usNumNotes; ++i) {
        NoteA[i] = static_cast<BSAnimNote *>(arStream.GetObjectFromLinkID());
        NoteA[i]->IncRefCount();
    }
}

bool BSAnimNotes::RegisterStreamables(NiStream &arStream) {
    bool bret = true;
    if (!NiObject::RegisterStreamables(arStream))
        bret = false;
    for (int i = 0; i < usNumNotes && bret; ++i)
        bret = NoteA[i]->RegisterStreamables(arStream);
    return bret;
}

void BSAnimNotes::SaveBinary(NiStream &arStream) {
    NiObject::SaveBinary(arStream);
    NiStreamSaveBinary(arStream, usNumNotes);
    for (unsigned int i = 0; i < usNumNotes; ++i)
        arStream.SaveLinkID(NoteA[i]);
}

bool BSAnimNotes::IsEqual(NiObject *apObject) {
    return NiObject::IsEqual(apObject);
}

#ifdef BETAVERSION
void BSAnimNotes::GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings) {
    NiObject::GetViewerStrings(apStrings);
}
#endif

void BSAnimNotes::SetAnimNotes(BSAnimNote **apNoteA, unsigned short ausNumNotes) {
    NoteA = apNoteA;
    usNumNotes = ausNumNotes;
}

BSAnimNote *BSAnimNotes::GetNoteAt(unsigned short ausIdx) {
    BSASSERT(321, ausIdx < usNumNotes, "Index out of range.");
    return NoteA[ausIdx];
}

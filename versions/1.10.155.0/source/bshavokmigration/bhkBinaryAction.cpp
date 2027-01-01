#include "bscore/memorycontexttracker.h"
#include "bshavokmigration/bhkaction.h"
#include "bshavokmigration/bhkbinaryaction.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitlargearray.h"
#include "gamebryo/corelibs/nimain/niviewerstrings.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "bhkBinaryAction.cpp"

NiImplementRTTI(bhkBinaryAction, bhkAction);

bhkBinaryAction::~bhkBinaryAction() {
    Kill();
    --iCount;
}

void bhkBinaryAction::GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings) {
    AutoMemContext tempMemContext(MC_HAVOK_ACTION, true, BS_FILE, 202);
    bhkAction::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
}

void hkBinaryActionCinfo::WriteCInfo(NiStream &arStream) const {
    hkActionCinfo::WriteCInfo(arStream);
    unsigned int uitmp = 0;
    NiStreamSaveBinary(arStream.Ostr(), uitmp);
    NiStreamSaveBinary(arStream.Ostr(), uitmp);
}

bool bhkBinaryAction::WriteCInfo(NiStream &arStream) {
    bool bcreated;
    hkBinaryActionCinfo &cinfo = static_cast<hkBinaryActionCinfo &>(CreateCinfo(bcreated));
    cinfo.WriteCInfo(arStream);
    return bcreated;
}

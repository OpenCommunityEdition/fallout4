#include "bscore/memorycontexttracker.h"
#include "bshavokmigration/bhkaction.h"
#include "bshavokmigration/bhkrefobject.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitlargearray.h"
#include "gamebryo/corelibs/nimain/niviewerstrings.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "bhkAction.cpp"

NiImplementRTTI(bhkAction, bhkRefObject);

bhkAction::~bhkAction() {
    Kill();
    --iCount;
}

void bhkAction::GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings) {
    AutoMemContext tempMemContext(MC_HAVOK_ACTION, true, BS_FILE, 50);
    bhkRefObject::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
}

void hkActionCinfo::WriteCInfo(NiStream &arStream) const {
    NiStreamSaveBinary(arStream, *this);
}

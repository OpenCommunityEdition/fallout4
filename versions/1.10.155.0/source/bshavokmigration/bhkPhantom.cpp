#include "bscore/memorycontexttracker.h"
#include "bshavokmigration/bhkphantom.h"
#include "bshavokmigration/bhkworldobject.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitlargearray.h"
#include "gamebryo/corelibs/nimain/niviewerstrings.h"

#undef BS_FILE
#define BS_FILE "bhkPhantom.cpp"

NiImplementRTTI(bhkPhantom, bhkWorldObject);

bhkPhantom::~bhkPhantom() {
    Kill();
    --iCount;
}

void bhkPhantom::GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings) {
    AutoMemContext tempMemContext(MC_HAVOK_SYSTEM, true, BS_FILE, 38);
    bhkWorldObject::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
}

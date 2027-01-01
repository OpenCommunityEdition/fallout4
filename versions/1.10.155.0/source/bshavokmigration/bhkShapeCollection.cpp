#include "bscore/memorycontexttracker.h"
#include "bshavokmigration/bhkshape.h"
#include "bshavokmigration/bhkshapecollection.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitlargearray.h"
#include "gamebryo/corelibs/nimain/niviewerstrings.h"

#undef BS_FILE
#define BS_FILE "bhkShapeCollection.cpp"

NiImplementRTTI(bhkShapeCollection, bhkShape);

bhkShapeCollection::~bhkShapeCollection() {
    Kill();
    --iCount;
}

void bhkShapeCollection::GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 40);
    bhkShape::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
}

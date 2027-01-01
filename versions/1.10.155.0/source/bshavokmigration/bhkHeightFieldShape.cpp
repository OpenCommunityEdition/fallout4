#include "bscore/memorycontexttracker.h"
#include "bshavokmigration/bhkheightfieldshape.h"
#include "bshavokmigration/bhkserializable.h"
#include "bshavokmigration/bhkshape.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitlargearray.h"
#include "gamebryo/corelibs/nimain/niviewerstrings.h"

#undef BS_FILE
#define BS_FILE "bhkHeightFieldShape.cpp"

NiImplementRTTI(bhkHeightFieldShape, bhkShape);

bhkHeightFieldShape::~bhkHeightFieldShape() {
    Kill();
    --iCount;
}

void bhkHeightFieldShape::GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings) {
    AutoMemContext tempMemContext(MC_HAVOK_SHAPE, true, BS_FILE, 38);
    bhkShape::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
}

bool bhkHeightFieldShape::WriteCInfo(NiStream &arStream) {
    bhkSerializable::WriteCInfo(arStream);
    return false;
}

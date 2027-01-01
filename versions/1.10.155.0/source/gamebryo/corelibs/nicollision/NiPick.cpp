#include <intrin.h>
#include "gamebryo/corelibs/nicollision/nipick.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

NiPick::~NiPick() {
}

void NiPick::ClearResultsArray(bool bDeallocateRecords) {
    m_pickResults.ClearArray(bDeallocateRecords);
}
